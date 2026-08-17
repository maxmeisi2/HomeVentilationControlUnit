
#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include <Wire.h>
#include <lvgl.h>
#include <TouchDrvGT911.hpp>
#define XPOWERS_CHIP_AXP2101
#include <XPowersLib.h>
#include "ui/ui.h"

// ---------------------------------------------------------------------------
// Pin-Definitionen (Schaltplan ESP32-S3-Touch-LCD-4B)
// ---------------------------------------------------------------------------

// I2C-Bus (TCA9554 Expander + Touch + RTC + IMU + PMU)
#define IIC_SDA   47
#define IIC_SCL   48

// TCA9554PWR I2C GPIO-Expander (Adresse 0x20)
#define EXPANDER_ADDR     0x20
#define EXP_LCD_CS        0
#define EXP_LCD_SDA       1
#define EXP_LCD_SCL       2
#define EXP_TOUCH_RST     5
#define EXP_TOUCH_INT     6
#define EXP_LCD_RST       7

// RGB-Panel-Pins (ST7701 Pixeldaten)
#define LCD_DE     17
#define LCD_VSYNC   3
#define LCD_HSYNC  46
#define LCD_PCLK    9
#define LCD_R0     10
#define LCD_R1     11
#define LCD_R2     12
#define LCD_R3     13
#define LCD_R4     14
#define LCD_G0     21
#define LCD_G1      8
#define LCD_G2     18
#define LCD_G3     45
#define LCD_G4     38
#define LCD_G5     39
#define LCD_B0     40
#define LCD_B1     41
#define LCD_B2     42
#define LCD_B3      2
#define LCD_B4      1
#define LCD_BL      4

// Display-Auflösung
#define LCD_WIDTH  480
#define LCD_HEIGHT 480

// PWM Backlight Konfiguration
#define LCD_BL_PWM_CHANNEL 0
#define LCD_BL_FREQ        1000  // Normalfrequenz (auch waehrend des Abdimm-Fades) - 40Hz selbst ist im mittleren Helligkeitsbereich sichtbar als Flimmern
#define LCD_BL_DIM_MIN_FREQ 40   // NUR wenn die Minimalhelligkeit (LCD_BL_DIM_MIN_PERCENT) tatsaechlich erreicht ist wird auf diese niedrige Frequenz umgeschaltet
#define LCD_BL_RESOLUTION  11    // 11-Bit noetig, damit der LEDC-Timerteiler auch bei LCD_BL_DIM_MIN_FREQ im gueltigen Bereich bleibt (max. Integer-Teiler ca. 1023)
#define LCD_BL_MAX_DUTY    ((1u << LCD_BL_RESOLUTION) - 1) // hoechster gueltiger ledcWrite()-Wert fuer die aktuelle Aufloesung
#define LCD_BL_ACTIVE_LOW  1
#define LCD_BL_BRIGHTNESS_PERCENT 90 // Helligkeit bei "100%" (entspricht dem alten LCD_BL_BRIGHTNESS=230 von 255, jetzt aufloesungsunabhaengig als Prozentsatz)
#define LCD_BL_USE_PWM     1

// ---------------------------------------------------------------------------
// GFX-Objekte
// ---------------------------------------------------------------------------

Arduino_XCA9554SWSPI *expander = new Arduino_XCA9554SWSPI(
    EXP_LCD_RST, EXP_LCD_CS, EXP_LCD_SCL, EXP_LCD_SDA,
    &Wire, EXPANDER_ADDR);

Arduino_ESP32RGBPanel *rgbpanel = new Arduino_ESP32RGBPanel(
    LCD_DE, LCD_VSYNC, LCD_HSYNC, LCD_PCLK,
    LCD_R0, LCD_R1, LCD_R2, LCD_R3, LCD_R4,
    LCD_G0, LCD_G1, LCD_G2, LCD_G3, LCD_G4, LCD_G5,
    LCD_B0, LCD_B1, LCD_B2, LCD_B3, LCD_B4,
    1 /* hsync_polarity */, 10 /* hsync_front_porch */, 8 /* hsync_pulse_width */, 50 /* hsync_back_porch */,
    1 /* vsync_polarity */, 10 /* vsync_front_porch */, 8 /* vsync_pulse_width */, 20 /* vsync_back_porch */);
    // prefer_speed bewusst auf Default belassen: 16MHz verursachte instabiles Bild (Signalintegritaet der Verkabelung reicht nicht)

Arduino_RGB_Display *gfx = new Arduino_RGB_Display(
    LCD_WIDTH, LCD_HEIGHT, rgbpanel, 0 /* rotation */, true /* auto_flush */,
    expander, GFX_NOT_DEFINED /* RST */,
    st7701_type1_init_operations, sizeof(st7701_type1_init_operations));

// Touch-Controller
TouchDrvGT911 touch;

// PMU
XPowersAXP2101 pmu;

// ---------------------------------------------------------------------------
// LVGL-Buffer und Callbacks
// ---------------------------------------------------------------------------

#define DRAW_BUF_SIZE (LCD_WIDTH * 40)
static lv_disp_draw_buf_t draw_buf;
static lv_color_t *buf1 = NULL;

/* Display-Flush-Callback für LVGL */
void my_disp_flush_cb(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);
    
    // Buffer direkt über Arduino_GFX auf das Display schreiben
    gfx->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)&color_p->full, w, h);
    
    lv_disp_flush_ready(disp_drv);
}

/* Touch-Read-Callback für LVGL */
// true, solange das Backlight unter 100% ist (gedimmt/abgedunkelt); wird von update_backlight_dimming() gepflegt.
static bool g_display_is_dimmed = false;
// true, waehrend ein Weck-Touch geschluckt wird, bis der Finger wieder losgelassen wird.
static bool g_wake_touch_swallow = false;

void my_touchpad_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data) {
    int16_t touchX[1], touchY[1];
    uint8_t touched = touch.getPoint(touchX, touchY, 1);
    
    if (touched > 0) {
        // Erster Touch aus dem gedimmten/abgedunkelten Zustand weckt nur das Display und wird
        // NICHT an die GUI weitergereicht - bis der Finger wieder losgelassen wird.
        if (g_wake_touch_swallow || g_display_is_dimmed) {
            g_wake_touch_swallow = true;
            lv_disp_trig_activity(nullptr); // Inaktivitaetszeit zuruecksetzen -> Display faehrt hoch
            data->state = LV_INDEV_STATE_REL;
            return;
        }
        data->state = LV_INDEV_STATE_PR;
        data->point.x = touchX[0];
        data->point.y = touchY[0];
    } else {
        g_wake_touch_swallow = false;
        data->state = LV_INDEV_STATE_REL;
    }
}


void setup_display()
{

// 1. I2C-Bus initialisieren (SDA=47, SCL=48)
    Wire.begin(IIC_SDA, IIC_SCL);
    Wire.setClock(400000); // 400kHz Fast I2C Mode

    // 2. PMU (AXP2101) initialisieren
    if (!pmu.begin(Wire, AXP2101_SLAVE_ADDRESS, IIC_SDA, IIC_SCL)) {
        Serial.println("ERROR: AXP2101 PMU nicht gefunden!");
    } else {
        // Spannungen für LCD & Peripherie einschalten
        pmu.setDC1Voltage(3300); pmu.enableDC1();
        pmu.setALDO1Voltage(3300); pmu.enableALDO1(); // VDD_LCD
        pmu.setALDO2Voltage(1800); pmu.enableALDO2(); // VDD_IO
        pmu.setALDO3Voltage(3300); pmu.enableALDO3();
        pmu.setALDO4Voltage(3300); pmu.enableALDO4();
        
        pmu.setBLDO1Voltage(3300); pmu.enableBLDO1(); // Backlight Boost Power
        pmu.setBLDO2Voltage(1100); pmu.enableBLDO2();
        
        pmu.setDLDO1Voltage(3300); pmu.enableDLDO1();
        pmu.setDLDO2Voltage(3300); pmu.enableDLDO2();

        // --- Power-Hold: Versorgung fest ueber VBUS-Pin (5V), kein Akku ---
        // disableTSPinMeasure() ruft XPowersLib bereits in begin() auf -> keine Fehlabschaltung durch fehlenden NTC.
        pmu.setSysPowerDownVoltage(2600);                             // Vsys-Abschaltschwelle auf Minimum
        pmu.setVbusCurrentLimit(XPOWERS_AXP2101_VBUS_CUR_LIM_2000MA); // maximaler Eingangsstrom vom VBUS-Pin -> kein Brownout unter Last
        // Kein versehentliches Abschalten im Betrieb: PWRKEY muss 10 s gehalten werden
        pmu.setPowerKeyPressOnTime(XPOWERS_POWERON_128MS);
        pmu.setPowerKeyPressOffTime(XPOWERS_POWEROFF_10S);

        Serial.println("AXP2101 PMU konfiguriert.");
    }

    delay(50); // Kurz warten, bis PMU-Spannungen stabil anliegen

    // 3. KRITISCHER STEP: TCA9554 IO-Expander zwingend initialisieren!
    if (!expander->begin()) {
        Serial.println("ERROR: TCA9554 IO Expander init fehlgeschlagen!");
    } else {
        Serial.println("TCA9554 IO Expander erfolgreich gestartet.");
    }

    // 4. GT911 Touch-Reset Impuls über TCA9554
    expander->pinMode(EXP_TOUCH_RST, OUTPUT);
    expander->pinMode(EXP_TOUCH_INT, OUTPUT);
    expander->digitalWrite(EXP_TOUCH_INT, LOW);
    expander->digitalWrite(EXP_TOUCH_RST, LOW);
    delay(20);
    expander->digitalWrite(EXP_TOUCH_RST, HIGH);
    delay(50);
    expander->pinMode(EXP_TOUCH_INT, INPUT); // Freigabe für I2C Interrupt

    // 5. ST7701 Hardware-Reset Impuls über TCA9554 durchführen
    expander->pinMode(EXP_LCD_RST, OUTPUT);
    expander->digitalWrite(EXP_LCD_RST, HIGH);
    delay(10);
    expander->digitalWrite(EXP_LCD_RST, LOW);
    delay(100);
    expander->digitalWrite(EXP_LCD_RST, HIGH);
    delay(120);

    // 6. Arduino_GFX Display initialisieren
    if (!gfx->begin()) {
        Serial.println("ERROR: GFX init fehlgeschlagen!");
        while (1);
    }
    Serial.println("Arduino_GFX Display initialisiert.");

    // 7. Backlight-Fallback: statisch einschalten (robuster als PWM)
#if LCD_BL_USE_PWM
    ledcSetup(LCD_BL_PWM_CHANNEL, LCD_BL_FREQ, LCD_BL_RESOLUTION);
    ledcAttachPin(LCD_BL, LCD_BL_PWM_CHANNEL);
#if LCD_BL_ACTIVE_LOW
    ledcWrite(LCD_BL_PWM_CHANNEL, LCD_BL_MAX_DUTY - (uint32_t)LCD_BL_MAX_DUTY * LCD_BL_BRIGHTNESS_PERCENT / 100);
#else
    ledcWrite(LCD_BL_PWM_CHANNEL, (uint32_t)LCD_BL_MAX_DUTY * LCD_BL_BRIGHTNESS_PERCENT / 100);
#endif
    Serial.println("Hintergrundbeleuchtung via PWM aktiv.");
#else
    pinMode(LCD_BL, OUTPUT);
    digitalWrite(LCD_BL, LCD_BL_ACTIVE_LOW ? LOW : HIGH);
    Serial.println("Hintergrundbeleuchtung statisch aktiv.");
#endif

    // 8. GT911 Touch-Controller starten (0x5D oder 0x14)
    bool touch_ok = false;
    if (touch.begin(Wire, 0x5D, IIC_SDA, IIC_SCL)) {
        Serial.println("Touch GT911 auf Adresse 0x5D gefunden.");
        touch_ok = true;
    } else if (touch.begin(Wire, 0x14, IIC_SDA, IIC_SCL)) {
        Serial.println("Touch GT911 auf Adresse 0x14 gefunden.");
        touch_ok = true;
    } else {
        Serial.println("WARNUNG: Touch GT911 nicht geantwortet!");
    }

    // 9. LVGL Grafikbibliothek initialisieren
    lv_init();
    
    // Draw-Buffer im PSRAM anlegen
    buf1 = (lv_color_t *)heap_caps_malloc(DRAW_BUF_SIZE * sizeof(lv_color_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!buf1) {
        Serial.println("PSRAM Malloc fehlgeschlagen, benutze SRAM!");
        buf1 = (lv_color_t *)malloc(DRAW_BUF_SIZE * sizeof(lv_color_t));
    }
    if (!buf1) {
        Serial.println("ERROR: Draw-Buffer Malloc fehlgeschlagen!");
        while (1);
    }

    lv_disp_draw_buf_init(&draw_buf, buf1, NULL, DRAW_BUF_SIZE);
    
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = LCD_WIDTH;
    disp_drv.ver_res = LCD_HEIGHT;
    disp_drv.flush_cb = my_disp_flush_cb;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);
    
    if (touch_ok) {
        static lv_indev_drv_t indev_drv;
        lv_indev_drv_init(&indev_drv);
        indev_drv.type = LV_INDEV_TYPE_POINTER;
        indev_drv.read_cb = my_touchpad_read;
        lv_indev_drv_register(&indev_drv);
    }

    ui_init(); // GUI Initialisieren (wie im stabilen Referenzprojekt)
    
}

// ---------------------------------------------------------------------------
// Automatisches Backlight-Dimming bei Touch-Inaktivität
// ---------------------------------------------------------------------------
#define LCD_BL_DIM_FADE_MS     6000   // Dauer des sanften Abdimmens auf die Minimalhelligkeit
#define LCD_BL_LOW_FREQ_THRESHOLD 2   // erst unterhalb dieser Helligkeit auf die (flimmeranfaellige) niedrige PWM-Frequenz umschalten

// Laufzeit-Konfiguration aus dem "Display"-Tab (definiert in src/display_settings_page.cpp).
uint8_t display_settings_get_dim_min_percent();
uint32_t display_settings_get_dim_delay_ms();
bool display_settings_is_blackout_active_now();

static uint8_t g_backlight_current_percent = 100;
static bool g_backlight_low_freq_active = false; // true = LEDC-Timer laeuft aktuell auf LCD_BL_DIM_MIN_FREQ

void apply_backlight_brightness_percent(uint8_t percent)
{
    if (percent > 100) percent = 100;
    uint32_t max_duty = (uint32_t)LCD_BL_MAX_DUTY * LCD_BL_BRIGHTNESS_PERCENT / 100; // Duty bei "100%" Helligkeit
    uint32_t duty = max_duty * percent / 100;
#if LCD_BL_USE_PWM
#if LCD_BL_ACTIVE_LOW
    ledcWrite(LCD_BL_PWM_CHANNEL, LCD_BL_MAX_DUTY - duty);
#else
    ledcWrite(LCD_BL_PWM_CHANNEL, duty);
#endif
#endif
}

// Berechnet die Ziel-Helligkeit rein aus der LVGL-Inaktivitätszeit (Touch), daher
// automatisch reversibel: sobald wieder eine Touch-Aktion erfolgt, springt die
// Helligkeit sofort zurück auf 100%.
void update_backlight_dimming()
{
    uint8_t dim_min_percent = display_settings_get_dim_min_percent();
    uint32_t dim_delay_ms = display_settings_get_dim_delay_ms();
    uint32_t inactive_ms = lv_disp_get_inactive_time(nullptr);
    uint8_t target_percent;

    if (display_settings_is_blackout_active_now()) {
        // Komplette Abdunkelung im Zeitfenster; eine Touch-Aktion weckt das Display kurzzeitig.
        target_percent = (inactive_ms <= dim_delay_ms) ? 100 : 0;
    } else if (inactive_ms <= dim_delay_ms) {
        target_percent = 100;
    } else {
        uint32_t fade_elapsed = inactive_ms - dim_delay_ms;
        if (fade_elapsed >= LCD_BL_DIM_FADE_MS) {
            target_percent = dim_min_percent;
        } else {
            uint32_t range = 100 - dim_min_percent;
            target_percent = 100 - (uint8_t)(range * fade_elapsed / LCD_BL_DIM_FADE_MS);
        }
    }

    // Die niedrige PWM-Frequenz ist selbst im mittleren Helligkeitsbereich als Flimmern sichtbar,
    // daher erst umschalten, wenn die Helligkeit sehr niedrig ist (nicht waehrend des Fades).
    bool should_use_low_freq = (target_percent <= LCD_BL_LOW_FREQ_THRESHOLD);
    bool freq_changed = false;
#if LCD_BL_USE_PWM
    if (should_use_low_freq != g_backlight_low_freq_active) {
        g_backlight_low_freq_active = should_use_low_freq;
        ledcSetup(LCD_BL_PWM_CHANNEL, should_use_low_freq ? LCD_BL_DIM_MIN_FREQ : LCD_BL_FREQ, LCD_BL_RESOLUTION);
        freq_changed = true;
    }
#endif

    if (target_percent != g_backlight_current_percent || freq_changed) {
        g_backlight_current_percent = target_percent;
        apply_backlight_brightness_percent(target_percent);
    }

    g_display_is_dimmed = (target_percent < 100); // steuert das Schlucken des Weck-Touch
}

