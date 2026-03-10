/**
 * @file tft_config.h
 * Display configuration for Waveshare ESP32-S3 4.3" Capacitive Touch Display
 */

#ifndef TFT_CONFIG_H
#define TFT_CONFIG_H

/* Display driver - ILI9342C */
#define ILI9342C_DRIVER

/* Display dimensions */
#define TFT_WIDTH  800
#define TFT_HEIGHT 480

/* SPI Pins - Waveshare configuration */
#define TFT_MISO   -1    /* Not used */
#define TFT_MOSI   11    /* GPIO 11 */
#define TFT_SCLK   12    /* GPIO 12 */
#define TFT_CS     10    /* GPIO 10 (CS) */
#define TFT_DC     13    /* GPIO 13 (Data/Command) */
#define TFT_RST    14    /* GPIO 14 (Reset) */
#define TFT_BL     16    /* GPIO 16 (Backlight) */

/* SPI speed (Hz) */
#define SPI_FREQUENCY 80000000

/* Rotation (0-3) */
#define TFT_ROTATION 0

/* Color order */
#define TFT_RGB_BGR_ORDER 0  /* RGB order */

/* Touch controller - CST816S */
#define TOUCH_SDA 6   /* GPIO 6 */
#define TOUCH_SCL 5   /* GPIO 5 */
#define TOUCH_INT 4   /* GPIO 4 (Interrupt) */
#define TOUCH_RST 1   /* GPIO 1 (Reset) */

#define TOUCH_I2C_ADDRESS 0x15

#endif /* TFT_CONFIG_H */
