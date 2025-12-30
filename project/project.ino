#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <TFT_eSPI.h> 
#include "background.h"

// --- Wi-Fi Bilgileri ---
const char* ssid = "sudo";
const char* password = "Ashika@@00";

// --- Konum Ayarları (MUŞ) ---
float latitude = 38.74;  
float longitude = 41.49; 

TFT_eSPI tft = TFT_eSPI(); 

unsigned long lastTime = 0;
unsigned long timerDelay = 600000; 

// --- RENK SEÇİMİ: NEON SARI ---
// Mavi arka plan üzerinde en iyi okunan renk budur.
#define MY_COLOR 0xFFE0  // Parlak Sarı

void setup() {
  Serial.begin(115200);

  // Ekran Işığını Aç (Garantili)
  pinMode(27, OUTPUT);
  digitalWrite(27, HIGH); 

  tft.init();
  tft.setRotation(1); 
  tft.setSwapBytes(true); 

  // Açılış
  tft.pushImage(0, 0, 480, 320, background_img);
  tft.setTextColor(MY_COLOR); 
  
  // Açılış yazısı
  drawBoldText("Wifi Baglaniyor...", 240, 150, 4);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  
  getWeatherData();
}

void loop() {
  if ((millis() - lastTime) > timerDelay) {
    getWeatherData();
    lastTime = millis();
  }
}

void getWeatherData() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "http://api.open-meteo.com/v1/forecast?latitude=" + String(latitude) + "&longitude=" + String(longitude) + "&current_weather=true";
    http.begin(url);
    int httpResponseCode = http.GET();

    if (httpResponseCode > 0) {
      String payload = http.getString();
      DynamicJsonDocument doc(1024);
      deserializeJson(doc, payload);

      float temp = doc["current_weather"]["temperature"];
      float windspeed = doc["current_weather"]["windspeed"];
      int weathercode = doc["current_weather"]["weathercode"];

      drawInfo(temp, windspeed, weathercode);
    }
    http.end();
  }
}

// --- SÜPER KALIN YAZI FONKSİYONU ---
// Yazıyı 4 kez hafif kaydırarak basar, böylece font kalınlaşır
void drawBoldText(String text, int x, int y, int font) {
  tft.drawCentreString(text, x, y, font);         
  tft.drawCentreString(text, x+1, y, font);       
  tft.drawCentreString(text, x, y+1, font);       
  tft.drawCentreString(text, x+1, y+1, font);     
}

// --- TASARIM ---
void drawInfo(float temp, float wind, int wCode) {
  // 1. Ekranı temizle
  tft.pushImage(0, 0, 480, 320, background_img);
  tft.setTextColor(MY_COLOR); 

  // 2. Çerçeve (3 katmanlı kalın çizim)
  tft.drawRect(70, 50, 340, 220, MY_COLOR); 
  tft.drawRect(71, 51, 338, 218, MY_COLOR); 
  tft.drawRect(72, 52, 336, 216, MY_COLOR); 
  
  // --- Başlık ---
  tft.setTextSize(2); 
  drawBoldText("MUS HAVA DURUMU", 240, 70, 2);
  
  // --- Çizgi (Kalın) ---
  tft.fillRect(100, 100, 280, 3, MY_COLOR); 

  tft.setTextSize(1); // Boyutu normale döndür

  // --- Sıcaklık ---
  String tempStr = "Sicaklik: " + String(temp, 1) + " C";
  drawBoldText(tempStr, 240, 130, 4); 

  // --- Rüzgar ---
  String windStr = "Ruzgar: " + String(wind, 1) + " km/s";
  drawBoldText(windStr, 240, 170, 4); 

  // --- Durum ---
  String durum = "";
  if(wCode == 0) durum = "Acik";
  else if(wCode >= 1 && wCode <= 3) durum = "Parcali Bulutlu";
  else if(wCode >= 45 && wCode <= 48) durum = "Sisli";
  else if(wCode >= 51 && wCode <= 67) durum = "Yagmurlu";
  else if(wCode >= 71 && wCode <= 77) durum = "Kar Yagisi";
  else if(wCode >= 80 && wCode <= 99) durum = "Saganak/Firtina";

  tft.setTextSize(2); 
  String durumStr = "Durum: " + durum;
  drawBoldText(durumStr, 240, 220, 2); 
}