ESP32 Cyberpunk Akıllı Masa Saati ve Hava Durumu İstasyonu
Bu proje, ESP32 ve TFT LCD ekran kullanarak geliştirilmiş, fütüristik Cyberpunk temasına sahip akıllı bir masa saatidir. Proje iki ana modül içerir: Dinamik kayma efektli bir saat ve canlı verilerle güncellenen bir hava durumu istasyonu.

🚀 Özellikler
🕰️ Cyberpunk Saat Modülü

Gerçek Zamanlı Senkronizasyon: NTP sunucusu üzerinden hassas zaman takibi.


Rolling Digit Animasyonu: Rakamlar değişirken pürüzsüz yukarı/aşağı kayma efekti.


Şeffaf Arayüz: Gelişmiş Sprite yönetimi sayesinde arka plan resmi bozulmadan rakamlar ve tarihler şeffaf bir şekilde güncellenir.


Türkçe Tarih Desteği: Gün ve ay bilgileri Türkçe olarak görüntülenir.


☁️ Hava Durumu İstasyonu Modülü

Canlı Veri: Open-Meteo API üzerinden konum bazlı hava durumu bilgisi.


Detaylı Bilgi: Sıcaklık (°C), rüzgar hızı (km/s) ve hava durumu açıklaması (Açık, Parçalı Bulutlu, Kar Yağışlı vb.).


Neon Görsel Tasarım: Mavi arka plan üzerine neon sarı renkli, kalınlaştırılmış metinlerle yüksek okunabilirlik.



🛠️ Kullanılan Teknolojiler ve Kütüphaneler
Donanım: ESP32, TFT LCD Ekran (ILI9341 vb.)

Yazılım: Arduino IDE

Kütüphaneler:


TFT_eSPI: Ekran yönetimi ve Sprite işlemleri.


WiFi.h: İnternet bağlantısı.


ArduinoJson: Hava durumu verilerini işlemek için.


HTTPClient: API istekleri için.


time.h: Saat verisi yönetimi.


🔧 Kurulum ve Ayarlar

WiFi Bilgileri: Her iki .ino dosyasındaki ssid ve password değişkenlerini kendi ağınıza göre güncelleyin.

Konum Ayarları: Hava durumu modülündeki latitude ve longitude değerlerini kendi şehrinize göre ayarlayın (Varsayılan: Muş).

Kütüphane Kurulumu: Arduino IDE üzerinden TFT_eSPI kütüphanesini kurun ve ekran pinlerinize göre User_Setup.h dosyasını yapılandırın.

Dosyalar: background.h dosyasının proje klasöründe olduğundan emin olun.


📄 Lisans
Bu proje açık kaynaklıdır ve geliştirilmeye açıktır.



Hazırlayan: [Metin Piral]