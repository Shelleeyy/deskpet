#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include <PCA95x5.h>

#define GFX_BL 45
#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 480

// Display setup
Arduino_DataBus *bus = new Arduino_SWSPI(
    GFX_NOT_DEFINED /* DC */, PCA95x5::Port::P04 /* CS */,
    41 /* SCK */, 48 /* MOSI */, GFX_NOT_DEFINED /* MISO */);

Arduino_ESP32RGBPanel *rgbpanel = new Arduino_ESP32RGBPanel(
    18 /* DE */, 17 /* VSYNC */, 16 /* HSYNC */, 21 /* PCLK */,
    4 /* R0 */, 3 /* R1 */, 2 /* R2 */, 1 /* R3 */, 0 /* R4 */,
    10 /* G0 */, 9 /* G1 */, 8 /* G2 */, 7 /* G3 */, 6 /* G4 */, 5 /* G5 */,
    15 /* B0 */, 14 /* B1 */, 13 /* B2 */, 12 /* B3 */, 11 /* B4 */,
    1 /* hsync_polarity */, 10 /* hsync_front_porch */, 8 /* hsync_pulse_width */, 50 /* hsync_back_porch */,
    1 /* vsync_polarity */, 10 /* vsync_front_porch */, 8 /* vsync_pulse_width */, 20 /* vsync_back_porch */);

Arduino_RGB_Display *gfx = new Arduino_RGB_Display(
    SCREEN_WIDTH, SCREEN_HEIGHT, rgbpanel, 0 /* rotation */, true /* auto_flush */,
    bus, GFX_NOT_DEFINED /* RST */, st7701_type1_init_operations, sizeof(st7701_type1_init_operations));

// Pet states
enum PetState {
    HAPPY,
    SLEEPING,
    NEUTRAL
};

PetState currentState = NEUTRAL;
String aiMessage = "";

// Communication with Arduino via UART
#define UART_RX 20
#define UART_TX 19
HardwareSerial ArduinoSerial(1);

void drawHappyFace() {
    gfx->fillScreen(YELLOW);
    
   
    gfx->fillCircle(240, 200, 120, ORANGE);
    
   
    gfx->fillCircle(200, 170, 20, BLACK);
    gfx->fillCircle(280, 170, 20, BLACK);
    
  
    gfx->fillCircle(240, 230, 60, BLACK);
    gfx->fillCircle(240, 210, 60, ORANGE);
    
    
    gfx->setTextColor(BLACK);
    gfx->setTextSize(3);
    gfx->setCursor(160, 360);
    gfx->println("I'm Happy!");
    
    
    if (aiMessage.length() > 0) {
        gfx->setTextSize(2);
        gfx->setCursor(20, 420);
        gfx->println(aiMessage.substring(0, 40));
    }
}

void drawSleepingFace() {
    gfx->fillScreen(BLUE);
    
   
    gfx->fillCircle(240, 200, 120, CYAN);
    
    
    gfx->fillRect(180, 170, 40, 8, BLACK);
    gfx->fillRect(260, 170, 40, 8, BLACK);
    
    
    gfx->fillCircle(240, 230, 30, BLACK);
    gfx->fillCircle(240, 225, 30, CYAN);
    
   
    gfx->setTextColor(WHITE);
    gfx->setTextSize(4);
    gfx->setCursor(320, 140);
    gfx->println("Z");
    gfx->setCursor(340, 120);
    gfx->println("Z");
    gfx->setCursor(360, 100);
    gfx->println("Z");
    
    
    gfx->setTextSize(3);
    gfx->setCursor(140, 360);
    gfx->println("Sleeping...");
}

void drawNeutralFace() {
    gfx->fillScreen(GREEN);
    
    
    gfx->fillCircle(240, 200, 120, LIGHTGREY);
    
    
    gfx->fillCircle(200, 170, 20, BLACK);
    gfx->fillCircle(280, 170, 20, BLACK);
    
   
    gfx->fillRect(200, 230, 80, 8, BLACK);
    
    
    gfx->setTextColor(BLACK);
    gfx->setTextSize(3);
    gfx->setCursor(100, 360);
    gfx->println("DeskPet Ready");
    
    // Instructions
    gfx->setTextSize(2);
    gfx->setCursor(80, 420);
    gfx->println("Touch me to interact!");
}

void updateDisplay() {
    switch (currentState) {
        case HAPPY:
            drawHappyFace();
            break;
        case SLEEPING:
            drawSleepingFace();
            break;
        case NEUTRAL:
            drawNeutralFace();
            break;
    }
}

void setup() {
    Serial.begin(115200);
    Serial.println("DeskPet Display Starting...");

   
    if (!gfx->begin()) {
        Serial.println("Display init failed!");
    }

    gfx->fillScreen(BLACK);
    pinMode(GFX_BL, OUTPUT);
    digitalWrite(GFX_BL, HIGH);

    
    gfx->setTextColor(WHITE);
    gfx->setTextSize(4);
    gfx->setCursor(80, 200);
    gfx->println("DeskPet");
    gfx->setTextSize(2);
    gfx->setCursor(120, 260);
    gfx->println("Initializing...");
    delay(2000);

   
    ArduinoSerial.begin(115200, SERIAL_8N1, UART_RX, UART_TX);
    

    currentState = NEUTRAL;
    updateDisplay();
    
    Serial.println("Display ready!");
}

void loop() {
    
    if (ArduinoSerial.available()) {
        String cmd = ArduinoSerial.readStringUntil('\n');
        cmd.trim();
        
        Serial.print("Received: ");
        Serial.println(cmd);
        
        if (cmd == "WAKE" || cmd == "HAPPY") {
            currentState = HAPPY;
            updateDisplay();
        }
        else if (cmd == "SLEEP") {
            currentState = SLEEPING;
            updateDisplay();
        }
        else if (cmd == "NEUTRAL") {
            currentState = NEUTRAL;
            updateDisplay();
        }
        else if (cmd.startsWith("MSG:")) {
            // AI message from Arduino
            aiMessage = cmd.substring(4);
            updateDisplay();
        }
    }
    
   
    static unsigned long lastBlink = 0;
    if (millis() - lastBlink > 3000) {
        lastBlink = millis();
        
       
        if (currentState == HAPPY) {
            
        }
    }
    
    delay(10);
}