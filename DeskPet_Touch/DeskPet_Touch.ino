#include <Arduino.h>
#include <SoftwareSerial.h>

// Grove Touch Sensor connected to D2 on Base Shield
#define TOUCH_PIN 2

// UART to SenseCAP Display (TX=8, RX=7)
SoftwareSerial displaySerial(7, 8); // RX, TX

// Pet states
enum PetState {
  SLEEPING,    
  NEUTRAL,     // Awake, normal
  HAPPY,       // Happy from rubbing
  MAD          // Mad from too many taps
};

PetState currentState = SLEEPING;
unsigned long lastInteraction = 0;
const unsigned long SLEEP_TIMEOUT = 10000;  // Go to sleep after 10 seconds

// Touch detection variables
int tapCount = 0;
unsigned long lastTapTime = 0;
const unsigned long TAP_TIMEOUT = 1500;  // Reset tap count after 1.5 seconds
unsigned long touchStartTime = 0;
bool lastTouchState = false;
bool isTouching = false;
const unsigned long RUB_DURATION = 500;  // Hold for 500ms = rub

// Forward declarations
void handleTouchStart();
void handleTouchEnd();
void checkTouch();
void checkSleep();

void setup() {
  Serial.begin(9600);
  displaySerial.begin(115200);  // Match SenseCAP baud rate
  delay(1000);
  
  Serial.println("STARTED");
  Serial.println("DeskPet Cat Controller");
  Serial.println("Touch sensor on pin D2");
  Serial.println("Waiting for touch...");
  
  pinMode(TOUCH_PIN, INPUT);
  currentState = SLEEPING;
  
  // Tell display to show sleeping face
  displaySerial.println("SLEEP");
}

void checkTouch() {
  bool currentTouch = digitalRead(TOUCH_PIN);
  
  // Touch started (button pressed)
  if (currentTouch == HIGH && !lastTouchState) {
    handleTouchStart();
    lastTouchState = true;
    isTouching = true;
  } 
  // Touch ended (button released)
  else if (currentTouch == LOW && lastTouchState) {
    handleTouchEnd();
    lastTouchState = false;
    isTouching = false;
  }
}

void handleTouchStart() {
  touchStartTime = millis();
  lastInteraction = millis();
  
  // Track taps
  unsigned long currentTime = millis();
  if (currentTime - lastTapTime < TAP_TIMEOUT) {
    tapCount++;
  } else {
    tapCount = 1;  // Reset if too much time passed
  }
  lastTapTime = currentTime;
}

void handleTouchEnd() {
  unsigned long touchDuration = millis() - touchStartTime;
  
  // Determine interaction type based on duration and tap count
  if (currentState == SLEEPING) {
    // Wake up from sleep
    Serial.println("TOUCH:WAKE");
    displaySerial.println("NEUTRAL");
    currentState = NEUTRAL;
    tapCount = 0;  // Reset tap count on wake
  } 
  else if (tapCount >= 3) {
    // Mad from too many taps
    Serial.println("TOUCH:MAD");
    displaySerial.println("NEUTRAL");  // Show neutral/mad face
    currentState = MAD;
    tapCount = 0;  // Reset after getting mad
  } 
  else if (touchDuration >= RUB_DURATION) {
    // Long press = rubbing/petting
    Serial.println("TOUCH:RUB");
    displaySerial.println("HAPPY");
    currentState = HAPPY;
    tapCount = 0;  // Reset tap count on rub
  }
  else {
    // Short tap - wait to see if more taps come
    // Don't change state yet, just counted the tap
  }
}

void checkSleep() {
  if (currentState != SLEEPING) {
    if (millis() - lastInteraction > SLEEP_TIMEOUT) {
      Serial.println("STATE:SLEEP");
      displaySerial.println("SLEEP");
      currentState = SLEEPING;
      tapCount = 0;
    }
  }
}

void loop() {
  // Check for touch
  checkTouch();
  
  // Check if should go to sleep
  checkSleep();
  
  // Handle commands from Python
  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    
    if (cmd == "W") {
      currentState = NEUTRAL;
      displaySerial.println("NEUTRAL");
      lastInteraction = millis();
    } else if (cmd == "H") {
      currentState = HAPPY;
      displaySerial.println("HAPPY");
      lastInteraction = millis();
    } else if (cmd == "M") {
      currentState = MAD;
      displaySerial.println("NEUTRAL");  // Show neutral/mad face
      lastInteraction = millis();
    } else if (cmd == "s") {
      currentState = SLEEPING;
      displaySerial.println("SLEEP");
    } else if (cmd.startsWith("MSG:")) {
      // Forward AI message to display
      displaySerial.println(cmd);
    }
  }
  
  delay(10);
}
