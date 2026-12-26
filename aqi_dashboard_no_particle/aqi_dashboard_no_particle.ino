/*
  ESP32 + ST7789 (320x240 landscape) — 4-Row Dashboard
  -------------------------------------------------------------
  4 equal horizontal rows: CO2 / AQI / TEMP / HUMIDITY.

  NETWORK: the ESP32 now creates its OWN WiFi network (Access Point).
    Join "AirMonitor" from your phone/laptop, then open
    http://192.168.4.1  to see the dashboard.
    Calibration page: http://192.168.4.1/calibrate

  WARNING COLOR (label + value together):
    Each row has a warnThreshold. If the value reaches or exceeds
    it, BOTH the label and the number turn orange.
    Set warnThreshold to -1 to disable it for a row.

  REQUIRED USER_SETUP.H:
    #define LOAD_GFXFF

  FILES (all in the same sketch folder):
    air_monitor.ino   (this file)
    webpage.h         (your original dashboard page, unchanged)
    calibrate.h       (new: calibration page + sidebar button)
*/
#include <FS.h>

#include "webpage.h"
#include "calibrate.h"
#include <TFT_eSPI.h>
#include <SPI.h>
#include <Wire.h>
#include <SensirionI2cScd4x.h>
#include <WiFi.h>
#include <WebServer.h>

SensirionI2cScd4x scd4x;

TFT_eSPI tft = TFT_eSPI();

#define SD_CS 15

// ---------------- PALETTE ----------------
#define BG        TFT_BLACK
#define ROW_BG    0x0100
#define BORDER    0x0400
#define GREEN_HI  0x07E0
#define TXT_MAIN  TFT_WHITE
#define TXT_DIM   0x4228
#define WARN_CLR  0x023F    // R/B swapped for this panel's BGR color order -> renders orange

const int SCR_W = 320, SCR_H = 240;
const int ROW_H = SCR_H / 4;
const int VALUE_X_START = 150;
float co2 = 0;
float temperature = 0;
float humidity = 0;
const uint8_t PWM_PIN = 27;

// ---------------- ACCESS POINT SETTINGS ----------------
const char* AP_SSID     = "AirMonitor";
const char* AP_PASSWORD = "12345678";     // min 8 characters. Use "" for an open network.
IPAddress ap_IP(192, 168, 4, 1);
IPAddress ap_gateway(192, 168, 4, 1);
IPAddress ap_subnet(255, 255, 255, 0);

volatile unsigned long lastMicros = 0;
volatile unsigned long th = 0;
volatile unsigned long tl = 0;
volatile bool haveNew = false;

float pm25 = 0;
int AQI = 0;

WebServer server(80);

struct Row {
  const char* label;
  const char* unit;
  float value;
  int decimals;
  int xOffset;
  float warnThreshold;   // label + value turn orange at/above this. -1 = disabled.
};

// ---------------- EDIT VALUES / OFFSETS / THRESHOLDS HERE ----------------
Row rows[4] = {
  { "CO2",      "ppm", 479.0, 0,   0, 1000.0 },
  { "AQI",      "",     75.0, 0,   -35,  150.0 },
  { "TEMP",     "C",    17.0, 1,   10,   38.0 },
  { "HUMIDITY", "%",    45.0, 0,   -23,   70.0 },
};
// ---------------------------------------------------------------------------
int pm25_to_aqi(float pm) {
  struct BP {
    float cl, ch;
    int il, ih;
  };

  BP t[] = {
      {0, 30, 0, 50},
      {31, 60, 51, 100},
      {61, 90, 101, 200},
      {91, 120, 201, 300},
      {121, 250, 301, 400},
      {251, 350, 401, 500}
  };

  for (int i = 0; i < 6; i++)
    if (pm >= t[i].cl && pm <= t[i].ch)
      return ((t[i].ih - t[i].il) * (pm - t[i].cl) /
              (t[i].ch - t[i].cl)) +
             t[i].il;

  return 500;
}

// =================== ISR ===================
void IRAM_ATTR pwmISR() {
  unsigned long now = micros();
  bool s = digitalRead(PWM_PIN);
  unsigned long dt = now - lastMicros;
  lastMicros = now;

  if (s)
    tl = dt;
  else {
    th = dt;
    haveNew = true;
  }
}

// =================== WEB HANDLERS ===================
void handleReadings() {
  String json = "{";
  json += "\"co2\":" + String(co2, 0) + ",";
  json += "\"aqi\":" + String(AQI) + ",";
  json += "\"pm25\":" + String(pm25, 1) + ",";
  json += "\"temperature\":" + String(temperature, 1) + ",";
  json += "\"humidity\":" + String(humidity, 1) + ",";
  json += "\"uptime\":" + String(millis() / 1000) + ",";
  json += "\"ip\":\"" + WiFi.softAPIP().toString() + "\",";
  json += "\"status\":\"" + String(AQI <= 50 ? "Good" : AQI <= 100 ? "Moderate" : AQI <= 150 ? "Unhealthy for Sensitive Groups" : AQI <= 200 ? "Unhealthy" : AQI <= 300 ? "Very Unhealthy" : "Hazardous") + "\"";
  json += "}";

  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", json);
}

// Serves the original dashboard, adding a "Calibrate SCD40" button to the sidebar
// without needing any change to webpage.h
void handleRoot() {
  const char* marker = strstr(INDEX_HTML, "</nav>");
  if (!marker) {
    server.send_P(200, "text/html", INDEX_HTML);
    return;
  }
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(INDEX_HTML, marker - INDEX_HTML);
  server.sendContent(NAV_CAL_BUTTON);
  server.sendContent(marker);
  server.sendContent("");
}

void handleCalibratePage() {
  server.send_P(200, "text/html", CALIBRATE_HTML);
}

// POST /api/calibrate?ref=420
void handleCalibrate() {
  server.sendHeader("Access-Control-Allow-Origin", "*");

  int ref = server.hasArg("ref") ? server.arg("ref").toInt() : 420;
  if (ref < 400 || ref > 2000) {
    server.send(400, "application/json",
                "{\"ok\":false,\"error\":\"Reference must be 400-2000 ppm\"}");
    return;
  }

  uint16_t frcCorrection = 0;
  uint16_t error = scd4x.stopPeriodicMeasurement();
  delay(500);

  if (!error) {
    error = scd4x.performForcedRecalibration((uint16_t)ref, frcCorrection);
  }

  uint16_t startError = scd4x.startPeriodicMeasurement();   // always resume measuring

  if (error || frcCorrection == 0xFFFF) {
    Serial.printf("Calibration FAILED (err=%u, frc=0x%04X)\n", error, frcCorrection);
    server.send(500, "application/json",
                "{\"ok\":false,\"error\":\"Sensor rejected calibration. Make sure it ran for 3+ minutes first, then retry.\"}");
    return;
  }

  int correction = (int)frcCorrection - 0x8000;
  Serial.printf("Calibration OK. Reference=%d ppm, correction=%d ppm%s\n",
                ref, correction, startError ? " (restart error!)" : "");

  String json = "{\"ok\":true,\"correction\":" + String(correction) + "}";
  server.send(200, "application/json", json);
}

void setupWiFi() {
 // WiFi.disconnect(true);          // make sure no station mode / saved network is used
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(ap_IP, ap_gateway, ap_subnet);

  bool ok = (strlen(AP_PASSWORD) >= 8) ? WiFi.softAP(AP_SSID, AP_PASSWORD)
                                       : WiFi.softAP(AP_SSID);

  if (ok) {
    Serial.print("Access Point started: ");
    Serial.println(AP_SSID);
    Serial.print("Open http://");
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println("Failed to start Access Point!");
  }

  server.on("/", HTTP_GET, handleRoot);
  server.on("/calibrate", HTTP_GET, handleCalibratePage);
  server.on("/api/readings", HTTP_GET, handleReadings);
  server.on("/api/calibrate", HTTP_POST, handleCalibrate);
  server.begin();
}

// =================== DRAW ===================
void drawRowFrame(int i) {
  int y = i * ROW_H;
  uint16_t bg = (i % 2 == 0) ? BG : ROW_BG;
  tft.fillRect(0, y, SCR_W, ROW_H, bg);
  if (i > 0) tft.drawFastHLine(0, y, SCR_W, BORDER);
}

void drawLabel(int i) {
  int y = i * ROW_H;
  uint16_t bg = (i % 2 == 0) ? BG : ROW_BG;

  bool warn = (rows[i].warnThreshold >= 0) && (rows[i].value >= rows[i].warnThreshold);
  uint16_t labelColor = warn ? WARN_CLR : GREEN_HI;

  tft.fillRect(0, y, VALUE_X_START, ROW_H, bg);
  if (i > 0) tft.drawFastHLine(0, y, SCR_W, BORDER);

  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(labelColor, bg);
  tft.setFreeFont(&FreeSansBold12pt7b);
  tft.drawString(rows[i].label, 14, y + ROW_H / 2 - 12);
}

void updateRowValue(int i) {
  int y = i * ROW_H;
  uint16_t bg = (i % 2 == 0) ? BG : ROW_BG;

  drawLabel(i);

  tft.fillRect(VALUE_X_START, y, SCR_W - VALUE_X_START, ROW_H, bg);

  char buf[12];
  dtostrf(rows[i].value, 0, rows[i].decimals, buf);

  bool warn = (rows[i].warnThreshold >= 0) && (rows[i].value >= rows[i].warnThreshold);
  uint16_t valueColor = warn ? WARN_CLR : TXT_MAIN;

  tft.setTextDatum(MR_DATUM);
  tft.setTextColor(valueColor, bg);
  tft.setFreeFont(&FreeSansBold24pt7b);
  int unitW = strlen(rows[i].unit) > 0 ? 50 : 20;
  tft.drawString(buf, SCR_W - unitW - 10 + rows[i].xOffset, y + ROW_H / 2);

  if (strlen(rows[i].unit) > 0) {
    tft.setTextDatum(MR_DATUM);
    tft.setTextColor(GREEN_HI, bg);
    tft.setFreeFont(&FreeSansBold9pt7b);
    tft.drawString(rows[i].unit, SCR_W - 10, y + ROW_H / 2 + 10);
  }
}

// =================== PUBLIC UPDATE FUNCTION ===================
void updateAllValues(float co2, float aqi, float temp, float humidity) {
  float newVals[4] = { co2, aqi, temp, humidity };
  for (int i = 0; i < 4; i++) {
    if (rows[i].value != newVals[i]) {
      rows[i].value = newVals[i];
      updateRowValue(i);
    }
  }
}

// =================== SETUP / LOOP ===================
void setup() {
  Serial.begin(115200);
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);

  tft.init();
  tft.setRotation(1);
  tft.invertDisplay(false);
  tft.fillScreen(BG);

  for (int i = 0; i < 4; i++) {
    updateRowValue(i);
  }

  Wire.begin(21, 22);   // SDA, SCL

  scd4x.begin(Wire, 0x62);
  uint16_t error;

  error = scd4x.stopPeriodicMeasurement();
  delay(500);

  scd4x.setAutomaticSelfCalibrationEnabled(0); 
    uint16_t ascEnabled = 1;
  scd4x.getAutomaticSelfCalibrationEnabled(ascEnabled);
  Serial.printf("ASC enabled: %u\n", ascEnabled);  // 0 = ASC off
  // Optional check: Serial Monitor should print "ASC enabled: 0"
  

  error = scd4x.startPeriodicMeasurement();

  if (error) {
    Serial.println("SCD40 Failed!");
  } else {
    Serial.println("SCD40 Ready");
  }

  pinMode(PWM_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(PWM_PIN), pwmISR, CHANGE);
  setupWiFi();
}

void loop() {
  server.handleClient();   // AP mode: always serving

  // ----------- SCD40 -----------
  uint16_t error;
  bool dataReady = false;

  error = scd4x.getDataReadyStatus(dataReady);

  if (!error && dataReady) {

    uint16_t co2Raw;
    float temp;
    float hum;

    error = scd4x.readMeasurement(co2Raw, temp, hum);

    if (!error && co2Raw != 0) {
      co2 = co2Raw;
      temperature = temp;
      humidity = hum;
    }
  }

  // ----------- APM10 PWM -----------
  if (haveNew) {

    noInterrupts();
    unsigned long TH = th;
    unsigned long TL = tl;
    haveNew = false;
    interrupts();

    if (TH && TL) {

      float newPm25 = 1000.0 * (TH / 1000.0) / ((TH + TL) / 1000.0);
      int newAQI = pm25_to_aqi(newPm25);

      if (newAQI != 500) {
        pm25 = newPm25;
        AQI = newAQI;
      } else {
        Serial.println("Rejected bad reading (AQI=500), keeping last good value");
      }

      updateAllValues(co2, AQI, temperature, humidity);

      Serial.printf(
        "CO2: %.0f  AQI: %d  PM2.5: %.1f  Temp: %.1f  Hum: %.1f\n",
        co2, AQI, pm25, temperature, humidity
      );
    }
  }

  delay(50);
}