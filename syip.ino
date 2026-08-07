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

XPowersPMU power;
ESP_IOExpander *expander = NULL;

bool pmu_flag = 1;
bool adc_switch = false;

int current_brightness = 120;

HWCDC USBSerial;
#define EXAMPLE_LVGL_TICK_PERIOD_MS 2

static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[LCD_WIDTH * LCD_HEIGHT / 10];

SensorPCF85063 rtc;
uint32_t lastMillis;

// --- VARIABEL UNTUK FITUR SLEEP TIMEOUT ---
uint32_t last_activity_time = 0; // Timestamp interaksi layar terakhir
bool is_sleeping = false;        // Status sleep layar

// Array nama hari singkat (0 = SUN, 1 = MON, dst.)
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

    // 1. Reset timer timeout sleep setiap ada sentuhan/gestur swipe
    last_activity_time = millis();

    // 2. Bangunkan layar jika sedang dalam keadaan sleep
    if (is_sleeping) {
      is_sleeping = false;
      gfx->setBrightness(current_brightness); // Nyalakan kecerahan layar
      USBSerial.println("Sentuhan / Swipe terdeteksi -> Layar Bangun!");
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

// ===================================================================
// FUNGSI UTILITAS: SINKRONISASI POSISI ROLLER DENGAN PROTEKSI AMAN
// ===================================================================
extern "C" void sync_rollers_with_rtc(lv_event_t * e) {
    RTC_DateTime now = rtc.getDateTime();

    // 1. Hitung indeks berdasarkan data RTC
    int day_idx   = now.getDay() - 1;           // Tgl 1 = Indeks 0
    int month_idx = now.getMonth() - 1;         // Bln 1 = Indeks 0
    int year_idx  = now.getYear() - 2024;       // Thn 2024 = Indeks 0
    int hour_idx  = now.getHour();              // Jam 00 = Indeks 0
    int min_idx   = now.getMinute();            // Menit 00 = Indeks 0
    int sec_idx   = now.getSecond();            // Detik 00 = Indeks 0

    // 2. Safety Check (Cegah nilai negatif / diluar batas agar Roller tidak glitch)
    if (day_idx < 0 || day_idx > 30)    day_idx = 0;
    if (month_idx < 0 || month_idx > 11)  month_idx = 0;
    if (year_idx < 0 || year_idx > 10)   year_idx = 0; // Maksimal rentang 10 tahun (2024 - 2034)
    if (hour_idx < 0 || hour_idx > 23)   hour_idx = 0;
    if (min_idx < 0 || min_idx > 59)    min_idx = 0;
    if (sec_idx < 0 || sec_idx > 59)    sec_idx = 0;

    // 3. Set posisi Roller secara aman
    lv_roller_set_selected(ui_RollerDay,   day_idx,   LV_ANIM_OFF);
    lv_roller_set_selected(ui_RollerMonth, month_idx, LV_ANIM_OFF);
    lv_roller_set_selected(ui_RollerYear,  year_idx,  LV_ANIM_OFF);

    lv_roller_set_selected(ui_RollerHour,  hour_idx,  LV_ANIM_OFF);
    lv_roller_set_selected(ui_RollerMin,   min_idx,   LV_ANIM_OFF);
    lv_roller_set_selected(ui_RollerSec,   sec_idx,   LV_ANIM_OFF);

    USBSerial.println("Posisi Roller berhasil disesuaikan dengan aman!");
}

// ===================================================================
// CALLBACK EVENT: PENGATURAN KECERAHAN (SLIDER)
// ===================================================================
extern "C" void change_brightness(lv_event_t * e) {
    lv_obj_t * slider = lv_event_get_target(e);
    current_brightness = (int)lv_slider_get_value(slider);
    gfx->setBrightness(current_brightness);
    
    USBSerial.print("Brightness diubah ke: ");
    USBSerial.println(current_brightness);
}

// ===================================================================
// CALLBACK EVENT: DIPANGGIL SAAT MEMBUKA/MEMASUKI SCREEN SETTINGS
// ===================================================================
extern "C" void open_set_datetime_screen(lv_event_t * e) {
    sync_rollers_with_rtc(e);
}

// ===================================================================
// CALLBACK EVENT: MENYIMPAN WAKTU & TANGGAL DARI ROLLER KE RTC
// ===================================================================
extern "C" void save_datetime_event(lv_event_t * e) {
    // 1. Baca nilai Tanggal dari Roller (Indeks + Offset)
    int selected_day   = 1 + lv_roller_get_selected(ui_RollerDay);     // Indeks 0 = Tanggal 1
    int selected_month = 1 + lv_roller_get_selected(ui_RollerMonth);   // Indeks 0 = Bulan 1
    int selected_year  = 2024 + lv_roller_get_selected(ui_RollerYear); // Indeks 0 = Tahun 2024

    // 2. Baca nilai Waktu dari Roller
    int selected_hour   = lv_roller_get_selected(ui_RollerHour);   // Indeks 0 = Jam 00
    int selected_minute = lv_roller_get_selected(ui_RollerMin);    // Indeks 0 = Menit 00
    int selected_second = lv_roller_get_selected(ui_RollerSec);    // Indeks 0 = Detik 00

    // 3. Simpan settingan baru ke RTC PCF85063
    rtc.setDateTime(selected_year, selected_month, selected_day, selected_hour, selected_minute, selected_second);

    USBSerial.printf("RTC BERHASIL DIPERBARUI: %04d-%02d-%02d %02d:%02d:%02d\n", 
                     selected_year, selected_month, selected_day, 
                     selected_hour, selected_minute, selected_second);
}

void setup() {
  USBSerial.begin(115200);
  pinMode(PA, OUTPUT);
  digitalWrite(PA, HIGH);

  Wire.begin(IIC_SDA, IIC_SCL);

  if (!rtc.begin(Wire, IIC_SDA, IIC_SCL)) {
    USBSerial.println("Failed to find PCF85063 - check your wiring!");
    while (1) {
      delay(1000);
    }
  }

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
  gfx->setBrightness(current_brightness);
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

  // Inisialisasi UI dari SquareLine Studio
  ui_init();

  // Catat waktu awal booting untuk timer sleep
  last_activity_time = millis();
}

void loop() {
  lv_timer_handler(); // Memproses grafik, gesture swipe, dan perpindahan screen
  delay(5);

  uint32_t status = power.getIrqStatus();
  if (power.isPekeyShortPressIrq()) {
    adcOff();
    power.shutdown();
  }
  power.clearIrqStatus();

  // -------------------------------------------------------------------
  // DETEKSI SLEEP SCREEN TIMEOUT (15000 MS = 15 DETIK)
  // -------------------------------------------------------------------
  if (!is_sleeping && (millis() - last_activity_time > 15000)) {
    is_sleeping = true;
    gfx->setBrightness(0); // Padamkan layar
    USBSerial.println("Tidak ada interaksi selama 15 detik -> Layar Sleep!");
  }

  // -------------------------------------------------------------------
  // UPDATE DISPLAY JAM & TANGGAL (BERJALAN SETIAP 1 DETIK)
  // -------------------------------------------------------------------
  if (millis() - lastMillis > 1000) {
    lastMillis = millis();
    RTC_DateTime datetime = rtc.getDateTime();

    char buf_h[4], buf_m[4], buf_s[4];
    snprintf(buf_h, sizeof(buf_h), "%02d", datetime.getHour());
    snprintf(buf_m, sizeof(buf_m), "%02d", datetime.getMinute());
    snprintf(buf_s, sizeof(buf_s), "%02d", datetime.getSecond());

    char buf_date[8];
    snprintf(buf_date, sizeof(buf_date), "%02d-%02d", datetime.getDay(), datetime.getMonth());

    uint8_t day_index = datetime.getWeek();
    if (day_index > 6) day_index = 0;

    // Perbarui label waktu pada Screen1
    lv_label_set_text(ui_hourLBL, buf_h);
    lv_label_set_text(ui_minuteLBL, buf_m);
    lv_label_set_text(ui_secLBL, buf_s);
    lv_label_set_text(ui_dateLBL, buf_date);
    lv_label_set_text(ui_dayLBL, days_of_week[day_index]);
  }
}