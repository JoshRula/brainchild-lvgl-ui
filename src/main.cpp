/**
 * @file main.cpp
 * ESP32-S3 LVGL UI Application
 * Waveshare 4.3" Capacitive Touch Display
 */

#include <Arduino.h>
#include <lvgl.h>
#include "display.h"

/* Forward declarations */
void ui_init(void);

/**
 * Setup - runs once at startup
 */
void setup() {
    Serial.begin(115200);
    delay(500);
    
    Serial.println("\n\n=== ESP32-S3 LVGL UI ===");
    Serial.printf("ESP32 Chip ID: 0x%06x\n", (uint32_t)(ESP.getEfuseMac() >> 24));
    Serial.printf("Free heap: %u bytes\n", ESP.getFreeHeap());
    
    /* Initialize display hardware */
    display_init();
    
    /* Initialize LVGL */
    lvgl_display_init();
    
    /* Initialize touch input */
    touch_init();
    
    /* Create UI elements */
    ui_init();
    
    Serial.println("Setup complete!");
}

/**
 * Main loop
 */
void loop() {
    /* Update LVGL - call lv_timer_handler() regularly */
    display_task();
    
    /* Add a small delay to prevent watchdog issues */
    delay(5);
}

/**
 * Create simple UI example
 */
void ui_init(void) {
    /* Get the active screen */
    lv_obj_t* scr = lv_scr_act();
    
    /* Set background color */
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x1a1a1a), LV_PART_MAIN);
    
    /* Create a label with the title */
    lv_obj_t* label = lv_label_create(scr);
    lv_label_set_text(label, "LVGL ESP32-S3 UI");
    lv_obj_set_style_text_color(label, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_style_text_font(label, &lv_font_roboto_28, LV_PART_MAIN);
    lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 20);
    
    /* Create a button */
    lv_obj_t* btn = lv_btn_create(scr);
    lv_obj_set_size(btn, 200, 60);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, -50);
    lv_obj_set_style_bg_color(btn, lv_color_hex(0x3498db), LV_PART_MAIN);
    lv_obj_set_style_radius(btn, 8, LV_PART_MAIN);
    
    lv_obj_t* btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "Press me");
    lv_obj_set_style_text_color(btn_label, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_center(btn_label);
    
    /* Create a slider */
    lv_obj_t* slider = lv_slider_create(scr);
    lv_obj_set_width(slider, 200);
    lv_obj_align(slider, LV_ALIGN_CENTER, 0, 50);
    lv_slider_set_range(slider, 0, 100);
    
    /* Create a label to display slider value */
    lv_obj_t* slider_label = lv_label_create(scr);
    lv_label_set_text(slider_label, "Slider: 0%");
    lv_obj_align(slider_label, LV_ALIGN_CENTER, 0, 100);
    lv_obj_set_style_text_color(slider_label, lv_color_hex(0xffffff), LV_PART_MAIN);
    
    Serial.println("UI initialized");
}
