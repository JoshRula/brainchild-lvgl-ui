/**
 * @file display.h
 * Display and touch initialization for LVGL
 */

#ifndef DISPLAY_H
#define DISPLAY_H

#include <lvgl.h>

/**
 * Initialize the TFT display
 */
void display_init(void);

/**
 * Initialize touch input device
 */
void touch_init(void);

/**
 * Get display buffer for LVGL
 */
lv_disp_t* get_display(void);

/**
 * Get input device for LVGL
 */
lv_indev_t* get_indev(void);

/**
 * Task to be called periodically - handles display updates
 */
void display_task(void);

#endif /* DISPLAY_H */
