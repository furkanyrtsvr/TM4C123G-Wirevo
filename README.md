# TM4C123G

Texas Instruments **Tiva C TM4C123G LaunchPad (EK-TM4C123GXL)** için Windows kurulum aracı, CCS örnekleri ve UART seri port uygulaması.

## Tiva Setup

![Tiva Setup 3.4 koyu tema](01TivaSetup/source/assets/TivaSetup-Dark.jpg)

[Kurulum ve kullanım](01TivaSetup/README.md) · [Tiva Setup 3.4 indir](https://github.com/furkanyrtsvr/TM4C123G/releases/tag/tivasetup-v3.4.0)

## LaunchPad örnekleri

| Proje | Ne yapar? |
| --- | --- |
| [LCD’de kayan yazı](examples/01-lcd-scroll/) | 16×2 LCD’yi 4 bit modda sürer, ad ve örnek öğrenci numarasını gösterir ve yazıyı sola kaydırır. |
| [Ayarlanabilir LED hızı](examples/02-led-blink-control/) | Kırmızı LED’in 500 ms ile başlayan yanma ve sönme sürelerini SW1 ve SW2 ile 100–2000 ms arasında ayarlar. |
| [LCD’de LED süre göstergesi](examples/03-led-timing-display/) | LED evresinde geçen süreyi ve ayarlanan yanma veya sönme süresini LCD’de gösterir. |
| [Dijital saat](examples/04-digital-clock/) | Timer0A kesmesiyle 24 saatlik saat tutar. Saat, dakika ve saniye kartın butonlarıyla ayarlanır. |
| [UART kontrollü saat](examples/05-uart-clock/) | Bilgisayardan gelen saat ve metni LCD’de gösterir. SW2, o anki saati UART üzerinden gönderir. |
| [LM35DZ sıcaklık monitörü](examples/06-temperature-monitor/) | Dahili ve harici sensörü her saniye ADC ile örnekler. İki sıcaklığı LCD’de gösterir ve LM35DZ ölçümünü UART üzerinden gönderir. |

## Derleme ve bağlantılar

1. CCS 12.8.1’de **Project → Import CCS Projects** ile [examples](examples/) dizinini seç.
2. Projeler TI ARM Compiler 20.2.7.LTS ve TivaWare 2.2.0.295 ile doğrulandı. TivaWare başka bir dizindeyse proje ayarlarındaki include yolunu ve DriverLib bağlantısını kurulum yoluna göre güncelle.
3. İstediğin projeyi seçip **Build Project** ile derle. İlgili projeyi yüklemek için LaunchPad’in DEBUG USB bağlantısını kullan.

| LCD bağlantısı | LaunchPad ve bileşenler |
| --- | --- |
| Besleme | **VCC → 5 V (VBUS)**, **GND → GND** |
| Kontrol | **RS → PB0**, **E → PB1**, **RW → GND** |
| 4 bit veri | **D4 → PB4**, **D5 → PB5**, **D6 → PB6**, **D7 → PB7** |
| Kontrast | **10 kΩ** potun dış uçları **5 V** ve **GND**. Orta uç **V0**. |
| Arka aydınlatma | **5 V → 180 Ω seri direnç → A**, **K → GND** |

Kırmızı LED **PF1**, SW1 **PF4**, SW2 **PF0**. LM35DZ’nin çıkışı **PE3/AIN0**, beslemesi **5 V (VBUS)**, toprağı LaunchPad ile ortaktır. Yazılım nominal 3,3 V ADC referansı ve sensörün 10 mV/°C ölçeğini kullanır. [LM35 veri sayfası](https://www.ti.com/lit/ds/symlink/lm35.pdf)

Altı CCS projesi Debug yapılandırmasında derlendi ve bağlandı. Dijital saat projesinde TivaWare kesme makroları derleyici uyarısı üretiyor.

## UART seri port uygulaması

[SharpDevelop çözümünü](tools/serial-monitor/seriport.sln) aç, LaunchPad’in **Stellaris Virtual Serial Port** numarasını seç ve portu **9600 baud, 8N1** ile aç. Saat komutu **#HH:MM:SS**, LCD metni ise yıldız işaretiyle başlayıp satır sonuyla biter. Saat projesinde SW2’ye basınca **GELENVERİ** alanına saat düşer. Sıcaklık projesi aynı alana saniyede bir sıcaklık değeri gönderir.

| UART kontrollü saat | Sıcaklık verisi |
| --- | --- |
| ![Seri port saat arayüzü](docs/images/serial-clock.jpg) | ![Seri port sıcaklık arayüzü](docs/images/serial-temperature.jpg) |

Sıcaklık ekranı NTC takılı kartın canlı UART çıktısını gösterir. Saat ekranı örnek verilerle çalıştırılan arayüz demosudur.

## Wirevo simülasyonları

[Wirevo](https://www.technofray.space/wirevo/) üzerinde TM4C123G LaunchPad ve 16×2 LCD ile çekilen çalışma kareleri. Dijital saat, UART saati ve sıcaklık devreleri Wirevo 0.116.0 ile çalıştırıldı. UART saati için Wirevo projesinde TivaWare’ın GPIO kilidi açma işlevine eşdeğer bir uyumluluk başlığı bulunur.

Devreyi düzenlemek için ilgili JSON dosyasını indirip Wirevo’da **Dosya → Proje aç** ile yükle. Aynı adlı **5V** ve **GND** etiketleri ortak elektriksel hattı gösterir. LCD kontrastını **VR1**, arka aydınlatma akımını seri **R1** belirler.

### LCD’de kayan yazı

[Wirevo devre dosyası](docs/wirevo/01-lcd-scroll.json)

![Wirevo üzerinde 16×2 LCD’de sağdan sola kayan yazı](docs/images/01-lcd-scroll-wirevo.png)

### LCD’de LED süre göstergesi

[Wirevo devre dosyası](docs/wirevo/03-led-timing-display.json)

![Wirevo üzerinde LED süresini gösteren LCD](docs/images/03-led-timing-display-wirevo.png)

### Dijital saat

[Wirevo devre dosyası](docs/wirevo/04-digital-clock.json)

![Wirevo üzerinde çalışan LCD saat](docs/images/04-digital-clock-wirevo.png)

### UART kontrollü saat

[Wirevo devre dosyası](docs/wirevo/05-uart-clock.json)

![UART ile gönderilen saat ve mesajı gösteren Wirevo simülasyonu](docs/images/05-uart-clock-wirevo.png)

### LM35DZ sıcaklık monitörü

[Wirevo devre dosyası](docs/wirevo/06-temperature-monitor.json)

UART'tan gönderilen saat üst solda ilerler. Üst sağda işlemcinin dahili sıcaklığı, alt solda UART mesajı, alt sağda LM35DZ sıcaklığı gösterilir. Görselde LM35 modeli 24 °C’ye ayarlıdır.

![Wirevo üzerinde UART saati, mesaj, dahili sıcaklık ve LM35DZ ölçümü](docs/images/06-temperature-monitor-wirevo.png)
