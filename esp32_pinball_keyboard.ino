// Title: ESP32 Bluetooth Pinball Controller (FINAL WORKING SOLUTION)
// Description: Emulates a high-performance Bluetooth keyboard using the ESP32-NimBLE-Keyboard library fork.
// NOTE: Debounce is REMOVED as physical buttons were found to be electrically clean but too slow for standard debounce logic.
// Created with the help of Gemini AI

#include <BleKeyboard.h>

// --- Pin Definitions ---
// Connect one side of the button to the defined GPIO pin, and the other side to GND.
// These pins are set up with INPUT_PULLUP, so pressing the button pulls the pin LOW.
#define PIN_LEFT_FLIPPER    14  // GPIO Pin for Left Flipper button (Left Shift)
#define PIN_RIGHT_FLIPPER   27  // GPIO Pin for Right Flipper button (Right Shift)
#define PIN_LAUNCH_BALL     26  // GPIO Pin for Launch Ball/Plunger button (Enter)
#define PIN_NUDGE_LEFT      25  // GPIO Pin for Nudge Left button (Left Control)
#define PIN_NUDGE_RIGHT     2   // GPIO Pin for Nudge Right button (Right Control) - MOVED from 33
#define PIN_COIN_CREDIT     4   // GPIO Pin for Coin/Credit button (Key 5) - MOVED from 32
#define PIN_START_GAME      13  // GPIO Pin for Start Game button (Key 1) 

// --- Key Mappings (Commonly used in Pinball VR/Zen Pinball FX) ---
#define KEY_MAP_LEFT_FLIPPER    KEY_LEFT_SHIFT    // Default Left Flipper Key
#define KEY_MAP_RIGHT_FLIPPER   KEY_RIGHT_SHIFT   // Default Right Flipper Key
#define KEY_MAP_LAUNCH_BALL     KEY_RETURN        // Default Launch/Start Key (Using KEY_RETURN for Enter)
#define KEY_MAP_NUDGE_LEFT      KEY_LEFT_CTRL     // Default Nudge Left Key
#define KEY_MAP_NUDGE_RIGHT     KEY_RIGHT_CTRL    // Default Nudge Right Key
#define KEY_MAP_COIN_CREDIT     '5'               // Default Coin/Credit Key (adds credit) - Use ASCII character '5'
#define KEY_MAP_START_GAME      '1'               // Default Start Game Key - Use ASCII character '1'

// Structure to hold input configuration and state
struct ButtonInput {
  int pin;
  uint8_t key_code;
  bool last_state;  // true = released (HIGH), false = pressed (LOW)
};

// Array of all buttons and their configurations (7 buttons total)
ButtonInput buttons[] = {
  {PIN_LEFT_FLIPPER, KEY_MAP_LEFT_FLIPPER, true},
  {PIN_RIGHT_FLIPPER, KEY_MAP_RIGHT_FLIPPER, true},
  {PIN_LAUNCH_BALL, KEY_MAP_LAUNCH_BALL, true},
  {PIN_NUDGE_LEFT, KEY_MAP_NUDGE_LEFT, true},
  {PIN_NUDGE_RIGHT, KEY_MAP_NUDGE_RIGHT, true},
  {PIN_COIN_CREDIT, KEY_MAP_COIN_CREDIT, true},
  {PIN_START_GAME, KEY_MAP_START_GAME, true}
};

// --- BleKeyboard Globals ---
static const char* DEVICE_NAME = "PinballVR_Controller";
static const char* MANUFACTURER_NAME = "Pete's Mod";
BleKeyboard bleKeyboard(DEVICE_NAME, MANUFACTURER_NAME);

// Flag to track connection status changes
bool connectedStatus = false;

void setup() {
  Serial.begin(115200);
  Serial.println("Starting ESP32 NimBLE Pinball Controller (FINAL WORKING SOLUTION)...");

  // Initialize all input pins
  for (size_t i = 0; i < sizeof(buttons) / sizeof(buttons[0]); i++) {
    pinMode(buttons[i].pin, INPUT_PULLUP);
    buttons[i].last_state = HIGH;
  }

  // Start the BLE Keyboard Service
  Serial.print("Starting BLE keyboard advertising as: ");
  Serial.println(DEVICE_NAME);
  bleKeyboard.begin();
  
  Serial.println("BLE Keyboard Service Started. Ready to pair.");
}

// --- Main Loop (No Debounce) ---
void loop() {
  if (bleKeyboard.isConnected()) {
    
    if (connectedStatus == false) {
      Serial.println("--- CONNECTION ESTABLISHED --- LISTENING (FINAL CODE).");
      connectedStatus = true;
    }

    // --- BUTTON SCANNING LOGIC (NO DEBOUNCE) ---
    for (size_t i = 0; i < sizeof(buttons) / sizeof(buttons[0]); i++) {
      int reading = digitalRead(buttons[i].pin);
      
      // If the current reading is different from the last confirmed state, act immediately.
      if (reading != buttons[i].last_state) {
        
        if (reading == LOW) {
          // Button is PRESSED (LOW due to short to GND)
          bleKeyboard.press(buttons[i].key_code);
          Serial.print("Key PRESSED (Pin ");
          Serial.print(buttons[i].pin);
          Serial.println(")");
        } else {
          // Button is RELEASED (HIGH due to pullup)
          bleKeyboard.release(buttons[i].key_code);
          Serial.print("Key RELEASED (Pin ");
          Serial.print(buttons[i].pin);
          Serial.println(")");
        }

        // Update the last confirmed state
        buttons[i].last_state = reading;
      }
    }
  } else {
    if (connectedStatus == true) {
      Serial.println("--- CONNECTION LOST --- Advertising again.");
      connectedStatus = false;
    }
    if (millis() % 5000 < 50) { 
      Serial.println("Waiting for Bluetooth connection...");
    }
  }

  // Small delay to keep the loop from running too fast
  delay(1);
}
