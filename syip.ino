#include <lvgl.h>
#include <Wire.h>
#include <Arduino.h>
#include "pin_config.h"
#include "XPowersLib.h"
#include "lv_conf.h"
#include "Arduino_GFX_Library.h"
#include "Arduino_DriveBus_Library.h"
#include <ESP_IOExpander_Library.h>
#include "HWCDC.h"
#include "ui.h"
#include "SensorPCF85063.hpp"

#define _EXAMPLE_CHIP_CLASS(name, ...) ESP_IOExpander_##name(__VA_ARGS__)
#define EXAMPLE_CHIP_CLASS(name, ...) _EXAMPLE_CHIP_CLASS(name, ##__VA_ARGS__)

int bri = 120; // brightness
XPowersPMU power;
ESP_IOExpander *expander = NULL;

bool pmu_flag = 1;
bool adc_switch = false;

int brightness[5] = {80, 120, 160, 200, 255};
int bright = 2;

HWCDC USBSerial;
#define EXAMPLE_LVGL_TICK_PERIOD_MS 2

static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[LCD_WIDTH * LCD_HEIGHT / 10];

SensorPCF85063 rtc;
uint32_t lastMillis;

// --- VARIABEL TAMBAHAN UNTUK FITUR SLEEP ---
uint32_t last_activity_time = 0; // Menyimpan timestamp interaksi layar terakhir
bool is_sleeping = false;        // Status apakah layar sedang mati/sleep

// Array string untuk mengonversi angka hari (0-6) menjadi teks nama hari singkat
const char *days_of_week[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};

Arduino_DataBus *bus = new Arduino_ESP32QSPI(
  LCD_CS /* CS */, LCD_SCLK /* SCK */, LCD_SDIO0 /* SDIO0 */, LCD_SDIO1 /* SDIO1 */,
  LCD_SDIO2 /* SDIO2 */, LCD_SDIO3 /* SDIO3 */
);

Arduino_SH8601 *gfx = new Arduino_SH8601(bus, -1 /* RST */, 0 /* rotation */, LCD_WIDTH, LCD_HEIGHT);

std::shared_ptr<Arduino_IIC_DriveBus> IIC_Bus = std::make_shared<Arduino_HWIIC>(IIC_SDA, IIC_SCL, &Wire);

void Arduino_IIC_Touch_Interrupt(void);
std::unique_ptr<Arduino_IIC> FT3168(new Arduino_FT3x68(IIC_Bus, FT3168_DEVICE_ADDRESS,
                                                         DRIVEBUS_DEFAULT_VALUE, TP_INT, Arduino_IIC_Touch_Interrupt));

extern "C" void brightMax(lv_event_t * e) {
  gfx->setBrightness(255);
  USBSerial.println("Event brightMax dipanggil!");
}

void adcOn() {
  power.enableTemperatureMeasure();
  power.enableBattDetection();
  power.enableVbusVoltageMeasure();
  power.enableBattVoltageMeasure();
  power.enableSystemVoltageMeasure();
}

void adcOff() {
  power.disableTemperatureMeasure();
  power.disableBattDetection();
  power.disableVbusVoltageMeasure();
  power.disableBattVoltageMeasure();
  power.disableSystemVoltageMeasure();
}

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
  lv_tick_inc(EXAMPLE_LVGL_TICK_PERIOD_MS);
}

/* Read touchpad */
void my_touchpad_read(lv_indev_drv_t *indev_driver, lv_indev_data_t *data) {
  int32_t touchX = FT3168->IIC_Read_Device_Value(FT3168->Arduino_IIC_Touch::Value_Information::TOUCH_COORDINATE_X);
  int32_t touchY = FT3168->IIC_Read_Device_Value(FT3168->Arduino_IIC_Touch::Value_Information::TOUCH_COORDINATE_Y);

  if (FT3168->IIC_Interrupt_Flag == true) {
    FT3168->IIC_Interrupt_Flag = false;
    data->state = LV_INDEV_STATE_PR;

    data->point.x = touchX;
    data->point.y = touchY;

    // 1. SETIAP ADA SENTUHAN: Reset timer hitung mundur sleep
    last_activity_time = millis();

    // 2. JIKA LAYAR SEDANG SLEEP: Bangunkan layar kembali
    if (is_sleeping) {
      is_sleeping = false;
      gfx->setBrightness(brightness[bright]); // Nyalakan layar kembali
      USBSerial.println("Sentuhan terdeteksi -> Layar Bangun!");
    }

    USBSerial.print("Data x ");
    USBSerial.print(touchX);
    USBSerial.print(" Data y ");
    USBSerial.println(touchY);
  } else {
    data->state = LV_INDEV_STATE_REL;
  }
}

void setFlag(void) {
  pmu_flag = true;
}

void setup() {
  USBSerial.begin(115200);
  pinMode(PA, OUTPUT);
  digitalWrite(PA, HIGH);

  Wire.begin(IIC_SDA, IIC_SCL);

  if (!rtc.begin(Wire, IIC_SDA, IIC_SCL)) {
    USBSerial.println("Failed to find PCF8563 - check your wiring!");
    while (1) {
      delay(1000);
    }
  }

  // ------------------------------------------------------------------
  // ATUR WAKTU RTC DI SINI (Format: Tahun, Bulan, Tanggal, Jam, Menit, Detik)
  // ------------------------------------------------------------------
  rtc.setDateTime(2026, 8, 6, 20, 30, 0); // Contoh: 6 Agustus 2026, jam 20:30:00

  expander = new EXAMPLE_CHIP_CLASS(TCA95xx_8bit, (i2c_port_t)0, ESP_IO_EXPANDER_I2C_TCA9554_ADDRESS_000, IIC_SCL, IIC_SDA);

  bool result = power.begin(Wire, AXP2101_SLAVE_ADDRESS, IIC_SDA, IIC_SCL);
  if (result == false) {
    USBSerial.println("PMU is not online...");
    while (1) delay(50);
  }

  expander->init();
  expander->begin();
  expander->pinMode(5, INPUT);
  expander->pinMode(4, INPUT);
  expander->pinMode(1, OUTPUT);
  expander->pinMode(2, OUTPUT);
  expander->digitalWrite(1, LOW);
  expander->digitalWrite(2, LOW);
  delay(20);
  expander->digitalWrite(1, HIGH);
  expander->digitalWrite(2, HIGH);

  int pmu_irq = expander->digitalRead(5);
  if (pmu_irq == 1) {
    setFlag();
  }

  power.disableIRQ(XPOWERS_AXP2101_ALL_IRQ);
  power.setChargeTargetVoltage(3);
  power.clearIrqStatus();
  power.enableIRQ(XPOWERS_AXP2101_PKEY_SHORT_IRQ);

  adcOn();

  while (FT3168->begin() == false) {
    USBSerial.println("FT3168 initialization fail");
    delay(2000);
  }
  USBSerial.println("FT3168 initialization successfully");

  gfx->begin();
  gfx->setBrightness(brightness[bright]);
  lv_init();

  FT3168->IIC_Write_Device_State(FT3168->Arduino_IIC_Touch::Device::TOUCH_POWER_MODE,
                                 FT3168->Arduino_IIC_Touch::Device_Mode::TOUCH_POWER_MONITOR);

  lv_disp_draw_buf_init(&draw_buf, buf, NULL, LCD_WIDTH * LCD_HEIGHT / 10);

  static lv_disp_drv_t disp_drv;
  lv_disp_drv_init(&disp_drv);
  disp_drv.hor_res = LCD_WIDTH;
  disp_drv.ver_res = LCD_HEIGHT;
  disp_drv.flush_cb = my_disp_flush;
  disp_drv.draw_buf = &draw_buf;
  lv_disp_drv_register(&disp_drv);

  static lv_indev_drv_t indev_drv;
  lv_indev_drv_init(&indev_drv);
  indev_drv.type = LV_INDEV_TYPE_POINTER;
  indev_drv.read_cb = my_touchpad_read;
  lv_indev_drv_register(&indev_drv);

  const esp_timer_create_args_t lvgl_tick_timer_args = {
    .callback = &example_increase_lvgl_tick,
    .name = "lvgl_tick"
  };

  esp_timer_handle_t lvgl_tick_timer = NULL;
  esp_timer_create(&lvgl_tick_timer_args, &lvgl_tick_timer);
  esp_timer_start_periodic(lvgl_tick_timer, EXAMPLE_LVGL_TICK_PERIOD_MS * 1000);

  ui_init();

  // Catat waktu awal saat booting untuk kalkulasi timeout
  last_activity_time = millis();
}

void loop() {
  lv_timer_handler();
  delay(5);

  uint32_t status = power.getIrqStatus();
  if (power.isPekeyShortPressIrq()) {
    adcOff();
    power.shutdown();
  }
  power.clearIrqStatus();

  // -------------------------------------------------------------------
  // LOGIC DETEKSI SLEEP (TIMEOUT 6 DETIK = 6000 MILIDETIK)
  // -------------------------------------------------------------------
  if (!is_sleeping && (millis() - last_activity_time > 15000)) {
    is_sleeping = true;
    gfx->setBrightness(0); // Matikan kecerahan layar (Screen Sleep)
    USBSerial.println("Tidak ada sentuhan selama 6 detik -> Layar Sleep!");
  }

  // Memperbarui UI setiap 1 detik
  if (millis() - lastMillis > 1000) {
    lastMillis = millis();
    RTC_DateTime datetime = rtc.getDateTime();

    // 1. BUAT BUFFER TEKS UNTUK JAM, MENIT, DETIK
    char buf_h[4], buf_m[4], buf_s[4];
    snprintf(buf_h, sizeof(buf_h), "%02d", datetime.getHour());
    snprintf(buf_m, sizeof(buf_m), "%02d", datetime.getMinute());
    snprintf(buf_s, sizeof(buf_s), "%02d", datetime.getSecond());

    // 2. BUAT BUFFER TEKS UNTUK BULAN & TANGGAL (Format: MM-DD)
    char buf_date[8];
    snprintf(buf_date, sizeof(buf_date), "%02d-%02d", datetime.getMonth(), datetime.getDay());

    // 3. AMBIL HARI DARI ARRAY (0 = SUN, 1 = MON, DST)
    uint8_t day_index = datetime.getWeek();
    if (day_index > 6) day_index = 0; // Proteksi agar tidak out-of-bounds index

    // 4. UPDATE SELURUH LABEL DI UI SQUARELINE
    lv_label_set_text(ui_hourLBL, buf_h);
    lv_label_set_text(ui_minuteLBL, buf_m);
    lv_label_set_text(ui_secLBL, buf_s);
    lv_label_set_text(ui_dateLBL, buf_date);
    lv_label_set_text(ui_dayLBL, days_of_week[day_index]);
  }
}