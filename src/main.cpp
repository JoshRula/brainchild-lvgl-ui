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
 * Create main UI screen
 */
void ui_init(void) {
    /* Get the active screen */
    lv_obj_t* scr = lv_scr_act();
    
    /* Set background to black */
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(scr, LV_SCROLLBAR_MODE_OFF);
    
    /* ===== LEFT PANEL (Primary controls) ===== */
    lv_obj_t* left_panel = lv_obj_create(scr);
    lv_obj_set_size(left_panel, 450, 480);
    lv_obj_set_pos(left_panel, 0, 0);
    lv_obj_set_style_bg_color(left_panel, lv_color_hex(0xb0b0b0), LV_PART_MAIN);
    lv_obj_set_style_radius(left_panel, 20, LV_PART_MAIN);
    lv_obj_set_style_border_width(left_panel, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(left_panel, 20, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(left_panel, LV_SCROLLBAR_MODE_OFF);
    
    /* Top section: Power icon and "ABOUT" label */
    lv_obj_t* top_row = lv_obj_create(left_panel);
    lv_obj_set_size(top_row, 410, 80);
    lv_obj_set_pos(top_row, 0, 0);
    lv_obj_set_style_bg_color(top_row, lv_color_hex(0xb0b0b0), LV_PART_MAIN);
    lv_obj_set_style_border_width(top_row, 0, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(top_row, LV_SCROLLBAR_MODE_OFF);
    
    /* Power icon circle */
    lv_obj_t* power_circle = lv_obj_create(top_row);
    lv_obj_set_size(power_circle, 60, 60);
    lv_obj_set_pos(power_circle, 10, 0);
    lv_obj_set_style_bg_color(power_circle, lv_color_hex(0xb0b0b0), LV_PART_MAIN);
    lv_obj_set_style_border_color(power_circle, lv_color_hex(0xff0000), LV_PART_MAIN);
    lv_obj_set_style_border_width(power_circle, 3, LV_PART_MAIN);
    lv_obj_set_style_radius(power_circle, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    
    /* Power icon text */
    lv_obj_t* power_label = lv_label_create(power_circle);
    lv_label_set_text(power_label, "I");
    lv_obj_set_style_text_color(power_label, lv_color_hex(0xff0000), LV_PART_MAIN);
    lv_obj_set_style_text_font(power_label, &lv_font_roboto_28, LV_PART_MAIN);
    lv_obj_center(power_label);
    
    /* "POWER SET BY PRIME" label */
    lv_obj_t* power_text = lv_label_create(top_row);
    lv_label_set_text(power_text, "POWER\nSET BY PRIME");
    lv_obj_set_pos(power_text, 10, 62);
    lv_obj_set_style_text_color(power_text, lv_color_hex(0xff0000), LV_PART_MAIN);
    lv_obj_set_style_text_font(power_text, &lv_font_roboto_12, LV_PART_MAIN);
    
    /* "ABOUT" label (blue, top right) */
    lv_obj_t* about_label = lv_label_create(top_row);
    lv_label_set_text(about_label, "ABOUT");
    lv_obj_set_pos(about_label, 280, 10);
    lv_obj_set_style_text_color(about_label, lv_color_hex(0x0000ff), LV_PART_MAIN);
    lv_obj_set_style_text_font(about_label, &lv_font_roboto_22, LV_PART_MAIN);
    
    /* "PRIME" label (large gray) */
    lv_obj_t* prime_label = lv_label_create(left_panel);
    lv_label_set_text(prime_label, "PRIME");
    lv_obj_set_pos(prime_label, 0, 85);
    lv_obj_set_style_text_color(prime_label, lv_color_hex(0x808080), LV_PART_MAIN);
    lv_obj_set_style_text_font(prime_label, &lv_font_roboto_28, LV_PART_MAIN);
    
    /* "AUX" label (large bright green) */
    lv_obj_t* aux_label = lv_label_create(left_panel);
    lv_label_set_text(aux_label, "AUX");
    lv_obj_set_pos(aux_label, 220, 85);
    lv_obj_set_style_text_color(aux_label, lv_color_hex(0x00ff00), LV_PART_MAIN);
    lv_obj_set_style_text_font(aux_label, &lv_font_roboto_28, LV_PART_MAIN);
    
    /* Horizontal slider */
    lv_obj_t* slider = lv_slider_create(left_panel);
    lv_obj_set_size(slider, 280, 40);
    lv_obj_set_pos(slider, 50, 155);
    lv_slider_set_range(slider, 0, 100);
    lv_slider_set_value(slider, 50, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(slider, lv_color_hex(0x808080), LV_PART_MAIN);
    lv_obj_set_style_radius(slider, 20, LV_PART_MAIN);
    lv_obj_set_style_bg_color(slider, lv_color_hex(0xcc4444), LV_PART_INDICATOR);
    
    /* Color values row: R 255 G 255 B 255 W 255 */
    lv_obj_t* color_vals = lv_label_create(left_panel);
    lv_label_set_text(color_vals, "#ff0000 R 255  #00ff00 G 255  #0000ff B 255  W 255");
    lv_obj_set_pos(color_vals, 10, 215);
    lv_obj_set_style_text_font(color_vals, &lv_font_roboto_16, LV_PART_MAIN);
    lv_obj_set_width(color_vals, 430);
    
    /* White box with "COLOR SET BY PRIME" text */
    lv_obj_t* color_box = lv_obj_create(left_panel);
    lv_obj_set_size(color_box, 410, 160);
    lv_obj_set_pos(color_box, 0, 260);
    lv_obj_set_style_bg_color(color_box, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_style_border_color(color_box, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_border_width(color_box, 2, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(color_box, LV_SCROLLBAR_MODE_OFF);
    
    lv_obj_t* color_text = lv_label_create(color_box);
    lv_label_set_text(color_text, "COLOR SET BY PRIME");
    lv_obj_set_style_text_color(color_text, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_text_font(color_text, &lv_font_roboto_16, LV_PART_MAIN);
    lv_obj_center(color_text);
    
    /* ===== RIGHT PANEL TOP (Group ID) ===== */
    lv_obj_t* right_top = lv_obj_create(scr);
    lv_obj_set_size(right_top, 330, 220);
    lv_obj_set_pos(right_top, 470, 10);
    lv_obj_set_style_bg_color(right_top, lv_color_hex(0xb0b0b0), LV_PART_MAIN);
    lv_obj_set_style_radius(right_top, 20, LV_PART_MAIN);
    lv_obj_set_style_border_width(right_top, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(right_top, 15, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(right_top, LV_SCROLLBAR_MODE_OFF);
    
    /* "GROUP ID" header */
    lv_obj_t* group_id_header = lv_label_create(right_top);
    lv_label_set_text(group_id_header, "GROUP ID");
    lv_obj_set_pos(group_id_header, 0, 0);
    lv_obj_set_style_text_color(group_id_header, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_text_font(group_id_header, &lv_font_roboto_16, LV_PART_MAIN);
    
    /* Group ID values */
    lv_obj_t* group_id_1 = lv_label_create(right_top);
    lv_label_set_text(group_id_1, "📶 76231");
    lv_obj_set_pos(group_id_1, 20, 40);
    lv_obj_set_style_text_color(group_id_1, lv_color_hex(0x00ff00), LV_PART_MAIN);
    lv_obj_set_style_text_font(group_id_1, &lv_font_roboto_28, LV_PART_MAIN);
    
    lv_obj_t* group_id_2 = lv_label_create(right_top);
    lv_label_set_text(group_id_2, "📶 76231A");
    lv_obj_set_pos(group_id_2, 20, 110);
    lv_obj_set_style_text_color(group_id_2, lv_color_hex(0x00ff00), LV_PART_MAIN);
    lv_obj_set_style_text_font(group_id_2, &lv_font_roboto_28, LV_PART_MAIN);
    
    /* ===== RIGHT PANEL BOTTOM (Group Size) ===== */
    lv_obj_t* right_bottom = lv_obj_create(scr);
    lv_obj_set_size(right_bottom, 330, 220);
    lv_obj_set_pos(right_bottom, 470, 250);
    lv_obj_set_style_bg_color(right_bottom, lv_color_hex(0xb0b0b0), LV_PART_MAIN);
    lv_obj_set_style_radius(right_bottom, 20, LV_PART_MAIN);
    lv_obj_set_style_border_width(right_bottom, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(right_bottom, 15, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(right_bottom, LV_SCROLLBAR_MODE_OFF);
    
    /* "GROUP SIZE" header */
    lv_obj_t* group_size_header = lv_label_create(right_bottom);
    lv_label_set_text(group_size_header, "GROUP SIZE");
    lv_obj_set_pos(group_size_header, 0, 0);
    lv_obj_set_style_text_color(group_size_header, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_text_font(group_size_header, &lv_font_roboto_16, LV_PART_MAIN);
    
    /* Column headers */
    lv_obj_t* primes_header = lv_label_create(right_bottom);
    lv_label_set_text(primes_header, "PRIMES");
    lv_obj_set_pos(primes_header, 20, 40);
    lv_obj_set_style_text_color(primes_header, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_text_font(primes_header, &lv_font_roboto_14, LV_PART_MAIN);
    
    lv_obj_t* aux_header = lv_label_create(right_bottom);
    lv_label_set_text(aux_header, "AUX");
    lv_obj_set_pos(aux_header, 200, 40);
    lv_obj_set_style_text_color(aux_header, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_text_font(aux_header, &lv_font_roboto_14, LV_PART_MAIN);
    
    /* Size values */
    lv_obj_t* prime_count = lv_label_create(right_bottom);
    lv_label_set_text(prime_count, "01");
    lv_obj_set_pos(prime_count, 30, 80);
    lv_obj_set_style_text_color(prime_count, lv_color_hex(0x00ff00), LV_PART_MAIN);
    lv_obj_set_style_text_font(prime_count, &lv_font_roboto_28, LV_PART_MAIN);
    
    lv_obj_t* aux_count = lv_label_create(right_bottom);
    lv_label_set_text(aux_count, "04");
    lv_obj_set_pos(aux_count, 210, 80);
    lv_obj_set_style_text_color(aux_count, lv_color_hex(0x00ff00), LV_PART_MAIN);
    lv_obj_set_style_text_font(aux_count, &lv_font_roboto_28, LV_PART_MAIN);
    
    Serial.println("Color management UI initialized");
}
