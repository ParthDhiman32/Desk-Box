#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// --- Wi-Fi & API Config ---
const char* WIFI_SSID = "Excitel_Parth dhiman 4G";
const char* WIFI_PASS = "88888888";

// Open-Meteo example (replace latitude/longitude with your location)
const char* API_URL = "https://api.open-meteo.com/v1/forecast?latitude=28.5059&longitude=77.0223&current=temperature_2m,relative_humidity_2m,wind_speed_10m";

// --- Pins & Display Config ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

#define DHTPIN 15
#define DHTTYPE DHT11

#define TOUCH_PIN 17
#define TOUCH_ACTIVE_STATE HIGH  // Change to LOW if your touch module is active-low
#define TOUCH_INACTIVE_STATE (TOUCH_ACTIVE_STATE == HIGH ? LOW : HIGH)

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHT dht(DHTPIN, DHTTYPE);

// --- State & Timing ---
bool useApiMode = false;
bool lastTouchReading = TOUCH_INACTIVE_STATE;
bool touchState = TOUCH_INACTIVE_STATE;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 80;

unsigned long lastSensorRead = 0;
const unsigned long sensorInterval = 2000;

unsigned long lastApiFetch = 0;
const unsigned long apiInterval = 300000; // 5 minutes

float roomTemp = 0.0;
float roomHum = 0.0;
float heatIndexC = 0.0;

float apiTemp = 0.0;
float apiHum = 0.0;
float apiWind = 0.0;
bool apiHasData = false;

void updateSensorReadings() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t) && !isnan(h)) {
    roomTemp = t;
    roomHum = h;
    heatIndexC = dht.computeHeatIndex(t, h, false);
  }
}

void fetchApiData() {
  if (WiFi.status() != WL_CONNECTED) {
    if (WiFi.status() == WL_IDLE_STATUS || WiFi.status() == WL_DISCONNECTED) {
      WiFi.begin(WIFI_SSID, WIFI_PASS);
    }
    unsigned long startAttempt = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 5000) {
      delay(100);
    }
  }

  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  HTTPClient http;
  http.begin(API_URL);
  int httpCode = http.GET();

  if (httpCode == HTTP_CODE_OK) {
    String payload = http.getString();
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (!error && doc["current"].is<JsonObject>()) {
      apiTemp = doc["current"]["temperature_2m"] | 0.0;
      apiHum = doc["current"]["relative_humidity_2m"] | 0.0;
      apiWind = doc["current"]["wind_speed_10m"] | 0.0;
      apiHasData = true;
      lastApiFetch = millis();
    }
  }
  http.end();
}

void drawScreen() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);

  if (!useApiMode) {
    display.println("[LIVE] DESK BOX");
    display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

    display.setTextSize(2);
    display.setCursor(0, 16);
    display.print(roomTemp, 1);
    display.println(" C");

    display.setTextSize(1);
    display.setCursor(0, 38);
    display.print("Humidity: ");
    display.print(roomHum, 0);
    display.println(" %");

    display.setCursor(0, 50);
    display.print("Feels Like: ");
    display.print(heatIndexC, 1);
    display.println(" C");
  } else {
    display.println("[API] WEATHER FEED");
    display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

    if (!apiHasData) {
      display.setCursor(0, 24);
      display.println("No API data yet.");
      display.println("Check Wi-Fi & URL.");
    } else {
      display.setTextSize(2);
      display.setCursor(0, 16);
      display.print(apiTemp, 1);
      display.println(" C");

      display.setTextSize(1);
      display.setCursor(0, 38);
      display.print("Humidity: ");
      display.print(apiHum, 0);
      display.println(" %");

      display.setCursor(0, 50);
      display.print("Wind: ");
      display.print(apiWind, 1);
      display.println(" km/h");
    }
  }

  display.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(TOUCH_PIN, INPUT);
  dht.begin();

  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED init failed");
    while (true) delay(100);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.println("Desk Box Booting...");
  display.display();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 7000) {
    delay(200);
  }

  delay(500);
  updateSensorReadings();
  fetchApiData();
  drawScreen();
}

void loop() {
  // Toggle between LIVE and API mode when touch sensor triggers
  bool reading = digitalRead(TOUCH_PIN);
  if (reading != lastTouchReading) {
    lastDebounceTime = millis();
  }
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != touchState) {
      touchState = reading;
      if (touchState == TOUCH_ACTIVE_STATE) {
        useApiMode = !useApiMode;
        if (useApiMode && (!apiHasData || (millis() - lastApiFetch >= apiInterval))) {
          display.clearDisplay();
          display.setTextColor(SSD1306_WHITE);
          display.setTextSize(1);
          display.setCursor(0, 24);
          display.println("Fetching API data...");
          display.display();
          fetchApiData();
        }
        drawScreen();
      }
    }
  }
  lastTouchReading = reading;

  // Read DHT11 periodically
  if (millis() - lastSensorRead >= sensorInterval) {
    lastSensorRead = millis();
    updateSensorReadings();
    if (!useApiMode) {
      drawScreen();
    }
  }

  // Refresh API data periodically
  if (apiHasData && (millis() - lastApiFetch >= apiInterval)) {
    fetchApiData();
    if (useApiMode) {
      drawScreen();
    }
  }
}