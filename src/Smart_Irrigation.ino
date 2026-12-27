#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>
#include <string.h>
#include <stdlib.h>

// ==========================================
// SMART AUTOMATIC IRRIGATION
// Arduino UNO - Relay ACTIVE LOW
// ==========================================

LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte sensorPin = A0;
const byte relayPin = 7;

// Sensor calibration
const int DRY_LIMIT = 150;
const int WET_LIMIT = 700;

// Air = 0, dry soil = 6 in your measurements.
// Values 0-5 are treated as invalid/unsafe.
const int MIN_VALID_MOISTURE = 5;

// Safety settings
const unsigned long AUTO_MAX_RUN_TIME = 15000UL;
const unsigned long PUMP_TEST_TIME = 3000UL;
const unsigned long COOLDOWN_TIME = 90000UL;
const unsigned long DRY_CONFIRM_TIME = 3000UL;

const unsigned long PAGE_INTERVAL = 3000UL;
const unsigned long SENSOR_CHECK_INTERVAL = 500UL;

const int EEPROM_ADDRESS = 0;
const unsigned long HISTORY_MAGIC = 12345678UL;

// ==========================================
// DATA
// ==========================================

struct WateringHistory {
  unsigned long magic;
  unsigned long wateringCount;
  unsigned long totalSeconds;
};

WateringHistory history;

// ==========================================
// STATE
// ==========================================

bool pumpState = false;
bool pumpTestMode = false;
bool autoEnabled = true;
bool safetyLock = false;
bool sensorInvalid = false;
bool historyPage = false;
bool dryTiming = false;

unsigned long pumpStartTime = 0;
unsigned long lastRunDuration = 0;
unsigned long lastWateringEnd = 0;
unsigned long dryStartTime = 0;
unsigned long lastPageChange = 0;
unsigned long lastSensorCheck = 0;

int moisture = 0;

char commandBuffer[32];

// ==========================================
// EEPROM
// ==========================================

void saveHistory() {
  EEPROM.put(EEPROM_ADDRESS, history);
}

void loadHistory() {
  EEPROM.get(EEPROM_ADDRESS, history);

  if (history.magic != HISTORY_MAGIC) {
    history.magic = HISTORY_MAGIC;
    history.wateringCount = 0;
    history.totalSeconds = 0;
    saveHistory();
  }
}

// ==========================================
// SENSOR
// ==========================================

int readMoisture() {
  unsigned long total = 0;

  for (byte i = 0; i < 10; i++) {
    total += analogRead(sensorPin);
    delay(5);
  }

  int rawReading = total / 10;

  // Higher number = more moisture
  return 1023 - rawReading;
}

// ==========================================
// COOLDOWN
// ==========================================

bool cooldownActive() {
  if (lastWateringEnd == 0) {
    return false;
  }

  return millis() - lastWateringEnd < COOLDOWN_TIME;
}

// ==========================================
// TIME DISPLAY
// ==========================================

void displayRunTime() {
  unsigned long seconds;

  if (pumpState) {
    seconds = (millis() - pumpStartTime) / 1000UL;
  } else {
    seconds = lastRunDuration / 1000UL;
  }

  unsigned long minutes = seconds / 60UL;
  unsigned long remainingSeconds = seconds % 60UL;

  lcd.setCursor(0, 1);

  if (pumpState) {
    lcd.print(F("Running "));
  } else {
    lcd.print(F("Last run "));
  }

  if (minutes < 10) lcd.print('0');
  lcd.print(minutes);
  lcd.print(':');

  if (remainingSeconds < 10) lcd.print('0');
  lcd.print(remainingSeconds);

  lcd.print(F("   "));
}

// ==========================================
// PUMP CONTROL
// ==========================================

void startWatering(bool isTest) {
  if (pumpState || safetyLock || sensorInvalid) {
    return;
  }

  pumpState = true;
  pumpTestMode = isTest;
  pumpStartTime = millis();

  digitalWrite(relayPin, LOW);

  dryTiming = false;

  if (isTest) {
    Serial.println(F("Pump Test STARTED"));
    Serial.println(F("Maximum: 3 seconds"));
  } else {
    Serial.println(F("AUTOMATIC WATERING STARTED"));
    Serial.println(F("Maximum: 15 seconds"));
  }
}

void finishWatering() {
  if (!pumpState) {
    return;
  }

  lastRunDuration = millis() - pumpStartTime;

  history.wateringCount++;
  history.totalSeconds += lastRunDuration / 1000UL;

  saveHistory();

  pumpState = false;
  pumpTestMode = false;

  lastWateringEnd = millis();

  digitalWrite(relayPin, HIGH);

  Serial.print(F("Pump stopped. Runtime: "));
  Serial.print(lastRunDuration / 1000UL);
  Serial.println(F(" seconds."));
}

// ==========================================
// STATUS
// ==========================================

void showSettings() {
  Serial.println();
  Serial.println(F("===== SETTINGS ====="));

  Serial.print(F("Dry Limit: "));
  Serial.println(DRY_LIMIT);

  Serial.print(F("Wet Limit: "));
  Serial.println(WET_LIMIT);

  Serial.print(F("Maximum Run: "));
  Serial.println(AUTO_MAX_RUN_TIME / 1000UL);

  Serial.print(F("Cooldown: "));
  Serial.println(COOLDOWN_TIME / 1000UL);

  Serial.println(F("===================="));
}

void showStatus() {
  moisture = readMoisture();

  Serial.println();
  Serial.println(F("===== SYSTEM STATUS ====="));

  Serial.print(F("Soil Moisture: "));
  Serial.println(moisture);

  Serial.print(F("Pump: "));
  Serial.println(pumpState ? F("ON") : F("OFF"));

  Serial.print(F("Mode: "));
  Serial.println(autoEnabled ? F("AUTOMATIC") : F("DISABLED"));

  Serial.print(F("Sensor: "));
  Serial.println(sensorInvalid ? F("INVALID") : F("RESPONDING"));

  Serial.print(F("Safety Lock: "));
  Serial.println(safetyLock ? F("ON") : F("OFF"));

  Serial.print(F("Cooldown: "));
  Serial.println(cooldownActive() ? F("ON") : F("OFF"));

  Serial.print(F("Current Run Time: "));
  Serial.print(pumpState ?
    (millis() - pumpStartTime) / 1000UL : 0);
  Serial.println(F(" sec"));

  Serial.print(F("Last Run Time: "));
  Serial.print(lastRunDuration / 1000UL);
  Serial.println(F(" sec"));

  Serial.print(F("Watering Count: "));
  Serial.println(history.wateringCount);

  Serial.print(F("Total Pump Time: "));
  Serial.print(history.totalSeconds);
  Serial.println(F(" sec"));

  Serial.println(F("========================="));
}

// ==========================================
// SERIAL INPUT
// ==========================================

bool readCommand() {
  if (!Serial.available()) {
    return false;
  }

  size_t len = Serial.readBytesUntil(
    '\n', commandBuffer, sizeof(commandBuffer) - 1
  );

  commandBuffer[len] = '\0';

  int start = 0;

  while (commandBuffer[start] == ' ') {
    start++;
  }

  if (start > 0) {
    memmove(
      commandBuffer,
      commandBuffer + start,
      strlen(commandBuffer + start) + 1
    );
  }

  int length = strlen(commandBuffer);

  while (length > 0 &&
         (commandBuffer[length - 1] == ' ' ||
          commandBuffer[length - 1] == '\r')) {
    commandBuffer[--length] = '\0';
  }

  for (int i = 0; commandBuffer[i] != '\0'; i++) {
    if (commandBuffer[i] >= 'a' &&
        commandBuffer[i] <= 'z') {
      commandBuffer[i] -= 32;
    }
  }

  return length > 0;
}

// ==========================================
// COMMANDS
// ==========================================

void handleCommand() {

  if (strcmp(commandBuffer, "STATUS") == 0) {
    showStatus();
    return;
  }

  if (strcmp(commandBuffer, "SHOW") == 0) {
    showSettings();
    return;
  }

  if (strcmp(commandBuffer, "AUTO ON") == 0) {
    moisture = readMoisture();

    if (sensorInvalid || moisture <= MIN_VALID_MOISTURE ||
        safetyLock) {
      Serial.println(F("Cannot enable AUTO. Check sensor/safety."));
      return;
    }

    autoEnabled = true;
    Serial.println(F("Automatic Mode ENABLED"));
    return;
  }

  if (strcmp(commandBuffer, "AUTO OFF") == 0) {
    autoEnabled = false;
    dryTiming = false;

    if (pumpState && !pumpTestMode) {
      finishWatering();
    }

    Serial.println(F("Automatic Mode DISABLED"));
    return;
  }

  if (strcmp(commandBuffer, "PUMP OFF") == 0) {
    if (pumpState) {
      finishWatering();
      Serial.println(F("Pump stopped manually."));
    } else {
      Serial.println(F("Pump already OFF"));
    }
    return;
  }

  if (strcmp(commandBuffer, "PUMP TEST") == 0) {
    if (pumpState || safetyLock ||
        sensorInvalid || cooldownActive()) {
      Serial.println(F("System not ready for pump test."));
      return;
    }

    startWatering(true);
    return;
  }

  if (strcmp(commandBuffer, "PUMP ON") == 0) {
    Serial.println(F("Direct pump start disabled."));
    return;
  }

  if (strcmp(commandBuffer, "RESET SAFETY") == 0) {
    if (pumpState) {
      Serial.println(F("Stop pump first."));
      return;
    }

    moisture = readMoisture();

    if (moisture <= MIN_VALID_MOISTURE) {
      Serial.println(F("Cannot reset: check sensor."));
      return;
    }

    safetyLock = false;
    Serial.println(F("Safety Lock RESET"));
    return;
  }

  if (strcmp(commandBuffer, "TEST") == 0) {
    Wire.beginTransmission(0x27);
    bool lcdOK = (Wire.endTransmission() == 0);

    Serial.println(
      lcdOK ? F("[PASS] LCD detected") :
              F("[FAIL] LCD not detected")
    );

    Serial.print(F("Sensor reading: "));
    Serial.println(readMoisture());

    Serial.println(F("Relay test skipped."));
    return;
  }

  if (commandBuffer[0] == 'C' &&
      commandBuffer[1] == ' ') {
    unsigned long value = strtoul(
      commandBuffer + 2, NULL, 10
    );

    if (value > 3600 || pumpState) {
      Serial.println(F("Invalid cooldown."));
      return;
    }

    // Cooldown is fixed in this version.
    Serial.println(F("Cooldown is fixed at 90 seconds."));
    return;
  }

  Serial.println(F("Unknown command."));
}

// ==========================================
// SETUP
// ==========================================

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(100);

  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH);

  Wire.begin();

  lcd.init();
  lcd.backlight();

  loadHistory();

  moisture = readMoisture();
  sensorInvalid = (moisture <= MIN_VALID_MOISTURE);

  lcd.setCursor(0, 0);
  lcd.print(F("Smart Irrigation"));

  lcd.setCursor(0, 1);
  lcd.print(F("Starting..."));

  delay(2000);
  lcd.clear();

  Serial.println();
  Serial.println(F("SMART IRRIGATION READY"));
  Serial.println(F("----------------------"));
  Serial.println(F("Mode: AUTOMATIC"));
  Serial.println(F("Dry Limit: 150"));
  Serial.println(F("Wet Limit: 700"));
  Serial.println(F("Max Run: 15 sec"));
  Serial.println(F("Cooldown: 90 sec"));

  Serial.println(F("Commands:"));
  Serial.println(F("STATUS"));
  Serial.println(F("SHOW"));
  Serial.println(F("AUTO ON"));
  Serial.println(F("AUTO OFF"));
  Serial.println(F("PUMP TEST"));
  Serial.println(F("PUMP OFF"));
  Serial.println(F("RESET SAFETY"));
  Serial.println(F("TEST"));

  Serial.println(F("----------------------"));
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {

  // Serial commands
  if (readCommand()) {
    handleCommand();
  }

  // Periodic sensor reading
  if (millis() - lastSensorCheck >= SENSOR_CHECK_INTERVAL) {
    lastSensorCheck = millis();

    moisture = readMoisture();

    sensorInvalid = (moisture <= MIN_VALID_MOISTURE);

    // Stop immediately if sensor becomes invalid
    if (sensorInvalid) {
      dryTiming = false;

      if (pumpState) {
        finishWatering();

        safetyLock = true;

        Serial.println(F("SAFETY LOCK: Invalid sensor reading."));
        Serial.println(F("Check probe before restarting."));
      }
    }
  }

  // ========================================
  // AUTOMATIC WATERING
  // ========================================

  if (autoEnabled && !sensorInvalid &&
      !safetyLock && !cooldownActive()) {

    // Dry soil detection
    if (!pumpState && moisture <= DRY_LIMIT) {

      if (!dryTiming) {
        dryTiming = true;
        dryStartTime = millis();
      }

      if (millis() - dryStartTime >= DRY_CONFIRM_TIME) {
        startWatering(false);
        Serial.println(F("Soil is DRY."));
      }
    }

    else if (!pumpState) {
      dryTiming = false;
    }

    // Stop when target moisture is reached
    if (pumpState && !pumpTestMode &&
        moisture >= WET_LIMIT) {

      finishWatering();

      Serial.println(F("Target moisture reached."));
      Serial.println(F("Pump stopped automatically."));
    }
  }

  // ========================================
  // MAXIMUM RUN TIME PROTECTION
  // ========================================

  if (pumpState) {

    unsigned long allowedTime =
      pumpTestMode ?
      PUMP_TEST_TIME :
      AUTO_MAX_RUN_TIME;

    if (millis() - pumpStartTime >= allowedTime) {

      bool wasTest = pumpTestMode;

      finishWatering();

      if (!wasTest) {
        safetyLock = true;

        Serial.println(F("SAFETY LOCK ACTIVATED"));
        Serial.println(F("Maximum runtime reached."));
        Serial.println(F("Inspect pump, water and sensor."));
      }
    }
  }

  // Relay output
  digitalWrite(relayPin, pumpState ? LOW : HIGH);

  // ========================================
  // LCD PAGES
  // ========================================

  if (millis() - lastPageChange >= PAGE_INTERVAL) {
    lastPageChange = millis();
    historyPage = !historyPage;
    lcd.clear();
  }

  if (sensorInvalid) {
    lcd.setCursor(0, 0);
    lcd.print(F("Sensor Invalid  "));

    lcd.setCursor(0, 1);
    lcd.print(F("Check Probe     "));
  }

  else if (safetyLock) {
    lcd.setCursor(0, 0);
    lcd.print(F("SAFETY LOCK     "));

    lcd.setCursor(0, 1);
    lcd.print(F("Reset Required  "));
  }

  else if (!historyPage) {

    lcd.setCursor(0, 0);
    lcd.print(F("Soil: "));
    lcd.print(moisture);
    lcd.print(F("       "));

    displayRunTime();

  }

  else {

    lcd.setCursor(0, 0);
    lcd.print(F("Watering Count:"));

    lcd.setCursor(0, 1);
    lcd.print(history.wateringCount);
    lcd.print(F(" Times"));
  }

  delay(100);
}
