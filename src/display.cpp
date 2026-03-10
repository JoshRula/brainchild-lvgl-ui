/**
 * @file display.cpp
 * Display and touch driver implementation for Waveshare ESP32-S3
 */

#include "display.h"
#include "tft_config.h"
#include <TFT_eSPI.h>
#include <SPI.h>
#include <Wire.h>

/* Create TFT display object */
static TFT_eSPI tft = TFT_eSPI();
static lv_disp_t* display = NULL;
static lv_indev_t* indev = NULL;

/* LVGL display buffer */
static lv_color_t buf1[TFT_WIDTH * 50];
static lv_color_t buf2[TFT_WIDTH * 50];

/* Touch data */
static uint8_t touch_data[7];
static bool touch_pressed = false;
static int16_t touch_x = 0;
static int16_t touch_y = 0;

/**
 * Flush display callback for LVGL
 */
static void display_flush(lv_disp_drv_t* disp_drv, const lv_area_t* area, lv_color_t* color_p)
{
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    
    /* Write color data */
    for (uint32_t i = 0; i < w * h; i++) {
        tft.pushColor(color_p[i].full);
    }
    
    tft.endWrite();

    lv_disp_flush_ready(disp_drv);
}

/**
 * Read touch input callback for LVGL
 */
static void touch_read(lv_indev_drv_t* indev_drv, lv_indev_data_t* data)
{
    /* Query touch controller (CST816S via I2C) */
    if (Wire.available() || (digitalRead(TOUCH_INT) == LOW)) {
        Wire.beginTransmission(TOUCH_I2C_ADDRESS);
        Wire.write(0x00);  /* Status register */
        Wire.endTransmission();
        
        Wire.requestFrom(TOUCH_I2C_ADDRESS, 7);
        if (Wire.available()) {
            for (int i = 0; i < 7; i++) {
                touch_data[i] = Wire.read();
            }
            
            uint8_t num_touches = touch_data[2] & 0x0F;
            if (num_touches > 0) {
                /* Extract X and Y from touch data */
                touch_x = ((touch_data[3] & 0x0F) << 8) | touch_data[4];
                touch_y = ((touch_data[5] & 0x0F) << 8) | touch_data[6];
                touch_pressed = true;
            } else {
                touch_pressed = false;
            }
        }
    }

    data->point.x = touch_x;
    data->point.y = touch_y;
    data->state = touch_pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

/**
 * Initialize TFT display
 */
void display_init(void)
{
    /* Initialize SPI for display */
    SPI.begin(TFT_SCLK, TFT_MISO, TFT_MOSI, TFT_CS);
    
    /* Set pin modes */
    pinMode(TFT_DC, OUTPUT);
    pinMode(TFT_RST, OUTPUT);
    pinMode(TFT_CS, OUTPUT);
    pinMode(TFT_BL, OUTPUT);
    
    /* Initialize TFT */
    tft.init();
    
    /* Set rotation and fill screen */
    tft.setRotation(TFT_ROTATION);
    tft.fillScreen(TFT_BLACK);
    
    /* Enable backlight */
    digitalWrite(TFT_BL, HIGH);
    
    Serial.println("Display initialized");
}

/**
 * Initialize LVGL display driver
 */
void lvgl_display_init(void)
{
    /* Initialize LVGL */
    lv_init();
    
    /* Create display buffer descriptor */
    static lv_disp_draw_buf_t draw_buf;
    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, TFT_WIDTH * 50);
    
    /* Create display driver */
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    
    disp_drv.draw_buf = &draw_buf;
    disp_drv.flush_cb = display_flush;
    disp_drv.hor_res = TFT_WIDTH;
    disp_drv.ver_res = TFT_HEIGHT;
    
    display = lv_disp_drv_register(&disp_drv);
    
    Serial.println("LVGL display driver registered");
}

/**
 * Initialize touch input
 */
void touch_init(void)
{
    /* Initialize I2C for touch controller */
    Wire.begin(TOUCH_SDA, TOUCH_SCL, 400000);
    
    /* Set touch interrupt pin */
    pinMode(TOUCH_INT, INPUT_PULLUP);
    
    /* Register touch input device with LVGL */
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = touch_read;
    
    indev = lv_indev_drv_register(&indev_drv);
    
    Serial.println("Touch input initialized");
}

/**
 * Get display object
 */
lv_disp_t* get_display(void)
{
    return display;
}

/**
 * Get input device object
 */
lv_indev_t* get_indev(void)
{
    return indev;
}

/**
 * Display update task
 */
void display_task(void)
{
    lv_timer_handler();
}
