#include <Arduino.h>
#include <Arduino_GFX.h>

Arduino_DataBus *bus = new Arduino_SWSPI(
    41 /* DC */, 42 /* CS */, 45 /* SCK */, 46 /* SDA/MOSI */, 47 /* SCL/MISO */
);

Arduino_ESP32RGBPanel *rgbpanel = new Arduino_ESP32RGBPanel(
    ... /* DE Pin */, ... /* VSYNC Pin */, ... /* HSYNC Pin */, ... /* PCLK Pin */,
    ... /* R0-R4 Pins (5 pins) */,
    ... /* G0-G5 Pins (6 pins) */,
    ... /* B0-B4 Pins (5 pins) */,
    // After the pins, you provide the timing parameters:
    0 /* hsync_polarity */, 10 /* hsync_front_porch */, 8 /* hsync_pulse_width */, 50 /* hsync_back_porch */,
    0 /* vsync_polarity */, 10 /* vsync_front_porch */, 8 /* vsync_pulse_width */, 20 /* vsync_back_porch */
);

Arduino_GFX *gfx = new Arduino_RGB_Display(
    800 /* Width */, 
    480 /* Height */,
    rgbpanel, /* The RGB panel object we created above */
    0,        /* rotation */
    true,     /* auto_flush */
    bus       /* The SPI initialization bus we created in step 1 */
    // Note: If your display needs specific init commands (like an ST7701s), 
    // you also pass the initialization array and its length here.
);

void setup() {
  Serial1.begin(115200, SERIAL_8N1, 20, 19);

  pinMode(48, OUTPUT);
  digitalWrite(48, HIGH);

  gfx->fillScreen(RGB565_BLACK);
  gfx->setTextColor(RGB565_WHITE);
  gfx->setTextSize(4);
  gfx->println("Hello");
}

void loop() {
  // put your main code here, to run repeatedly:
}
