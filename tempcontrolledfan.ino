#include <DHT.h>

#define DHTPIN 6
#define DHTTYPE DHT11
#define FAN 7

// Global variables
float temp = 0.0;
float lastTemp = 0.0;
int fanState = 0;  // 0 = OFF, 1 = ON
unsigned long previousMillis = 0;
unsigned long readInterval = 2000;

DHT dht(DHTPIN, DHTTYPE);

// ------------------------------------------------------------
// Function: Initialize System
// ------------------------------------------------------------
void initializeSystem() {
  Serial.println("========================================");
  Serial.println("     ADVANCED AUTOMATIC FAN SYSTEM      ");
  Serial.println("========================================");
  Serial.println("System Booting...");
  delay(1000);

  Serial.println("Calibrating DHT11 Sensor...");
  for (int i = 1; i <= 5; i++) {
    Serial.print("Calibration Step ");
    Serial.println(i);
    delay(500);
  }
  Serial.println("Calibration Completed.");
  Serial.println("----------------------------------------\n");
}

// ------------------------------------------------------------
// Function: Read Temperature & Validate
// ------------------------------------------------------------
float readTemperature() {
  float t = dht.readTemperature();

  if (isnan(t)) {
    Serial.println("[ERROR] Sensor reading failed. Retrying...");
    return lastTemp;  // fallback to last good reading
  }

  lastTemp = t;
  return t;
}

// ------------------------------------------------------------
// Function: Log Data Every Cycle
// ------------------------------------------------------------
void logData(float tempValue) {
  Serial.println("---------- SYSTEM LOG ----------");
  Serial.print("Current Temperature: ");
  Serial.print(tempValue);
  Serial.println(" °C");

  Serial.print("Fan State: ");
  if (fanState == 1)
    Serial.println("ON");
  else
    Serial.println("OFF");

  Serial.print("Timestamp: ");
  Serial.println(millis());
  Serial.println("--------------------------------\n");
}

// ------------------------------------------------------------
// Function: Decide Fan Behavior
// ------------------------------------------------------------
void controlFan(float t) {
  if (t < 18) {
    if (fanState != 0) {
      Serial.println("Temperature LOW → Turning FAN OFF");
      digitalWrite(FAN, HIGH);  // OFF
      fanState = 0;
    }
  }
  else if (t >= 18 && t < 25) {
    if (fanState != 1) {
      Serial.println("Temperature WARM → FAN ON (Normal Mode)");
      digitalWrite(FAN, LOW); // ON
      fanState = 1;
    }
  }
  else if (t >= 25 && t < 35) {
    if (fanState != 1) {
      Serial.println("Temperature HIGH → FAN ON (Cooling Mode)");
      digitalWrite(FAN, LOW);
      fanState = 1;
    }
  }
  else {
    Serial.println("[ALERT] Temperature TOO HIGH!");
    Serial.println("Activating OVERHEAT Protection Mode...");
    digitalWrite(FAN, LOW); // ON full time
    fanState = 1;

    // Overheat wait loop
    for (int i = 5; i >= 1; i--) {
      Serial.print("Cooling countdown ");
      Serial.println(i);
      delay(500);
    }
  }
}

// ------------------------------------------------------------
// Function: Extra System Status Messages
// ------------------------------------------------------------
void systemStatus(float t) {
  if (t < 10) {
    Serial.println("Environment Status: Extremely Cold ❄️");
  } else if (t < 18) {
    Serial.println("Environment Status: Cool 🌥️");
  } else if (t < 25) {
    Serial.println("Environment Status: Comfortable 🙂");
  } else if (t < 32) {
    Serial.println("Environment Status: Hot ☀️");
  } else {
    Serial.println("Environment Status: Very Hot 🔥");
  }
}

// ------------------------------------------------------------
// Setup
// ------------------------------------------------------------
void setup() {
  pinMode(FAN, OUTPUT);
  digitalWrite(FAN, HIGH); // OFF

  Serial.begin(9600);
  dht.begin();

  initializeSystem();
}

// ------------------------------------------------------------
// Main Loop
// ------------------------------------------------------------
void loop() {
  unsigned long currentMillis = millis();

  // Read sensor every 2 seconds
  if (currentMillis - previousMillis >= readInterval) {
    previousMillis = currentMillis;

    temp = readTemperature();
    logData(temp);

    systemStatus(temp);
    controlFan(temp);
  }
}

