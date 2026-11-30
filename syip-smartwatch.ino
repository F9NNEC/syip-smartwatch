// ==============================================================================
//  Sistem Pemantauan Keselamatan Pengendara Mobil Berbasis Integrasi Kamera Dasbor dan Gelang Pintar
//  Modul: Perangkat Gelang Pintar (Smart Wearable Device)
//  Hak Cipta (c) 2026 Melvin Jones Lamhot Sinaga, Aditya Tri Andriyansyah, M. Nur Romadhon,
//  Syifa Azzahrah, Ardi Bagus Wiranata (Tim Sriwijaya Young Innovators Program 2026 - Universitas Sriwijaya)
//  Dilisensikan di bawah MIT License (lihat file LICENSE untuk detail).
// ==============================================================================

//INCLUDE LAYAR
#include <SPI.h>
#include <Wire.h>
#include <lvgl.h>
#include "ui.h"
#include "lv_conf.h"
#include "pin_config.h"
#include "SensorPCF85063.hpp"
#include "Arduino_GFX_Library.h"
#include "Arduino_DriveBus_Library.h"

//INCLUDE ESP-NOW
#include <WiFi.h>
#include <esp_now.h>

//INCLUDE BATERAI
#include <XPowersLib.h>

//INCLUDE PENYIMPANAN PENGATURAN
#include <Preferences.h>

//INCLUDE HEARTRATE
#include <MAX30105.h>
#include <math.h>
#include <string.h>

#define XPOWERS_CHIP_AXP2101
#define EXAMPLE_LVGL_TICK_PERIOD_MS 2

XPowersPMU PMU;
bool pmuOk = false;  // true jika AXP2101 terdeteksi
MAX30105 sensorDJ;
bool sensorDJAktif = false;  // true jika MAX30102 terdeteksi
// 58:2a:bd:77:2c:f4
uint8_t receiverMAC[] = { 0x58, 0x2A, 0xBD, 0x77, 0x2C, 0xF4 };
bool espNowActive = false;

// ===================== BUZZER GPIO 18 =====================
#define BUZZER_PIN 18
#define BUZZER_DURATION_MS 3000UL

bool buzzerAktif = false;
unsigned long buzzerMulai = 0;

// ===== Status koneksi ESP-NOW yang sebenarnya =====
// "Connected" hanya tampil jika receiver benar-benar membalas ACK (kirim sukses)
// dalam ESPNOW_LINK_TIMEOUT_MS terakhir.

unsigned long espNowLastSuccess = 0;
#define ESPNOW_LINK_TIMEOUT_MS 3000UL
volatile unsigned long lastSendOkMillis = 0;
bool espLinked = false;  // true jika receiver benar-benar terhubung

// Callback hasil kirim. Parameter pertama ditulis void* supaya kompatibel dengan
// semua versi core ESP32 (const uint8_t* mac di core lama, wifi_tx_info_t* di core baru).
void onDataSent(const void *info, esp_now_send_status_t status) {
  if (status == ESP_NOW_SEND_SUCCESS) {
    lastSendOkMillis = millis();
    espLinked = true;
    espNowLastSuccess = millis();
  } else {

    espLinked = false;
  }
}


void onDataReceive(const esp_now_recv_info_t *info, const uint8_t *data, int len);

static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[LCD_WIDTH * LCD_HEIGHT / 10];

SensorPCF85063 rtc;
uint32_t lastMillis;

unsigned long touchBlockUntil = 0;  // abaikan sentuhan sesaat setelah layar dibangunkan
int touchStartY = 0;
bool touching = false;

// MODE SENTER
bool senterAktif = false;
int brightnessSebelumnya = 200;
int brightnessSekarang = 200;

// Simpan Home Screen
lv_obj_t *homeScreen;

// BUFFER
char bufJam[16];
char bufDetik[8];
char bufTanggal[20];
char bufHari[12];

Arduino_DataBus *bus = new Arduino_ESP32QSPI(LCD_CS, LCD_SCLK, LCD_SDIO0, LCD_SDIO1, LCD_SDIO2, LCD_SDIO3);
Arduino_SH8601 *gfx = new Arduino_SH8601(bus, GFX_NOT_DEFINED, 0, LCD_WIDTH, LCD_HEIGHT);

std::shared_ptr<Arduino_IIC_DriveBus> IIC_Bus =
  std::make_shared<Arduino_HWIIC>(IIC_SDA, IIC_SCL, &Wire);

void Arduino_IIC_Touch_Interrupt(void);

std::unique_ptr<Arduino_IIC> FT3168(new Arduino_FT3x68(IIC_Bus, FT3168_DEVICE_ADDRESS,
                                                       DRIVEBUS_DEFAULT_VALUE, TP_INT, Arduino_IIC_Touch_Interrupt));

void Arduino_IIC_Touch_Interrupt(void) {
  FT3168->IIC_Interrupt_Flag = true;
}

/* Display flushing */
void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
  uint32_t w = (area->x2 - area->x1 + 1);
  uint32_t h = (area->y2 - area->y1 + 1);

#if (LV_COLOR_16_SWAP != 0)
  gfx->draw16bitBeRGBBitmap(area->x1, area->y1, (uint16_t *)&color_p->full, w, h);
#else
  gfx->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)&color_p->full, w, h);
#endif

  lv_disp_flush_ready(disp);
}

void example_increase_lvgl_tick(void *arg) {
  /* Tell LVGL how many milliseconds has elapsed */
  lv_tick_inc(EXAMPLE_LVGL_TICK_PERIOD_MS);
}

static uint8_t count = 0;
void example_increase_reboot(void *arg) {
  count++;
  if (count == 30) {
    esp_restart();
  }
}

void initPMU() {
  if (!PMU.begin(Wire, AXP2101_SLAVE_ADDRESS, IIC_SDA, IIC_SCL)) {
    return;
  }
  pmuOk = true;
}

// Teks tombol Connect:
//   "Connect"       = ESP-NOW mati
//   "Connecting..." = ESP-NOW aktif, receiver belum membalas
//   "Connected"     = receiver benar-benar membalas (ACK)
void espNowUpdateLabel() {
  if (!ui_Label7) return;
  const char *txt = "Connect";
  if (espNowActive) txt = espLinked ? "Connected" : "Connecting...";
  lv_label_set_text(ui_Label7, txt);
}

// Perbarui status link; dipanggil tiap loop
void espNowCekLink() {
  bool linked = espNowActive && lastSendOkMillis != 0 && (millis() - lastSendOkMillis < ESPNOW_LINK_TIMEOUT_MS);
  if (linked != espLinked) {
    espLinked = linked;
    espNowUpdateLabel();
  }
}

void startESPNow() {
  if (espNowActive)
    return;

  WiFi.mode(WIFI_STA);
  // lv_obj_add_flag(ui_ESPConnect, LV_OBJ_FLAG_HIDDEN);
  // lv_obj_add_flag(ui_ESPConnect2, LV_OBJ_FLAG_HIDDEN);

  if (esp_now_init() != ESP_OK) {
    // lv_obj_add_flag(ui_ESPConnect, LV_STATE_CHECKED);
    // lv_obj_add_flag(ui_ESPConnect2, LV_STATE_CHECKED);
    WiFi.mode(WIFI_OFF);
    return;
  } else {
    // lv_obj_clear_flag(ui_ESPConnect, LV_STATE_CHECKED);
    // lv_obj_clear_flag(ui_ESPConnect2, LV_STATE_CHECKED);
  }

  // CALLBACK RECEIVE & SEND
  esp_now_register_recv_cb(onDataReceive);
  esp_now_register_send_cb((esp_now_send_cb_t)onDataSent);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverMAC, 6);

  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    esp_now_deinit();
    WiFi.mode(WIFI_OFF);

    return;
  }

  espNowActive = true;
  espLinked = false;
  lastSendOkMillis = 0;
  espNowLastSuccess = 0;
  updateESPNowIcons();
  espNowUpdateLabel();  // "Connecting..." sampai ACK pertama dari receiver
}

void stopESPNow() {
  if (!espNowActive)
    return;
  esp_now_deinit();
  // lv_obj_add_flag(ui_ESPConnect, LV_OBJ_FLAG_HIDDEN);
  WiFi.mode(WIFI_OFF);
  espNowActive = false;
  espLinked = false;
  lastSendOkMillis = 0;
  espNowLastSuccess = 0;
  updateESPNowIcons();
  espNowUpdateLabel();
}


void toggleESPNow() {
  if (espNowActive) stopESPNow();
  else startESPNow();
}
static void espNowButtonEvent(lv_event_t *e);

/*Read the touchpad*/
void my_touchpad_read(lv_indev_drv_t *indev_driver, lv_indev_data_t *data) {

  int32_t touchX = FT3168->IIC_Read_Device_Value(
    FT3168->Arduino_IIC_Touch::Value_Information::TOUCH_COORDINATE_X);

  int32_t touchY = FT3168->IIC_Read_Device_Value(
    FT3168->Arduino_IIC_Touch::Value_Information::TOUCH_COORDINATE_Y);

  if (FT3168->IIC_Interrupt_Flag == true) {

    FT3168->IIC_Interrupt_Flag = false;

    data->state = LV_INDEV_STATE_PR;

    // Kirim koordinat ke LVGL
    data->point.x = touchX;
    data->point.y = touchY;

    // Simpan titik awal sentuhan untuk gesture
    if (!touching) {
      touching = true;
      touchStartY = touchY;
    }

  } else {

    data->state = LV_INDEV_STATE_REL;
    touching = false;
  }
}

const char *namaHari[] = {
  "MINGGU",
  "SENIN",
  "SELASA",
  "RABU",
  "KAMIS",
  "JUMAT",
  "SABTU"
};

const char *namaBulan[] = {
  "JAN",
  "FEB",
  "MAR",
  "APR",
  "MEI",
  "JUN",
  "JUL",
  "AGS",
  "SEP",
  "OKT",
  "NOV",
  "DES"
};

int hitungHari(int tahun, int bulan, int tanggal) {
  if (bulan < 3) {
    tahun--;
    bulan += 12;
  }

  int k = tahun % 100;
  int j = tahun / 100;

  int h = (tanggal + (13 * (bulan + 1)) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;

  // Zeller:
  // 0 = Sabtu
  // 1 = Minggu
  // 2 = Senin
  // ...
  return (h + 6) % 7;
}

// ===================== SETTING TANGGAL & WAKTU (RTC) =====================
// Screen Date memakai tombol + / - per field (tanpa roller -> hemat memori LVGL).
#define TAHUN_MIN 2024
#define TAHUN_MAX 2099

int dtNilai[DT_JUMLAH];  // nilai yang sedang diedit di layar
const int dtMin[DT_JUMLAH] = { 1, 1, TAHUN_MIN, 0, 0, 0 };
const int dtMax[DT_JUMLAH] = { 31, 12, TAHUN_MAX, 23, 59, 59 };

int jumlahHariBulan(int tahun, int bulan) {
  static const uint8_t hb[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
  if (bulan == 2 && ((tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0)) return 29;
  return hb[bulan - 1];
}

void dtTampilkan(int field) {
  lv_label_set_text_fmt(ui_DtValue[field], (field == DT_TAHUN) ? "%04d" : "%02d", dtNilai[field]);
}

void dtTampilkanSemua() {
  for (int i = 0; i < DT_JUMLAH; i++) dtTampilkan(i);
}

// Pastikan tanggal tidak melebihi jumlah hari pada bulan/tahun terpilih
void dtKoreksiTanggal() {
  int maxHari = jumlahHariBulan(dtNilai[DT_TAHUN], dtNilai[DT_BULAN]);
  if (dtNilai[DT_TANGGAL] > maxHari) dtNilai[DT_TANGGAL] = maxHari;
}

// Ambil waktu RTC asli ke dtNilai (nilai di luar batas, mis. RTC kosong, dijepit ke batas)
void dtMuatDariRTC() {
  RTC_DateTime dt = rtc.getDateTime();
  dtNilai[DT_TANGGAL] = dt.getDay();
  dtNilai[DT_BULAN] = dt.getMonth();
  dtNilai[DT_TAHUN] = dt.getYear();
  dtNilai[DT_JAM] = dt.getHour();
  dtNilai[DT_MENIT] = dt.getMinute();
  dtNilai[DT_DETIK] = dt.getSecond();
  for (int i = 0; i < DT_JUMLAH; i++) dtNilai[i] = constrain(dtNilai[i], dtMin[i], dtMax[i]);
  dtKoreksiTanggal();
  dtTampilkanSemua();
}

// Tambah / kurangi satu field; melewati batas akan berputar (31 -> 1, 23 -> 0, dst.)
void dtUbah(int field, int delta) {
  int v = dtNilai[field] + delta;
  int maxV = (field == DT_TANGGAL) ? jumlahHariBulan(dtNilai[DT_TAHUN], dtNilai[DT_BULAN]) : dtMax[field];
  if (v > maxV) v = dtMin[field];
  if (v < dtMin[field]) v = maxV;
  dtNilai[field] = v;

  if (field == DT_BULAN || field == DT_TAHUN) {
    dtKoreksiTanggal();
    dtTampilkan(DT_TANGGAL);
  }
  dtTampilkan(field);
}

// Callback tombol + / -. user_data = (field << 1) | (1 = plus, 0 = minus)
void dtButtonEvent(lv_event_t *e) {
  intptr_t ud = (intptr_t)lv_event_get_user_data(e);
  dtUbah((int)(ud >> 1), (ud & 1) ? 1 : -1);
}

void dtPasangEvent() {
  for (int i = 0; i < DT_JUMLAH; i++) {
    // tap = 1 langkah, tahan = berulang
    lv_obj_add_event_cb(ui_DtBtnPlus[i], dtButtonEvent, LV_EVENT_SHORT_CLICKED, (void *)(intptr_t)((i << 1) | 1));
    lv_obj_add_event_cb(ui_DtBtnPlus[i], dtButtonEvent, LV_EVENT_LONG_PRESSED_REPEAT, (void *)(intptr_t)((i << 1) | 1));
    lv_obj_add_event_cb(ui_DtBtnMinus[i], dtButtonEvent, LV_EVENT_SHORT_CLICKED, (void *)(intptr_t)(i << 1));
    lv_obj_add_event_cb(ui_DtBtnMinus[i], dtButtonEvent, LV_EVENT_LONG_PRESSED_REPEAT, (void *)(intptr_t)(i << 1));
  }
}

// Tiap masuk Screen Date, tampilkan waktu RTC saat itu
void dateScreenLoadCb(lv_event_t *e) {
  dtMuatDariRTC();
}

// Tombol Save: tulis dtNilai ke RTC
void simpanDateTimeEvent(lv_event_t *e) {
  dtKoreksiTanggal();
  rtc.setDateTime(dtNilai[DT_TAHUN], dtNilai[DT_BULAN], dtNilai[DT_TANGGAL],
                  dtNilai[DT_JAM], dtNilai[DT_MENIT], dtNilai[DT_DETIK]);
  lastMillis = 0;  // paksa refresh label di home screen pada loop berikutnya

  // Kembali ke menu Settings
  _ui_screen_change(&ui_ScreenSettings, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 50, 0, &ui_ScreenSettings_screen_init);
}

void clearPressedStateRecursive(lv_obj_t *obj) {
  if (obj == NULL)
    return;

  // Hanya hapus efek PRESSED
  // CHECKED tidak disentuh
  lv_obj_clear_state(obj, LV_STATE_PRESSED);

  // Bersihkan juga semua child
  uint32_t childCount = lv_obj_get_child_cnt(obj);

  for (uint32_t i = 0; i < childCount; i++) {
    lv_obj_t *child = lv_obj_get_child(obj, i);
    clearPressedStateRecursive(child);
  }
}

void gesture_event_cb(lv_event_t *e) {

  lv_indev_t *indev = lv_indev_get_act();

  if (indev == NULL) {
    return;
  }

  lv_dir_t dir = lv_indev_get_gesture_dir(indev);

  // MODE SENTER
  if (senterAktif) {
    if (dir == LV_DIR_TOP && touchStartY > 388) {
      senterAktif = false;
      clearPressedStateRecursive(ui_Screen1);

      brightnessSekarang = brightnessSebelumnya;
      gfx->setBrightness(brightnessSebelumnya);
      lv_scr_load(ui_Screen1);
    }
    return;
  }
}

void brightness_event_cb(lv_event_t *e) {
  lv_obj_t *slider = lv_event_get_target(e);
  int value = lv_slider_get_value(slider);
  brightnessSekarang = value;
  gfx->setBrightness(value);
}

void senter_event_cb(lv_event_t *e) {
  brightnessSebelumnya = brightnessSekarang;
  senterAktif = true;
  gfx->setBrightness(255);
  lv_scr_load(ui_ScreenSenter);
}

// ===================== HEARTRATE (MAX30102): BPM + SpO2 =====================
// Sampling
#define HR_SENSOR_SAMPLE_RATE 400
#define HR_SENSOR_AVERAGING 8
static const float HR_FS = 50.0f;  // 400 / 8

// Window
#define HR_WIN 400             // 8 detik
#define HR_STEP 50             // hitung ulang tiap 1 detik
#define HR_WARMUP_SAMPLES 100  // 2 detik

// Kontak kulit
#define HR_IR_ON_THRESHOLD 15000UL
#define HR_IR_OFF_THRESHOLD 8000UL
#define HR_CONTACT_ON_CONFIRM 10
#define HR_CONTACT_OFF_CONFIRM 25

// Auto LED (1 step ~ 0.2 mA)
#define HR_LED_START 0x3C  // ~12 mA
#define HR_LED_MIN 0x10
#define HR_LED_MAX 0xC0
#define HR_LED_DC_LOW 25000UL
#define HR_LED_DC_HIGH 160000UL
#define HR_LED_ADJUST_INTERVAL 2000UL
#define HR_RED_LED_SCALE 1.3f  // arus RED = arus IR x faktor (maks 255)

// BPM
#define HR_MIN_BPM 40
#define HR_MAX_BPM 180
#define HR_ACF_SIZE 100
#define HR_TRACK_SIGMA_BPM 12.0f  // lebar "area percaya" di sekitar BPM sebelumnya
#define HR_BPM_JUMP_THRESHOLD 12.0f
#define HR_BPM_JUMP_CONFIRM 2
#define HR_STALE_MS 15000UL

// Kepercayaan & gerakan
#define HR_CONF_GOOD_Q 0.60f
#define HR_CONF_OK_Q 0.35f
#define HR_CONF_GOOD_SPECQ 0.20f
#define HR_MOTION_CLIP_FRAC 0.08f  // >8% sampel terpotong = gerakan

// SpO2
#define HR_SPO2_MIN_PI 0.0003f  // amplitudo denyut minimum 0.03% dari DC
#define HR_SPO2_OFFSET 0.0f     // koreksi kalibrasi vs oximeter referensi
#define HR_SPO2_EMA_ALPHA 0.25f

// =====================================================
// Biquad
// =====================================================
struct Biquad {
  float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;

  void lowpass(float fc, float fs) {
    float q = 0.70710678f;
    float w = 2.0f * (float)M_PI * fc / fs;
    float c = cosf(w), s = sinf(w), al = s / (2.0f * q);
    float a0 = 1.0f + al;
    b0 = (1.0f - c) / 2.0f / a0;
    b1 = (1.0f - c) / a0;
    b2 = b0;
    a1 = -2.0f * c / a0;
    a2 = (1.0f - al) / a0;
  }

  void highpass(float fc, float fs) {
    float q = 0.70710678f;
    float w = 2.0f * (float)M_PI * fc / fs;
    float c = cosf(w), s = sinf(w), al = s / (2.0f * q);
    float a0 = 1.0f + al;
    b0 = (1.0f + c) / 2.0f / a0;
    b1 = -(1.0f + c) / a0;
    b2 = b0;
    a1 = -2.0f * c / a0;
    a2 = (1.0f - al) / a0;
  }

  float process(float x) {
    float y = b0 * x + z1;
    z1 = b1 * x - a1 * y + z2;
    z2 = b2 * x - a2 * y;
    return y;
  }

  void reset() {
    z1 = 0;
    z2 = 0;
  }
};

Biquad hpIR, lpIR, hpRED, lpRED;

// =====================================================
// State
// =====================================================
float fIR[HR_WIN], fRED[HR_WIN];
uint32_t rIR[HR_WIN], rRED[HR_WIN];
uint8_t clipFlag[HR_WIN];
float xIR[HR_WIN], xRED[HR_WIN], xC[HR_WIN];
float acf[HR_ACF_SIZE];

int head = 0;
int sampleCount = 0;
int samplesSinceCalc = 0;
int warmup = HR_WARMUP_SAMPLES;
bool needBaseline = true;
float baseIR = 0, baseRED = 0;
float absAvgIR = 0, absAvgRED = 0;

uint32_t latestIR = 0, latestRED = 0;
float dcFast = 0;
int contactOn = 0, contactOff = 0;
bool fingerDetected = false;

uint8_t ledCurrent = HR_LED_START;
unsigned long lastLedAdjust = 0;
unsigned long lastDisplayMillis = 0;

// hasil
float dcIR = 0, dcRED = 0;
float perfusion = 0, specQ = 0, lastQuality = 0, lastR = 0, motionFrac = 0;
int confLevel = 0;  // 0 LEMAH, 1 CUKUP, 2 BAIK, 3 GERAK

float bpmFiltered = 0;
float bpmCandidate = 0;
bool bpmValid = false;
unsigned long lastBpmMillis = 0;
float pendingBpm = 0;
int pendingCount = 0;

float spo2Hist[5];
int spo2HistCount = 0, spo2HistIdx = 0;
float spo2Filtered = 0;
bool spo2Valid = false;
bool spo2Reliable = false;  // true jika dihitung saat kepercayaan BAIK
unsigned long lastSpo2Millis = 0;

void resetWindow();
void resetAll();
void processSample(uint32_t ir, uint32_t red);
void calculateVitals();
void updateContact(uint32_t ir);
void adaptLed();
void applyLed();

// =====================================================
// LED
// =====================================================
void applyLed() {
  sensorDJ.setPulseAmplitudeIR(ledCurrent);  // IR tetap menyala untuk deteksi kontak

  int r = 0;  // jari tidak terdeteksi -> RED mati
  if (fingerDetected) {
    r = (int)(ledCurrent * HR_RED_LED_SCALE);
    if (r > 255) r = 255;
  }
  sensorDJ.setPulseAmplitudeRed((uint8_t)r);
}

void adaptLed() {
  bool changed = false;

  if (dcFast > HR_LED_DC_HIGH && ledCurrent > HR_LED_MIN) {
    ledCurrent = (ledCurrent - HR_LED_MIN > 12) ? ledCurrent - 12 : HR_LED_MIN;
    changed = true;
  } else if (dcFast < HR_LED_DC_LOW && ledCurrent < HR_LED_MAX) {
    ledCurrent = (HR_LED_MAX - ledCurrent > 6) ? ledCurrent + 6 : HR_LED_MAX;
    changed = true;
  }

  if (changed) {
    applyLed();
    resetWindow();  // level DC berubah -> window lama tidak valid
  }
}

// =====================================================
// Kontak kulit
// =====================================================
void updateContact(uint32_t ir) {
  if (!fingerDetected) {
    if (ir > HR_IR_ON_THRESHOLD) contactOn++;
    else contactOn = 0;
    if (contactOn >= HR_CONTACT_ON_CONFIRM) {
      fingerDetected = true;
      applyLed();
      contactOn = 0;
      contactOff = 0;
      dcFast = (float)ir;
      lastLedAdjust = millis();
      resetWindow();
    }
  } else {
    if (ir < HR_IR_OFF_THRESHOLD) contactOff++;
    else contactOff = 0;
    if (contactOff >= HR_CONTACT_OFF_CONFIRM) {
      fingerDetected = false;
      contactOff = 0;
      ledCurrent = HR_LED_START;
      applyLed();
      resetAll();
    }
  }
}

// =====================================================
// Proses tiap sampel
// =====================================================
void processSample(uint32_t ir, uint32_t red) {
  dcFast += 0.05f * ((float)ir - dcFast);

  if (needBaseline) {
    baseIR = (float)ir;
    baseRED = (float)red;
    needBaseline = false;
  }

  float fi = lpIR.process(hpIR.process((float)ir - baseIR));
  float fr = lpRED.process(hpRED.process((float)red - baseRED));

  // Potong lonjakan (artefak gerakan); catat sampel yang terpotong
  uint8_t clipped = 0;
  if (warmup == 0 && absAvgIR > 0 && absAvgRED > 0) {
    float limI = 4.0f * absAvgIR;
    float limR = 4.0f * absAvgRED;
    if (fi > limI) {
      fi = limI;
      clipped = 1;
    } else if (fi < -limI) {
      fi = -limI;
      clipped = 1;
    }
    if (fr > limR) {
      fr = limR;
      clipped = 1;
    } else if (fr < -limR) {
      fr = -limR;
      clipped = 1;
    }
  }
  float aAvg = (warmup > 0) ? 0.05f : 0.01f;
  absAvgIR += aAvg * (fabsf(fi) - absAvgIR);
  absAvgRED += aAvg * (fabsf(fr) - absAvgRED);


  if (warmup > 0) {
    warmup--;
    return;
  }

  fIR[head] = fi;
  fRED[head] = fr;
  rIR[head] = ir;
  rRED[head] = red;
  clipFlag[head] = clipped;
  head = (head + 1) % HR_WIN;

  if (sampleCount < HR_WIN) sampleCount++;
  if (sampleCount < HR_WIN) return;

  samplesSinceCalc++;
  if (samplesSinceCalc >= HR_STEP) {
    samplesSinceCalc = 0;
    calculateVitals();
  }
}

// =====================================================
// Alat bantu hitung
// =====================================================
static float median5(const float *a, int n) {
  float t[5];
  for (int i = 0; i < n; i++) t[i] = a[i];
  for (int i = 1; i < n; i++) {
    float v = t[i];
    int j = i - 1;
    while (j >= 0 && t[j] > v) {
      t[j + 1] = t[j];
      j--;
    }
    t[j + 1] = v;
  }
  return t[n / 2];
}

// Bobot lag berdasarkan kedekatan dengan BPM sebelumnya (tracking)
static float lagWeight(int lag, float prevBpm) {
  if (prevBpm <= 0) return 1.0f;
  float b = 60.0f * HR_FS / (float)lag;
  float d = (b - prevBpm) / HR_TRACK_SIGMA_BPM;
  return 0.35f + 0.65f * expf(-0.5f * d * d);
}

// Autokorelasi -> BPM. x harus sudah bebas mean. Mengembalikan 0 jika tidak ada puncak.
static float acfPeak(const float *x, float prevBpm, float &qOut) {
  const int minLag = (int)(HR_FS * 60.0f / HR_MAX_BPM);
  const int maxLag = (int)(HR_FS * 60.0f / HR_MIN_BPM) + 1;
  qOut = 0;

  double r0 = 0;
  for (int i = 0; i < HR_WIN; i++) r0 += (double)x[i] * x[i];
  if (r0 < 1e-9) return 0;

  for (int lag = minLag - 1; lag <= maxLag + 1; lag++) {
    double s = 0;
    int n = HR_WIN - lag;
    for (int i = 0; i < n; i++) s += (double)x[i] * x[i + lag];
    acf[lag] = (float)((s / n) / (r0 / HR_WIN));
  }

  float maxScore = 0;
  for (int lag = minLag; lag <= maxLag; lag++) {
    if (acf[lag] > acf[lag - 1] && acf[lag] >= acf[lag + 1] && acf[lag] > 0) {
      float sc = acf[lag] * lagWeight(lag, prevBpm);
      if (sc > maxScore) maxScore = sc;
    }
  }
  if (maxScore <= 0) return 0;

  // Puncak PERTAMA (lag terkecil) yang cukup tinggi -> hindari error setengah frekuensi
  int best = -1;
  for (int lag = minLag; lag <= maxLag; lag++) {
    if (acf[lag] > acf[lag - 1] && acf[lag] >= acf[lag + 1] && acf[lag] > 0) {
      float sc = acf[lag] * lagWeight(lag, prevBpm);
      if (sc >= 0.85f * maxScore) {
        best = lag;
        break;
      }
    }
  }
  if (best < 0) return 0;

  qOut = acf[best];

  float y0 = acf[best - 1], y1 = acf[best], y2 = acf[best + 1];
  float den = y0 - 2.0f * y1 + y2;
  float lagF = (float)best;
  if (fabsf(den) > 1e-6f) lagF += 0.5f * (y0 - y2) / den;

  return 60.0f * HR_FS / lagF;
}

// Amplitudo komponen pada frekuensi f0 (lock-in dengan jendela Hann)
static float lockinAmp(const float *x, float f0) {
  double c = 0, s = 0, sw = 0;
  float w0 = 2.0f * (float)M_PI * f0 / HR_FS;
  for (int i = 0; i < HR_WIN; i++) {
    float w = 0.5f - 0.5f * cosf(2.0f * (float)M_PI * i / (HR_WIN - 1));
    float ph = w0 * i;
    c += (double)x[i] * w * cosf(ph);
    s += (double)x[i] * w * sinf(ph);
    sw += w;
  }
  return (float)(2.0 * sqrt(c * c + s * s) / sw);
}

// =====================================================
// Hitung BPM dan SpO2
// =====================================================
void calculateVitals() {
  double sumRawIR = 0, sumRawRED = 0, mIR = 0, mRED = 0;
  int clippedCount = 0;

  for (int i = 0; i < HR_WIN; i++) {
    int idx = (head + i) % HR_WIN;
    xIR[i] = fIR[idx];
    xRED[i] = fRED[idx];
    mIR += xIR[i];
    mRED += xRED[i];
    sumRawIR += rIR[idx];
    sumRawRED += rRED[idx];
    clippedCount += clipFlag[idx];
  }
  mIR /= HR_WIN;
  mRED /= HR_WIN;

  double sqIR = 0, sqRED = 0;
  for (int i = 0; i < HR_WIN; i++) {
    xIR[i] -= (float)mIR;
    xRED[i] -= (float)mRED;
    sqIR += (double)xIR[i] * xIR[i];
    sqRED += (double)xRED[i] * xRED[i];
  }

  dcIR = (float)(sumRawIR / HR_WIN);
  dcRED = (float)(sumRawRED / HR_WIN);
  float rmsIR = (float)sqrt(sqIR / HR_WIN);
  float rmsRED = (float)sqrt(sqRED / HR_WIN);
  motionFrac = (float)clippedCount / HR_WIN;

  bpmCandidate = 0;
  lastQuality = 0;

  if (sqIR < 1e-9 || sqRED < 1e-9 || dcIR <= 0 || dcRED <= 0) {
    confLevel = 0;
    return;
  }

  // Banyak lonjakan = gerakan: tahan hasil terakhir, jangan perbarui
  if (motionFrac > HR_MOTION_CLIP_FRAC) {
    confLevel = 3;
    return;
  }

  // Sinyal gabungan IR + RED (dinormalisasi) untuk menaikkan SNR
  for (int i = 0; i < HR_WIN; i++) xC[i] = xIR[i] / rmsIR + xRED[i] / rmsRED;

  float prev = bpmValid ? bpmFiltered : 0.0f;
  float qI, qR, qC;
  float bI = acfPeak(xIR, prev, qI);
  float bR = acfPeak(xRED, prev, qR);
  float bC = acfPeak(xC, prev, qC);

  // Pilih kanal dengan autokorelasi terbaik
  float bpm = 0, q = 0;
  if (bI > 0 && qI > q) {
    bpm = bI;
    q = qI;
  }
  if (bR > 0 && qR > q) {
    bpm = bR;
    q = qR;
  }
  if (bC > 0 && qC > q) {
    bpm = bC;
    q = qC;
  }

  if (bpm <= 0) {
    confLevel = 0;
    return;
  }

  bpmCandidate = bpm;
  lastQuality = q;

  // Amplitudo di frekuensi denyut (untuk PI, SNR spektral, dan SpO2)
  float f0 = bpm / 60.0f;
  float ampIR = lockinAmp(xIR, f0);
  float ampRED = lockinAmp(xRED, f0);
  perfusion = ampIR / dcIR;
  specQ = (ampIR * ampIR * 0.5f) / (float)(sqIR / HR_WIN);
  if (specQ > 1.0f) specQ = 1.0f;

  if (q >= HR_CONF_GOOD_Q && specQ >= HR_CONF_GOOD_SPECQ) confLevel = 2;
  else if (q >= HR_CONF_OK_Q) confLevel = 1;
  else confLevel = 0;

  // Smoothing adaptif BPM (responsif saat sinyal bagus, hati-hati saat lemah)
  float alpha = (confLevel == 2) ? 0.40f : (confLevel == 1) ? 0.25f
                                                            : 0.12f;

  if (!bpmValid) {
    bpmFiltered = bpm;
    bpmValid = true;
    pendingCount = 0;
  } else {
    float diff = fabsf(bpm - bpmFiltered);
    if (diff <= HR_BPM_JUMP_THRESHOLD) {
      bpmFiltered += alpha * (bpm - bpmFiltered);
      pendingCount = 0;
    } else {
      if (pendingCount > 0 && fabsf(bpm - pendingBpm) <= 8.0f) pendingCount++;
      else pendingCount = 1;
      pendingBpm = bpm;

      if (pendingCount >= HR_BPM_JUMP_CONFIRM) {
        bpmFiltered = 0.5f * bpmFiltered + 0.5f * bpm;
        pendingCount = 0;
      }
    }
  }
  lastBpmMillis = millis();

  // SpO2
  if (ampRED > 0 && ampIR > 0) lastR = (ampRED / dcRED) / (ampIR / dcIR);

  if ((confLevel == 1 || confLevel == 2) && perfusion >= HR_SPO2_MIN_PI && ampRED > 0) {
    float R = lastR;

    if (R > 0.1f && R < 3.0f) {
      float spo2 = -45.060f * R * R + 30.354f * R + 94.845f + HR_SPO2_OFFSET;
      if (spo2 > 100.0f) spo2 = 100.0f;

      if (spo2 >= 70.0f) {
        spo2Hist[spo2HistIdx] = spo2;
        spo2HistIdx = (spo2HistIdx + 1) % 5;
        if (spo2HistCount < 5) spo2HistCount++;

        float med = median5(spo2Hist, spo2HistCount);

        if (!spo2Valid) {
          spo2Filtered = med;
          spo2Valid = true;
        } else {
          spo2Filtered += HR_SPO2_EMA_ALPHA * (med - spo2Filtered);
        }
        spo2Reliable = (confLevel == 2);
        lastSpo2Millis = millis();
      }
    }
  }
}

// =====================================================
// Reset
// =====================================================
void resetWindow() {
  head = 0;
  sampleCount = 0;
  samplesSinceCalc = 0;
  warmup = HR_WARMUP_SAMPLES;
  needBaseline = true;
  absAvgIR = 0;
  absAvgRED = 0;
  hpIR.reset();
  lpIR.reset();
  hpRED.reset();
  lpRED.reset();
  memset(fIR, 0, sizeof(fIR));
  memset(fRED, 0, sizeof(fRED));
  memset(rIR, 0, sizeof(rIR));
  memset(rRED, 0, sizeof(rRED));
  memset(clipFlag, 0, sizeof(clipFlag));
  lastQuality = 0;
  bpmCandidate = 0;
  confLevel = 0;
}

void resetAll() {
  resetWindow();
  bpmFiltered = 0;
  bpmValid = false;
  pendingCount = 0;
  lastBpmMillis = 0;
  spo2Filtered = 0;
  spo2Valid = false;
  spo2HistCount = 0;
  spo2HistIdx = 0;
  lastSpo2Millis = 0;
  lastR = 0;
  perfusion = 0;
  specQ = 0;
  motionFrac = 0;
}

// =====================================================
// Integrasi: init, pelayanan sensor, dan tampilan ke Screen1
//   ui_jantung = BPM, ui_alarm = SpO2
//   "--" ditampilkan selama belum ada hasil (tidak ada kontak / masih mengukur)
// =====================================================
void hrInit() {
  if (!sensorDJAktif) return;

  // LED mode 2 = RED + IR, 400 sps dirata-rata 8x -> 50 Hz, pulse width 411 us (18 bit)
  sensorDJ.setup(HR_LED_START, HR_SENSOR_AVERAGING, 2, HR_SENSOR_SAMPLE_RATE, 411, 8192);
  applyLed();

  hpIR.highpass(0.5f, HR_FS);
  lpIR.lowpass(4.0f, HR_FS);
  hpRED.highpass(0.5f, HR_FS);
  lpRED.lowpass(4.0f, HR_FS);

  resetAll();
}

// Panggil sesering mungkin (juga saat layar mati) supaya FIFO sensor tidak meluap
void hrLayani() {
  if (!sensorDJAktif) return;

  sensorDJ.check();

  while (sensorDJ.available()) {
    uint32_t ir = sensorDJ.getFIFOIR();
    uint32_t red = sensorDJ.getFIFORed();
    sensorDJ.nextSample();

    latestIR = ir;
    latestRED = red;

    updateContact(ir);
    if (fingerDetected) processSample(ir, red);
  }

  if (fingerDetected && millis() - lastLedAdjust >= HR_LED_ADJUST_INTERVAL) {
    lastLedAdjust = millis();
    adaptLed();
  }
}

// Buang hasil yang sudah basi (tidak diperbarui > HR_STALE_MS)
void hrBuangBasi() {
  unsigned long now = millis();
  if (bpmValid && now - lastBpmMillis > HR_STALE_MS) {
    bpmValid = false;
    pendingCount = 0;
  }
  if (spo2Valid && now - lastSpo2Millis > HR_STALE_MS) {
    spo2Valid = false;
    spo2HistCount = 0;
    spo2HistIdx = 0;
  }
}

// Nilai akhir BPM / SpO2 sebagai int; 0 = belum ada hasil (layar menampilkan "--").
// Hasil hanya dianggap ada jika sensor menempel dan data window sudah penuh.
int hrBpmInt() {
  hrBuangBasi();
  if (fingerDetected && sampleCount >= HR_WIN && bpmValid) return (int)roundf(bpmFiltered);
  return 0;
}

int hrSpo2Int() {
  hrBuangBasi();
  if (fingerDetected && sampleCount >= HR_WIN && spo2Valid) return (int)roundf(spo2Filtered);
  return 0;
}

// Perbarui label BPM & SpO2 (dipanggil tiap 1 detik saat layar menyala)
void hrTampilkan() {
  static char lastBpmTxt[8] = "";
  static char lastSpo2Txt[8] = "";
  char bpmTxt[8] = "--";
  char spo2Txt[8] = "--";

  int bpm = hrBpmInt();
  int spo2 = hrSpo2Int();
  if (bpm > 0) snprintf(bpmTxt, sizeof(bpmTxt), "%03d", bpm);
  if (spo2 > 0) snprintf(spo2Txt, sizeof(spo2Txt), "%d%%", spo2);

  if (ui_jantung && strcmp(bpmTxt, lastBpmTxt) != 0) {
    lv_label_set_text(ui_jantung, bpmTxt);
    strcpy(lastBpmTxt, bpmTxt);
  }
  if (ui_alarm && strcmp(spo2Txt, lastSpo2Txt) != 0) {
    lv_label_set_text(ui_alarm, spo2Txt);
    strcpy(lastSpo2Txt, spo2Txt);
  }
}

unsigned long lastBatteryUpdate = 0;
const unsigned long batteryInterval = 5000;

void updateBattery() {
  bool charging = PMU.isCharging();
  int batteryPercent = PMU.getBatteryPercent();

  if (charging) {
    lv_obj_clear_flag(ui_Charging, LV_OBJ_FLAG_HIDDEN);
    return;
  } else {
    lv_obj_add_flag(ui_Charging, LV_OBJ_FLAG_HIDDEN);
  }

  if (batteryPercent >= 88) {
    lv_img_set_src(ui_Battery, &ui_img_b100_png);
  } else if (batteryPercent >= 63) {
    lv_img_set_src(ui_Battery, &ui_img_b75_png);
  } else if (batteryPercent >= 38) {
    lv_img_set_src(ui_Battery, &ui_img_b50_png);
  } else if (batteryPercent >= 13) {
    lv_img_set_src(ui_Battery, &ui_img_b25_png);
  } else {
    lv_img_set_src(ui_Battery, &ui_img_b00_png);
  }
}

// Paket data yang dikirim ke receiver. Receiver HARUS memakai struct yang sama
// (4 x int32, urutan sama). hr / spo2 = 0 berarti belum ada hasil ("--" di layar).
struct SendData {
  int32_t heartRate;  // BPM
  int32_t spo2;       // SpO2 (%)
  int32_t pause;      // 1 = tombol Pause aktif (ButtonEditESP dalam keadaan checked), 0 = tidak
  int32_t calibrate;  // 1 selama CALIBRATE_PULSE_MS setelah tombol Calibrate ditekan, lalu 0
};

#define ESPNOW_SEND_MS 500UL       // kirim berkala
#define CALIBRATE_PULSE_MS 1000UL  // lama nilai calibrate = 1 setelah tombol ditekan

unsigned long lastEspSend = 0;
unsigned long kalibrasiMulai = 0;
bool kalibrasiAktif = false;
bool espKirimSegera = false;

void sendData() {
  if (!espNowActive)
    return;

  SendData paket;
  paket.heartRate = hrBpmInt();
  paket.spo2 = hrSpo2Int();
  paket.pause = (ui_ButtonEditESP && lv_obj_has_state(ui_ButtonEditESP, LV_STATE_CHECKED)) ? 1 : 0;

  if (kalibrasiAktif && millis() - kalibrasiMulai >= CALIBRATE_PULSE_MS) kalibrasiAktif = false;
  paket.calibrate = kalibrasiAktif ? 1 : 0;

  esp_now_send(
    receiverMAC,
    (const uint8_t *)&paket,
    sizeof(paket));
}

// Panggil tiap loop (juga saat layar mati): cek link, kirim berkala, atau segera setelah tombol ditekan
void espNowLayani() {
  if (!espNowActive) return;
  espNowCekLink();
  if (espKirimSegera || millis() - lastEspSend >= ESPNOW_SEND_MS) {
    espKirimSegera = false;
    lastEspSend = millis();
    sendData();
  }
}

// Ambil label (child bertipe label) dari sebuah tombol
static lv_obj_t *labelDariTombol(lv_obj_t *btn) {
  if (!btn) return NULL;
  uint32_t n = lv_obj_get_child_cnt(btn);
  for (uint32_t i = 0; i < n; i++) {
    lv_obj_t *c = lv_obj_get_child(btn, i);
    if (lv_obj_check_type(c, &lv_label_class)) return c;
  }
  return NULL;
}

// Tombol Pause (toggle): ditekan -> pause = 1, tulisan "Start"; ditekan lagi -> pause = 0, tulisan "Pause"
void espPausePerbaruiLabel() {
  lv_obj_t *lbl = labelDariTombol(ui_ButtonEditESP);
  if (!lbl) return;
  bool paused = lv_obj_has_state(ui_ButtonEditESP, LV_STATE_CHECKED);
  lv_label_set_text(lbl, paused ? "Start" : "Pause");
}

void espPauseEvent(lv_event_t *e) {
  espPausePerbaruiLabel();
  espKirimSegera = true;  // kirim nilai baru segera
}

// Tombol Calibrate (sekali tekan, bukan toggle): calibrate = 1 selama CALIBRATE_PULSE_MS
void espCalibrateEvent(lv_event_t *e) {
  kalibrasiAktif = true;
  kalibrasiMulai = millis();
  espKirimSegera = true;
}

struct ReceiveData {
  uint8_t mode;
  int8_t value1;
  int8_t value2;
  int8_t value3;
};

ReceiveData receivedData;
volatile bool newDataReceived = false;

void onDataReceive(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (len != sizeof(ReceiveData)) {
    return;
  }
  memcpy(&receivedData, data, sizeof(receivedData));

  newDataReceived = true;
}


// ===================== LAYAR MATI & SHUTDOWN (tombol PWR lewat AXP2101) =====================
// - 10 detik tanpa sentuhan          -> layar hitam (CPU, Wi-Fi, ESP-NOW tetap aktif)
// - Sentuh/usap layar atau PWR singkat -> layar menyala lagi (di layar yang sama)
// - PWR tekan lama, lalu lepas        -> shutdown, hanya RTC yang hidup
// - Tahan PWR ~1 detik                -> board menyala lagi, jam RTC tetap lanjut
// Waktu layar mati dipilih dari menu SLEEP (urutan sama dengan opsi dropdown):
//   0 = never (tidak pernah mati), 1 = 5 dtk, 2 = 10 dtk (default), 3 = 15 dtk, 4 = 20 dtk
#define SLEEP_IDX_DEFAULT 2
const uint32_t sleepOpsiMs[] = { 0, 5000, 10000, 15000, 20000 };  // 0 = tidak pernah
const uint8_t sleepJumlahOpsi = sizeof(sleepOpsiMs) / sizeof(sleepOpsiMs[0]);
uint32_t sleepTimeoutMs = 10000UL;  // aktif; 0 = layar tidak pernah mati otomatis
Preferences pengaturan;             // disimpan di flash, tetap ada setelah restart/shutdown
#define PMU_POLL_MS 50UL            // jeda baca tombol PWR
#define SHUTDOWN_MAX_TUNGGU 8000UL  // batas tunggu tombol dilepas sebelum shutdown paksa
#define TOUCH_ABAIKAN_MS 400UL      // abaikan sentuhan sesaat setelah layar dibangunkan
#define POWERON_TAHAN 1             // 1 = menyalakan dari shutdown harus menahan PWR ~1 detik; 0 = bawaan AXP2101

#define PWR_TEKAN 1
#define PWR_SINGKAT 2
#define PWR_LAMA 4
#define PWR_LEPAS 8

bool layarTidur = false;
bool shutdownMenunggu = false;  // tekan lama terdeteksi, menunggu tombol dilepas
unsigned long shutdownMulai = 0;
unsigned long lastPmuPoll = 0;

// Aktifkan IRQ tombol PWR di AXP2101 (status dibaca lewat I2C, tidak perlu pin IRQ)
void initTombolPWR() {
  if (!pmuOk) return;
  PMU.disableIRQ(XPOWERS_AXP2101_ALL_IRQ);
  PMU.clearIrqStatus();
  PMU.enableIRQ(XPOWERS_AXP2101_PKEY_SHORT_IRQ | XPOWERS_AXP2101_PKEY_LONG_IRQ | XPOWERS_AXP2101_PKEY_NEGATIVE_IRQ | XPOWERS_AXP2101_PKEY_POSITIVE_IRQ);
#if POWERON_TAHAN
  PMU.setPowerKeyPressOnTime(XPOWERS_POWERON_1S);
#endif
}

// Hasil berupa kombinasi bit PWR_TEKAN / PWR_SINGKAT / PWR_LAMA / PWR_LEPAS
int bacaTombolPWR() {
  if (!pmuOk) return 0;
  uint64_t st = PMU.getIrqStatus();
  int h = 0;
  if (st & XPOWERS_AXP2101_PKEY_NEGATIVE_IRQ) h |= PWR_TEKAN;
  if (PMU.isPekeyShortPressIrq()) h |= PWR_SINGKAT;
  if (PMU.isPekeyLongPressIrq()) h |= PWR_LAMA;
  if (st & XPOWERS_AXP2101_PKEY_POSITIVE_IRQ) h |= PWR_LEPAS;
  if (st) PMU.clearIrqStatus();
  return h;
}

// Pilihan dropdown di menu SLEEP berubah -> terapkan & simpan
void sleepDropdownEvent(lv_event_t *e) {
  uint8_t idx = (uint8_t)lv_dropdown_get_selected(ui_Dropdown1);
  if (idx >= sleepJumlahOpsi) idx = SLEEP_IDX_DEFAULT;
  sleepTimeoutMs = sleepOpsiMs[idx];
  pengaturan.putUChar("sleepIdx", idx);
  lv_disp_trig_activity(NULL);  // mulai hitung idle dari nol
}

// Baca pilihan tersimpan (default 10 detik) dan tampilkan di dropdown
void sleepMuat() {
  pengaturan.begin("syip", false);
  uint8_t idx = pengaturan.getUChar("sleepIdx", SLEEP_IDX_DEFAULT);
  if (idx >= sleepJumlahOpsi) idx = SLEEP_IDX_DEFAULT;
  sleepTimeoutMs = sleepOpsiMs[idx];
  // Tanpa "\n" di akhir supaya tidak ada opsi kosong ke-6
  lv_dropdown_set_options(ui_Dropdown1, "never\n5 detik\n10 detik\n15 detik\n20 detik");
  lv_dropdown_set_selected(ui_Dropdown1, idx);
  lv_obj_add_event_cb(ui_Dropdown1, sleepDropdownEvent, LV_EVENT_VALUE_CHANGED, NULL);
}

void layarOff() {
  if (layarTidur) return;
  layarTidur = true;
  gfx->fillScreen(0x0000);  // hitamkan dulu
  gfx->setBrightness(0);
  gfx->displayOff();
}

void layarOn() {
  if (!layarTidur) return;
  gfx->displayOn();
  gfx->setBrightness(brightnessSekarang);

  FT3168->IIC_Interrupt_Flag = false;
  touching = false;
  touchBlockUntil = millis() + TOUCH_ABAIKAN_MS;
  clearPressedStateRecursive(lv_scr_act());
  lv_obj_invalidate(lv_scr_act());  // gambar ulang seluruh layar
  lv_disp_trig_activity(NULL);      // reset hitungan idle
  lastMillis = 0;
  layarTidur = false;
}

// Matikan semua output AXP2101; RTC tetap dipasok baterai
void shutdownRTCsaja() {
  delay(300);
  gfx->fillScreen(0x0000);
  gfx->setBrightness(0);
  gfx->displayOff();
  PMU.shutdown();
  delay(2000);
  // Sampai sini berarti board masih hidup (mis. USB terpasang sehingga tetap dipasok)
  shutdownMenunggu = false;
  layarTidur = true;
}

// Nyalakan BUZZER selama 3 detik
void buzzerButtonEvent(lv_event_t *e) {
  digitalWrite(BUZZER_PIN, HIGH);
  buzzerAktif = true;
  buzzerMulai = millis();
}

// Matikan BUZZER secara non-blocking
void buzzerLayani() {
  if (buzzerAktif && millis() - buzzerMulai >= BUZZER_DURATION_MS) {
    digitalWrite(BUZZER_PIN, LOW);
    buzzerAktif = false;
  }
}

void updateESPNowIcons() {
  // ESP-NOW mati: sembunyikan kedua gambar
  if (!espNowActive) {
    lv_obj_add_flag(ui_ESPConnect, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(ui_ESPConnect2, LV_OBJ_FLAG_HIDDEN);
    return;
  }

  lv_obj_clear_flag(ui_ESPConnect, LV_OBJ_FLAG_HIDDEN);
  lv_obj_clear_flag(ui_ESPConnect2, LV_OBJ_FLAG_HIDDEN);

  // Biru hanya ketika komunikasi berhasil
  lv_opa_t recolorOpacity =
    espLinked ? LV_OPA_COVER : LV_OPA_TRANSP;

  lv_color_t blue = lv_color_hex(0x168BFF);

  lv_obj_set_style_img_recolor(
    ui_ESPConnect, blue, LV_PART_MAIN);
  lv_obj_set_style_img_recolor_opa(
    ui_ESPConnect, recolorOpacity, LV_PART_MAIN);

  lv_obj_set_style_img_recolor(
    ui_ESPConnect2, blue, LV_PART_MAIN);
  lv_obj_set_style_img_recolor_opa(
    ui_ESPConnect2, recolorOpacity, LV_PART_MAIN);
}



void setup() {
  if (!rtc.begin(Wire, IIC_SDA, IIC_SCL)) {
    while (1) {
      delay(1000);
    }
  }
  initPMU();
  initTombolPWR();
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // MAX30102 harus di-begin dulu; tanpa ini sensorDJ.check() membaca pointer I2C NULL -> crash
  sensorDJAktif = sensorDJ.begin(Wire, I2C_SPEED_FAST);
  hrInit();  // konfigurasi MAX30102 + filter BPM/SpO2 (hanya jika sensor terdeteksi)

  while (FT3168->begin() == false) {
    delay(2000);
  }

  gfx->begin();
  gfx->setBrightness(200);
  lv_init();

  FT3168->IIC_Write_Device_State(FT3168->Arduino_IIC_Touch::Device::TOUCH_POWER_MODE,
                                 FT3168->Arduino_IIC_Touch::Device_Mode::TOUCH_POWER_MONITOR);


  lv_disp_draw_buf_init(&draw_buf, buf, NULL, LCD_WIDTH * LCD_HEIGHT / 10);

  /*Initialize the display*/
  static lv_disp_drv_t disp_drv;
  lv_disp_drv_init(&disp_drv);
  /*Change the following line to your display resolution*/
  disp_drv.hor_res = LCD_WIDTH;
  disp_drv.ver_res = LCD_HEIGHT;
  disp_drv.flush_cb = my_disp_flush;
  disp_drv.draw_buf = &draw_buf;
  lv_disp_drv_register(&disp_drv);

  /*Initialize the (dummy) input device driver*/
  static lv_indev_drv_t indev_drv;
  lv_indev_drv_init(&indev_drv);
  indev_drv.type = LV_INDEV_TYPE_POINTER;
  indev_drv.read_cb = my_touchpad_read;
  lv_indev_drv_register(&indev_drv);

  const esp_timer_create_args_t lvgl_tick_timer_args = {
    .callback = &example_increase_lvgl_tick,
    .name = "lvgl_tick"
  };

  const esp_timer_create_args_t reboot_timer_args = {
    .callback = &example_increase_reboot,
    .name = "reboot"
  };

  esp_timer_handle_t lvgl_tick_timer = NULL;
  esp_timer_create(&lvgl_tick_timer_args, &lvgl_tick_timer);
  esp_timer_start_periodic(lvgl_tick_timer, EXAMPLE_LVGL_TICK_PERIOD_MS * 1000);

  ui_init();
  homeScreen = lv_scr_act();

  sleepMuat();  // menu SLEEP: nilai tersimpan / default 10 detik

  // Screen Date: tombol +/- , nilai awal dari RTC asli, tombol Save -> RTC
  dtPasangEvent();
  dtMuatDariRTC();
  lv_obj_add_event_cb(ui_ScreenDate, dateScreenLoadCb, LV_EVENT_SCREEN_LOAD_START, NULL);
  lv_obj_add_event_cb(ui_ButtonSimpanDT, simpanDateTimeEvent, LV_EVENT_CLICKED, NULL);
  espLinked = false;
  espNowLastSuccess = 0;
  updateESPNowIcons();

  // lv_obj_add_flag(ui_ESPConnect, LV_OBJ_FLAG_HIDDEN);
  // lv_obj_add_flag(ui_ESPConnect2, LV_OBJ_FLAG_HIDDEN);

  lv_obj_add_event_cb(
    lv_scr_act(),
    gesture_event_cb,
    LV_EVENT_GESTURE,
    NULL);

  // Gesture Screen Senter
  lv_obj_add_event_cb(
    ui_ScreenSenter,
    gesture_event_cb,
    LV_EVENT_GESTURE,
    NULL);

  lv_obj_add_event_cb(
    ui_SliderBrightness1,
    brightness_event_cb,
    LV_EVENT_VALUE_CHANGED,
    NULL);

  lv_obj_add_event_cb(
    ui_Senter1,
    senter_event_cb,
    LV_EVENT_CLICKED,
    NULL);

  lv_obj_add_event_cb(
    ui_ButtonConnect,
    espNowButtonEvent,
    LV_EVENT_CLICKED,
    NULL);

  lv_obj_add_event_cb(
    ui_buzzerbutton,
    buzzerButtonEvent,
    LV_EVENT_CLICKED,
    NULL);

  // ESP-NOW: Pause (ButtonEditESP) = toggle, Calibrate (ButtonSimpanESP) = sekali tekan
  lv_obj_add_flag(ui_ButtonEditESP, LV_OBJ_FLAG_CHECKABLE);
  lv_obj_clear_flag(ui_ButtonSimpanESP, LV_OBJ_FLAG_CHECKABLE);
  lv_obj_clear_state(ui_ButtonSimpanESP, LV_STATE_CHECKED);

  lv_obj_add_event_cb(ui_ButtonEditESP, espPauseEvent, LV_EVENT_VALUE_CHANGED, NULL);
  lv_obj_add_event_cb(ui_ButtonSimpanESP, espCalibrateEvent, LV_EVENT_CLICKED, NULL);

  espPausePerbaruiLabel();  // awal: "Pause"
  espNowUpdateLabel();      // awal: "Connect"
}

static void espNowButtonEvent(lv_event_t *e) {
  toggleESPNow();
}


void loop() {


  // Tombol PWR (dibaca lewat I2C AXP2101)
  if (millis() - lastPmuPoll >= PMU_POLL_MS) {
    lastPmuPoll = millis();
    int tombol = bacaTombolPWR();
    if (tombol & PWR_SINGKAT) {
      if (layarTidur) layarOn();
      else lv_disp_trig_activity(NULL);
    }
    if (tombol & PWR_LAMA) {
      shutdownMenunggu = true;
      shutdownMulai = millis();
      layarOff();
    }
    if ((tombol & PWR_LEPAS) && shutdownMenunggu) {
      shutdownRTCsaja();
    }
  }
  // Failsafe: tombol tak kunjung terdeteksi lepas
  if (shutdownMenunggu && millis() - shutdownMulai > SHUTDOWN_MAX_TUNGGU) {
    shutdownRTCsaja();
  }

  // Layar mati: LVGL dilewati, sentuhan/usapan membangunkan layar
  if (layarTidur) {
    if (FT3168->IIC_Interrupt_Flag) {
      FT3168->IIC_Interrupt_Flag = false;
      if (!shutdownMenunggu) layarOn();
    }
    hrLayani();
    espNowLayani();
    buzzerLayani();
    delay(10);
    return;
  }

  // Layar mati otomatis: tidak ada sentuhan selama sleepTimeoutMs (kecuali mode senter / "never")
  if (pmuOk && !senterAktif && sleepTimeoutMs > 0 && lv_disp_get_inactive_time(NULL) >= sleepTimeoutMs) {
    layarOff();
    return;
  }


  if (millis() - lastBatteryUpdate >= batteryInterval) {
    lastBatteryUpdate = millis();
    updateBattery();
  }

  hrLayani();
  espNowLayani();
  buzzerLayani();
  lv_timer_handler();
  delay(5);

  if (espNowActive) {
    if (espLinked && millis() - espNowLastSuccess > ESPNOW_LINK_TIMEOUT_MS) {
      espLinked = false;
    }
  }
  updateESPNowIcons();

  if (millis() - lastMillis > 1000) {
    lastMillis = millis();

    RTC_DateTime datetime = rtc.getDateTime();
    // JAM
    snprintf(bufJam, sizeof(bufJam), "%02d:%02d", datetime.getHour(), datetime.getMinute());
    lv_label_set_text(ui_uiLabelTime, bufJam);

    // DETIK
    snprintf(bufDetik, sizeof(bufDetik), "%02d", datetime.getSecond());
    lv_label_set_text(ui_detik, bufDetik);

    // TANGGAL
    snprintf(bufTanggal, sizeof(bufTanggal), "%02d %s %04d", datetime.getDay(), namaBulan[constrain(datetime.getMonth(), 1, 12) - 1], datetime.getYear());
    lv_label_set_text(ui_tanggal, bufTanggal);

    // HARI
    int hari = hitungHari(datetime.getYear(), datetime.getMonth(), datetime.getDay());
    snprintf(bufHari, sizeof(bufHari), "%s", namaHari[hari]);
    lv_label_set_text(ui_Hari, bufHari);

    // BPM (ui_jantung) & SpO2 (ui_alarm)
    hrTampilkan();
  }
}
