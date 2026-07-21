// ==========================================
// PIN DEFINITIONS (NodeMCU ESP-12E Mapping)
// ==========================================
#define THERMISTOR_PIN D0    // Digital input from KY-028 DO
#define FAN_LED D1           // Green LED for Fan
#define LDR_PIN A0           // LDR Analog Pin
#define HOUSE_LED D2         // Yellow LED for House Lights
#define RED_LED 3           // Shared Red LED (Intruder/Security)
#define WELCOME_LED D4       // Blue LED for Welcome Light
#define PIR_PIN D5           // Shared PIR Sensor
#define DOOR_BUTTON D7       // Doorbell Push Button
#define SECURITY_BUTTON D3    // Security Mode Push Button (RX / GPIO3)
#define BUZZER_PIN D8        // Common Buzzer

// ==========================================
// SYSTEM THRESHOLDS 
// ==========================================
const int LIGHT_THRESHOLD = 700; 

// ==========================================
// STATE VARIABLES
// ==========================================
// Button States
bool lastDoorButtonState = HIGH;
bool lastSecButtonState = HIGH;

// Security System
bool securityMode = false;
unsigned long lastFlashTime = 0;
bool flashState = false;

// Door System
bool doorOpened = false;
unsigned long doorOpenTime = 0;
const int DOOR_OPEN_DURATION = 3000; // Door stays open for 3 seconds

// Temp System Buzzer Timer
bool tempBuzzerPlayed = false;
unsigned long tempBuzzerStartTime = 0;

void setup() {
  // --- INPUTS ---
  pinMode(THERMISTOR_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);
  pinMode(PIR_PIN, INPUT); 
  
  // Using Internal Pull-ups for both buttons
  pinMode(DOOR_BUTTON, INPUT_PULLUP); 
  pinMode(SECURITY_BUTTON, INPUT_PULLUP); 

  // --- OUTPUTS ---
  pinMode(FAN_LED, OUTPUT);
  pinMode(HOUSE_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(WELCOME_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Initial States -> Everything OFF
  digitalWrite(FAN_LED, LOW);
  digitalWrite(HOUSE_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(WELCOME_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  lastDoorButtonState = digitalRead(DOOR_BUTTON);
  lastSecButtonState = digitalRead(SECURITY_BUTTON);
}

void loop() {
  unsigned long currentMillis = millis();
  
  // These variables help us figure out if the buzzer should be ON this frame
  bool requestBuzzerTemp = false;

  // Create a continuous blinking heartbeat every 200ms for flash effects
  if (currentMillis - lastFlashTime >= 200) {
    lastFlashTime = currentMillis;
    flashState = !flashState;
  }

  // ----------------------------------------
  // 1. THERMISTOR: TEMPERATURE & FAN
  // ----------------------------------------
  bool highTemp = (digitalRead(THERMISTOR_PIN) == LOW);

  if (highTemp) {
    digitalWrite(FAN_LED, HIGH);

    if (!tempBuzzerPlayed) {
      if (tempBuzzerStartTime == 0) tempBuzzerStartTime = currentMillis;

      // Request buzzer for the first 2 seconds
      if (currentMillis - tempBuzzerStartTime < 2000) {
        requestBuzzerTemp = true;
      } else {
        tempBuzzerPlayed = true;
      }
    }

  } else {
    digitalWrite(FAN_LED, LOW);
    tempBuzzerPlayed = false;
    tempBuzzerStartTime = 0;
  }

  // ----------------------------------------
  // 2. LDR: AUTOMATIC LIGHTING
  // ----------------------------------------
  int ldrValue = analogRead(LDR_PIN);

  if (ldrValue > LIGHT_THRESHOLD) {   // Dark -> Lights ON
    digitalWrite(HOUSE_LED, HIGH);
  } else {                            // Bright -> Lights OFF
    digitalWrite(HOUSE_LED, LOW);
  }

  // ----------------------------------------
  // 3. DOORBELL BUTTON
  // ----------------------------------------
  bool currentDoorState = digitalRead(DOOR_BUTTON);

  // Detect button press
  if (currentDoorState == LOW && lastDoorButtonState == HIGH) {

    delay(20);   // Debounce

    if (digitalRead(DOOR_BUTTON) == LOW && !doorOpened) {
      // Welcome Light
      digitalWrite(WELCOME_LED, HIGH);

      doorOpened = true;
      doorOpenTime = millis();
    }
  }   

  lastDoorButtonState = currentDoorState;

  // Auto close after 3 seconds
  if (doorOpened && (millis() - doorOpenTime >= DOOR_OPEN_DURATION)) {
    digitalWrite(WELCOME_LED, LOW);
    doorOpened = false;
  }

  // ----------------------------------------
  // 4. SECURITY MODE TOGGLE BUTTON
  // ----------------------------------------
  bool currentSecState = digitalRead(SECURITY_BUTTON);
  if (currentSecState == LOW && lastSecButtonState == HIGH) {
    delay(50); // Debounce
    securityMode = !securityMode; 
    
    // Quick beep to acknowledge mode change
    digitalWrite(BUZZER_PIN, HIGH);
    delay(100);
    digitalWrite(BUZZER_PIN, LOW);
  }
  lastSecButtonState = currentSecState;

  // ----------------------------------------
  // 5. PIR SENSOR LOGIC
  // ----------------------------------------
  bool motionDetected = (digitalRead(PIR_PIN) == LOW);
  
  if (securityMode) {
    // -------- SECURITY MODE ON --------
    if (motionDetected) {
      digitalWrite(RED_LED, flashState);
    } else {
      digitalWrite(RED_LED, LOW);
    }
  } else {
    // -------- SECURITY MODE OFF --------
    if (motionDetected) {
      // Intruder indication
      digitalWrite(RED_LED, HIGH);
    } else {
      digitalWrite(RED_LED, LOW);
    }
  }

  // ----------------------------------------
  // 6. MASTER BUZZER CONTROL
  // ----------------------------------------
  if (requestBuzzerTemp) {
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}
