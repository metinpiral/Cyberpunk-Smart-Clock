#include <WiFi.h>
#include "time.h"
#include <SPI.h>
#include <TFT_eSPI.h>
// background.h dosyasının proje klasöründe ve doğru formatta olduğundan emin ol
#include "background.h" 

// --- AĞ BİLGİLERİ ---
const char* ssid     = "sudo";      // BURAYI DEGISTIR
const char* password = "Ashika@@00";  // BURAYI DEGISTIR

// --- SAAT AYARLARI ---
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 10800; // UTC+3
const int   daylightOffset_sec = 0;

// Gün İsimleri
const char* gunler[] = {"Pazar", "Pazartesi", "Sali", "Carsamba", "Persembe", "Cuma", "Cumartesi"};

TFT_eSPI tft = TFT_eSPI();

// SAAT İÇİN SPRITE'LAR
TFT_eSprite sprH1 = TFT_eSprite(&tft);
TFT_eSprite sprH2 = TFT_eSprite(&tft);
TFT_eSprite sprM1 = TFT_eSprite(&tft);
TFT_eSprite sprM2 = TFT_eSprite(&tft);
TFT_eSprite sprS1 = TFT_eSprite(&tft);
TFT_eSprite sprS2 = TFT_eSprite(&tft);

// Tarih için Sprite (Daha performanslı olması için global yapıyoruz)
TFT_eSprite sprDate = TFT_eSprite(&tft);

// Değişkenler
int oldH1 = -1, oldH2 = -1;
int oldM1 = -1, oldM2 = -1;
int oldS1 = -1, oldS2 = -1;
int oldDay = -1;

// --- GÖRSEL AYARLAR ---
#define TIME_FONT 7   // Dijital Saat Fontu
#define DATE_FONT 4   // Tarih Fontu
#define DAY_FONT  4   // Gün Fontu (Büyük)

#define DIGIT_W   32  
#define DIGIT_H   50  
#define SCREEN_W  320 
#define SCREEN_H  240 

// Saatin dikey konumu
#define CLOCK_Y   80 

// Prototipler
void drawBgToSprite(TFT_eSprite* spr, int globalX, int globalY, int w, int h);
void drawColons();
void configSprite(TFT_eSprite* spr);
void updateTimeDisplay(struct tm timeinfo);
void updateDate(struct tm timeinfo);

void setup() {
  Serial.begin(115200);

  tft.init();
  tft.setRotation(1);
  tft.setSwapBytes(true); 

  // 1. Ana arka planı çiz
  tft.pushImage(0, 0, SCREEN_W, SCREEN_H, cyberpunk_bg);

  pinMode(21, OUTPUT);
  digitalWrite(21, HIGH); 

  // WiFi Mesajı
  tft.setTextColor(TFT_WHITE, TFT_TRANSPARENT); 
  tft.setTextDatum(MC_DATUM);
  tft.setTextFont(2);
  tft.drawString("Sudo System...", 160, 140);

  WiFi.begin(ssid, password);
  int retry = 0;
  while (WiFi.status() != WL_CONNECTED && retry < 20) {
    delay(500);
    retry++;
  }

  // Bağlantı sonrası ekranı temizle (Resmi tekrar basarak)
  tft.pushImage(0, 0, SCREEN_W, SCREEN_H, cyberpunk_bg);

  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  
  // Sprite'ları başlat
  sprH1.createSprite(DIGIT_W, DIGIT_H);
  sprH2.createSprite(DIGIT_W, DIGIT_H);
  sprM1.createSprite(DIGIT_W, DIGIT_H);
  sprM2.createSprite(DIGIT_W, DIGIT_H);
  sprS1.createSprite(DIGIT_W, DIGIT_H);
  sprS2.createSprite(DIGIT_W, DIGIT_H);
  
  // Tarih sprite'ını bir kere oluşturuyoruz (Heap hafızayı korur)
  sprDate.createSprite(320, 60);

  // Sprite ayarları
  configSprite(&sprH1); configSprite(&sprH2);
  configSprite(&sprM1); configSprite(&sprM2);
  configSprite(&sprS1); configSprite(&sprS2);
  
  // Tarih sprite ayarı
  sprDate.setSwapBytes(true);
  sprDate.setTextColor(TFT_WHITE, TFT_TRANSPARENT);

  drawColons();
}

void configSprite(TFT_eSprite* spr) {
  spr->setSwapBytes(true);
  // TFT_TRANSPARENT: Yazının arkasına renk basma demektir, ama alttaki resmi görmesi için resmin sprite'a kopyalanmış olması gerekir.
  spr->setTextColor(TFT_WHITE, TFT_TRANSPARENT);
  spr->setTextFont(TIME_FONT);
  spr->setTextDatum(TL_DATUM);
}

void loop() {
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    updateTimeDisplay(timeinfo);
  }
  delay(30);
}

// --- KRİTİK FONKSİYON: Arka Planı Sprite'ın İçine Kopyalar ---
// Bu fonksiyon "Siyah Kutu" sorununu çözen anahtardır.
void drawBgToSprite(TFT_eSprite* spr, int globalX, int globalY, int w, int h) {
    // Performans için dinamik bellek yerine stack kullanıyoruz (küçük alanlar için)
    // Eğer w çok büyükse heap kullanmak gerekebilir ama 32px için bu çok hızlıdır.
    uint16_t lineBuffer[w]; 
    
    // Satır satır resmi kopyala
    for (int y = 0; y < h; y++) {
        // Resmin ana dizisindeki başlangıç noktası
        int sourceIndexStart = (globalY + y) * SCREEN_W + globalX;
        
        for (int x = 0; x < w; x++) {
            // PROGMEM'den pikseli oku ve buffer'a at
            lineBuffer[x] = pgm_read_word(&cyberpunk_bg[sourceIndexStart + x]);
        }
        // O satırı sprite'ın içine bas
        spr->pushImage(0, y, w, 1, lineBuffer);
    }
}

// Rakamları kaydırma efektiyle ve ŞEFFAF arka planla çizer
void drawRollingDigit(TFT_eSprite* spr, int x, int y, int newVal, int oldVal) {
  spr->setTextColor(TFT_WHITE, TFT_TRANSPARENT);
  
  // Değer değişmediyse sadece sabit bas (Titremeyi önler)
  if (newVal == oldVal) {
    drawBgToSprite(spr, x, y, DIGIT_W, DIGIT_H); // 1. Önce arka resmi Sprite'a boya
    spr->drawString(String(newVal), 2, 0);       // 2. Üstüne yazıyı yaz (Transparent modda)
    spr->pushSprite(x, y);                       // 3. Ekrana bas
    return;
  }

  // Değer değişiyorsa kayma efekti
  int steps = 5;
  for (int i = 0; i <= steps; i++) {
    int offset = (DIGIT_H * i) / steps;
    
    // Her animasyon karesinde önce arka plan resmini sprite'a koyuyoruz
    // Bu işlem siyahlığı yok eder.
    drawBgToSprite(spr, x, y, DIGIT_W, DIGIT_H);
    
    // Eski sayı yukarı kayıyor
    spr->drawString(String(oldVal), 2, 0 - offset);
    // Yeni sayı alttan geliyor
    spr->drawString(String(newVal), 2, 0 + DIGIT_H - offset);
    
    spr->pushSprite(x, y);
    // Animasyon hızı
    // delay(10); // Gerekirse açabilirsin ama loop hızı yeterli olacaktır
  }
}

void drawColons() {
  // İki noktalar sabit olduğu için direkt ekrana basıyoruz.
  // Eğer bunların arkası siyah kalıyorsa, drawBgToSprite mantığıyla bunlar için de
  // küçük birer sprite oluşturulabilir ama genelde gerekmez.
  int startX = 48; 
  int colonY = CLOCK_Y + 15; 
  
  // 1. İki nokta
  int x1 = startX + (DIGIT_W * 2) + 6;
  tft.fillCircle(x1, colonY, 3, TFT_WHITE);
  tft.fillCircle(x1, colonY + 20, 3, TFT_WHITE);

  // 2. İki nokta
  int x2 = startX + (DIGIT_W * 4) + 22; 
  tft.fillCircle(x2, colonY, 3, TFT_WHITE);
  tft.fillCircle(x2, colonY + 20, 3, TFT_WHITE);
}

// --- TARİH VE GÜN GÜNCELLEME ---
void updateDate(struct tm timeinfo) {
    int dateY = CLOCK_Y + 70; // Y Konumu
    int w = 320;              // Tüm genişlik
    int h = 60;               // Tarih alanı yüksekliği

    // Global sprDate kullanıyoruz
    sprDate.setTextDatum(MC_DATUM); 

    // 1. ÖNCE ARKA PLANI BU SPRITE'A DÖŞE (Temizleme işlemi budur)
    drawBgToSprite(&sprDate, 0, dateY, w, h);

    // 2. YAZILARI YAZ
    char dateStr[40];
    sprintf(dateStr, "%02d.%02d.%d", timeinfo.tm_mday, timeinfo.tm_mon + 1, timeinfo.tm_year + 1900);
    const char* dayName = gunler[timeinfo.tm_wday];

    sprDate.setTextColor(TFT_WHITE, TFT_TRANSPARENT); // Şeffaf arka plan modunu garantile

    sprDate.setTextFont(DATE_FONT); 
    sprDate.drawString(dateStr, w / 2, 15);

    sprDate.setTextFont(DAY_FONT); 
    sprDate.drawString(dayName, w / 2, 42);

    // 3. EKRANA BAS
    sprDate.pushSprite(0, dateY);
}

void updateTimeDisplay(struct tm timeinfo) {
  int h = timeinfo.tm_hour; int m = timeinfo.tm_min; int s = timeinfo.tm_sec;
  
  int h1 = h / 10; int h2 = h % 10;
  int m1 = m / 10; int m2 = m % 10;
  int s1 = s / 10; int s2 = s % 10;

  int startX = 48; 
  int gap = 16; 

  drawRollingDigit(&sprH1, startX, CLOCK_Y, h1, oldH1);
  drawRollingDigit(&sprH2, startX + DIGIT_W, CLOCK_Y, h2, oldH2);
  
  drawRollingDigit(&sprM1, startX + (DIGIT_W*2) + gap, CLOCK_Y, m1, oldM1);
  drawRollingDigit(&sprM2, startX + (DIGIT_W*3) + gap, CLOCK_Y, m2, oldM2);
  
  drawRollingDigit(&sprS1, startX + (DIGIT_W*4) + (gap*2), CLOCK_Y, s1, oldS1);
  drawRollingDigit(&sprS2, startX + (DIGIT_W*5) + (gap*2), CLOCK_Y, s2, oldS2);

  oldH1 = h1; oldH2 = h2; oldM1 = m1; oldM2 = m2; oldS1 = s1; oldS2 = s2;

  if (oldDay != timeinfo.tm_mday) {
    oldDay = timeinfo.tm_mday;
    updateDate(timeinfo); 
  }
}