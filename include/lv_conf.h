/**
 * @file lv_conf.h
 * Configuration file for LVGL - Optimized for ESP32-S3 with Waveshare 4.3"
 */

#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

/* Color depth of the library - can be 1, 8, 16 or 32 bits */
#define LV_COLOR_DEPTH 16

/* Allocation methods. Can be 'LV_MEM_ALLOC_DYNAMIC' or 'LV_MEM_ALLOC_STATIC'
 * Recommended for embedded systems with PSRAM: DYNAMIC with PSRAM */
#define LV_MEM_CUSTOM 1
#define LV_MEM_CUSTOM_INCLUDE <stdlib.h>
#define LV_MEM_CUSTOM_ALLOC malloc
#define LV_MEM_CUSTOM_FREE free

/* Size of the memory used by `lv_mem_alloc` in bytes (>= 2048)
 * Use larger value for complex GUIs */
#define LV_MEM_SIZE (256U * 1024U)  /* 256 KB */

/* Size of the screen in pixels. */
#define LV_HOR_RES_MAX 800
#define LV_VER_RES_MAX 480

/* Scales the object sizes to be larger on high DPI screens.
 * For example `lv_dpx(10)` will be 20 on a 200 dpi screen */
#define LV_DPI_DEF 130

/* Place the default theme data as rle compressed data into the code */
#define LV_THEME_DEFAULT_DARK 0
#define LV_THEME_DEFAULT_LIGHT 1
#define LV_THEME_DEFAULT_INIT lv_theme_default_init
#define LV_THEME_DEFAULT_COLOR_PRIMARY lv_color_hex(0x3498db)
#define LV_THEME_DEFAULT_COLOR_SECONDARY lv_color_hex(0x2ecc71)

/* Enable anti-aliasing (smooth edges) */
#define LV_ANTIALIAS 1

/* Features */
#define LV_USE_PERF_MONITOR 1
#define LV_USE_MEM_MONITOR 0

/* Drawing related settings */
#define LV_DRAW_COMPLEX 1
#define LV_SHADOW_CACHE_SIZE 0

/* Use GPU acceleration if available */
#define LV_USE_GPU 0

/* Include the built-in fonts */
#define LV_FONT_ROBOTO_12 1
#define LV_FONT_ROBOTO_16 1
#define LV_FONT_ROBOTO_22 1
#define LV_FONT_ROBOTO_28 1

/* Logging */
#define LV_USE_LOG 1
#define LV_LOG_LEVEL LV_LOG_LEVEL_WARN
#define LV_LOG_PRINTF 0

/* New input device settings */
#define LV_INPUT_POINTER_FLEXIPROP 0

/* Touch input */
#define LV_USE_INDEV_DRV 1

/* Animations */
#define LV_USE_ANIMATION 1
#define LV_ANIMATION_RES 60

/* Ext. draw in 32 bit some time issue arise. Needs to be checked.*/
#define LV_USE_EXT_DRAW_SIZE_API 1

#endif /* LV_CONF_H */
