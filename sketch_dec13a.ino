// Study Desk Comfort Monitor - reads DHT11 + LDR, sends data over serial
#include <DHT.h>

// ---- Pins ----
const int DHT_PIN    = 2;
const int LDR_PIN    = A0;
const int LED_PIN    = 9;
const int BUZZER_PIN = 8;

// ---- Settings ----
const unsigned long SEND_INTERVAL = 2000; // ms between readings (DHT11 needs >= 1 s)
const float TEMP_ALARM = 28.0;            // °C: above this the LED turns on

DHT dht(DHT_PIN, DHT11);
unsigned long lastSend = 0;
bool wasTooWarm = false;

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  // millis() instead of delay(): the loop never blocks
  if (millis() - lastSend >= SEND_INTERVAL) {
    lastSend = millis();
    readAndSend();
  }
}

// Reads all sensors, updates outputs, sends one message
void readAndSend() {
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();
  int light  = analogRead(LDR_PIN);   // 0..1023 (10-bit ADC)

  if (isnan(temp) || isnan(hum)) return; // skip failed DHT reads

  updateOutputs(temp);
  sendData(temp, hum, light);
}

// LED on when too warm, short beep only when it BECOMES too warm
void updateOutputs(float temp) {
  bool tooWarm = temp > TEMP_ALARM;
  digitalWrite(LED_PIN, tooWarm ? HIGH : LOW);
  if (tooWarm && !wasTooWarm) beep();
  wasTooWarm = tooWarm;
}

void beep() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(100);                 // short, acceptable here
  digitalWrite(BUZZER_PIN, LOW);
}

// Format: T:<temp>;H:<hum>;L:<raw light>\n
void sendData(float temp, float hum, int light) {
  Serial.print("T:"); Serial.print(temp, 1);
  Serial.print(";H:"); Serial.print(hum, 1);
  Serial.print(";L:"); Serial.println(light);
}