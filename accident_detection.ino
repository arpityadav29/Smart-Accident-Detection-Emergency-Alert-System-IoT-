/*
 * Smart Accident Detection & Emergency Alert System
 * Hardware: ESP8266, MPU6050 (Accelerometer/Gyroscope), Neo-6M GPS Module
 * Description: Detects sudden impact/crash using MPU6050 data, fetches
 * current GPS location, and sends an emergency alert (via WiFi/HTTP or SMS
 * gateway) with real-time location to a predefined contact/server.
 */

#include <Wire.h>
#include <MPU6050.h>
#include <TinyGPS++.h>
#include <SoftwareSerial.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

// ---------- WiFi Credentials ----------
const char* ssid     = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// ---------- Server / Alert Endpoint ----------
const char* serverUrl = "http://your-server.com/emergency-alert";

// ---------- GPS Setup ----------
static const int RXPin = D3, TXPin = D4;
static const uint32_t GPSBaud = 9600;
TinyGPSPlus gps;
SoftwareSerial gpsSerial(RXPin, TXPin);

// ---------- MPU6050 Setup ----------
MPU6050 mpu;
int16_t ax, ay, az, gx, gy, gz;

// ---------- Threshold for Crash Detection ----------
const float IMPACT_THRESHOLD_G = 3.0;   // in g-force
const float ACCEL_SCALE = 16384.0;      // LSB/g for +-2g range

bool alertSent = false;

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(GPSBaud);
  Wire.begin();

  mpu.initialize();
  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection failed!");
  }

  connectWiFi();
  Serial.println("System Ready: Monitoring for impact...");
}

void loop() {
  // Read accelerometer + gyro data
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  float accelMagnitude = calculateAccelMagnitude(ax, ay, az);

  // Feed GPS data continuously
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  if (accelMagnitude > IMPACT_THRESHOLD_G && !alertSent) {
    Serial.println("Impact detected! Preparing emergency alert...");
    delay(500); // small debounce to confirm real impact
    sendEmergencyAlert();
    alertSent = true;
  }

  delay(100);
}

float calculateAccelMagnitude(int16_t ax, int16_t ay, int16_t az) {
  float axg = ax / ACCEL_SCALE;
  float ayg = ay / ACCEL_SCALE;
  float azg = az / ACCEL_SCALE;
  return sqrt(axg * axg + ayg * ayg + azg * azg);
}

void connectWiFi() {
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected. IP: " + WiFi.localIP().toString());
}

void sendEmergencyAlert() {
  double latitude = gps.location.isValid() ? gps.location.lat() : 0.0;
  double longitude = gps.location.isValid() ? gps.location.lng() : 0.0;

  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    String payload = "{\"event\":\"crash_detected\",\"lat\":" + String(latitude, 6) +
                      ",\"lng\":" + String(longitude, 6) + "}";

    http.begin(client, serverUrl);
    http.addHeader("Content-Type", "application/json");
    int httpResponseCode = http.POST(payload);

    Serial.println("Alert sent. Response code: " + String(httpResponseCode));
    http.end();
  } else {
    Serial.println("WiFi not connected. Alert not sent.");
  }
}
