# LVGL ESP32-S3 UI Project

This project builds a graphical user interface using LVGL for the Waveshare ESP32-S3 4.3" Capacitive Touch Display.

## Hardware

- **Board**: Waveshare ESP32-S3 (with integrated 4.3" display)
- **Display**: ILI9342C driver, 800×480 pixels
- **Touch**: CST816S capacitive touch controller
- **Resolution**: 800×480

## Requirements

- **PlatformIO Core** (CLI or VS Code extension)
- **VS Code** (recommended, with PlatformIO extension)
- **ESP32-S3 USB cable** for programming

## Installation

### 1. Install PlatformIO

```bash
pip install platformio
```

Or install the [PlatformIO extension for VS Code](https://marketplace.visualstudio.com/items?itemName=platformio.platformio-ide).

### 2. Build the Project

```bash
pio run -e waveshare-esp32-s3
```

### 3. Upload to Device

```bash
pio run -e waveshare-esp32-s3 -t upload
```

### 4. Monitor Serial Output

```bash
pio device monitor -e waveshare-esp32-s3
```

## Project Structure

```
├── src/
│   ├── main.cpp           # Main application
│   └── display.cpp        # Display and touch drivers
├── include/
│   ├── display.h          # Display interface
│   ├── lv_conf.h          # LVGL configuration
│   └── tft_config.h       # Display/touch pin configuration
├── platformio.ini         # PlatformIO configuration
└── README.md
```

## Configuration

- **LVGL config**: Edit `include/lv_conf.h` for LVGL settings
- **Pin config**: Edit `include/tft_config.h` for GPIO pin assignments
- **Display driver**: Currently using TFT_eSPI with ILI9342C

## Key Features

- ✅ LVGL graphics library (v8.3.11+)
- ✅ Touch input support (CST816S)
- ✅ TFT_eSPI display driver
- ✅ PSRAM support enabled
- ✅ Serial debugging

## Building Your Own UI

Edit the `ui_init()` function in `src/main.cpp` to create your custom interface. Example elements:

```cpp
// Create a label
lv_obj_t* label = lv_label_create(lv_scr_act());
lv_label_set_text(label, "Hello World");

// Create a button
lv_obj_t* btn = lv_btn_create(lv_scr_act());
lv_obj_set_size(btn, 100, 50);

// Create a slider
lv_obj_t* slider = lv_slider_create(lv_scr_act());
```

For more LVGL examples, visit: https://docs.lvgl.io/

## Troubleshooting

### Display not showing anything
- Check USB connection and correct COM port in monitor
- Verify GPIO pin assignments match your board
- Check backlight pin (TFT_BL) is HIGH

### Touch not responding
- Verify I2C pins (TOUCH_SDA, TOUCH_SCL)
- Check interrupt pin (TOUCH_INT) is LOW when touched
- Ensure touch controller address (0x15) is correct

### Memory issues
- Increase LV_MEM_SIZE in `lv_conf.h`
- Reduce buffer size in `display.cpp` if needed
- Monitor free heap via serial output

## Resources

- [LVGL Documentation](https://docs.lvgl.io/)
- [TFT_eSPI Library](https://github.com/Bodmer/TFT_eSPI)
- [ESP32-S3 Datasheet](https://www.espressif.com/products/socs/esp32-s3/)
- [Waveshare Board Documentation](https://www.waveshare.com/)

## License

MIT License
