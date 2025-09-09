# Driver Display – Nextion UART Interface

Bu proje, araç sürücüsü ekranında aracın anlık verilerini göstermek için geliştirilmiştir.  
VCU’dan alınan veriler **UART** üzerinden **Nextion ekranına** gönderilmekte ve sürücüye görsel arayüz sunulmaktadır.

---

## Özellikler

- UART haberleşmesi ile Nextion ekran kontrolü  
- Anlık değerlerin gösterimi:  
- Araç hızı  
- Batarya voltajı & akımı  
- Sıcaklık değerleri  
- SOC (State of Charge)  
- Uyarı ve hata durumlarında görsel/alarm bildirimi  
- Çoklu ekran sayfası desteği (ör: ana ekran, hata ekranı, enerji ekranı)  

---

## Kullanılan Teknolojiler

- **Dil:** C / Embedded C  
- **MCU:** STM32 tabanlı araç kontrol sistemi kartı  
- **Ekran:** Nextion HMI ekran  
- **Haberleşme:** UART seri haberleşme  

---

##  Kurulum

1. **STM32CubeIDE / Keil** üzerinden projeyi açın.  
2. UART haberleşme pinlerini (TX/RX) donanıma göre ayarlayın.  
3. Baud rate: **9600 / 115200** (Nextion konfigürasyonuna göre).  
4. **Nextion Editor** üzerinden `.HMI` dosyasını ekrana yükleyin.  
5. Projeyi derleyip kart üzerine yükleyin.  

---

## Kullanım

- VCU verileri periyodik olarak `display_update()` fonksiyonuna gönderilir.  
- Fonksiyon verileri Nextion ekranına uygun komutlarla yollar.  
- Ekranda hız, batarya durumu ve uyarılar anlık görüntülenir.  

