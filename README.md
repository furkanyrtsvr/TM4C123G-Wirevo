# TM4C123G

Texas Instruments **Tiva C TM4C123G LaunchPad (EK-TM4C123GXL)** için Windows kurulum aracı, CCS örnekleri ve UART seri port uygulaması.

## Tiva Setup

![Tiva Setup 3.4 koyu tema](01TivaSetup/source/assets/TivaSetup-Dark.jpg)

[Kurulum ve kullanım](01TivaSetup/README.md) · [Tiva Setup 3.4 indir](https://github.com/furkanyrtsvr/TM4C123G/releases/tag/tivasetup-v3.4.0)

## LaunchPad örnekleri

| CCS projesi | Ne yapar? | Wirevo |
| --- | --- | --- |
| [LCD’de kayan yazı](examples/01-lcd-scroll/) | 16×2 LCD’yi 4 bit modda sürer, ad ve örnek öğrenci numarasını gösterir ve yazıyı sola kaydırır. | [JSON](docs/wirevo/01-lcd-scroll.json) |
| [Ayarlanabilir LED hızı](examples/02-led-blink-control/) | Kırmızı LED’in 500 ms ile başlayan yanma ve sönme sürelerini SW1 ve SW2 ile 100–2000 ms arasında ayarlar. | [JSON](docs/wirevo/02-led-blink-control.json) |
| [LCD’de LED süre göstergesi](examples/03-led-timing-display/) | LED evresinde geçen süreyi ve ayarlanan yanma veya sönme süresini LCD’de gösterir. | [JSON](docs/wirevo/03-led-timing-display.json) |
| [Dijital saat](examples/04-digital-clock/) | Timer0A kesmesiyle 24 saatlik saat tutar. Saat, dakika ve saniye kartın butonlarıyla ayarlanır. | [JSON](docs/wirevo/04-digital-clock.json) |
| [UART kontrollü saat](examples/05-uart-clock/) | Bilgisayardan gelen saat ve metni LCD’de gösterir. SW2, o anki saati UART üzerinden gönderir. | [JSON](docs/wirevo/05-uart-clock.json) |
| [LM35DZ sıcaklık monitörü](examples/06-temperature-monitor/) | Dahili sensör ve LM35DZ sıcaklıklarını LCD’de gösterir, harici sıcaklığı UART üzerinden gönderir. | [JSON](docs/wirevo/06-temperature-monitor.json) |
| [LM35DZ ile PWM fan kontrolü](examples/07-lm35dz-pwm-fan/) | Fanı LM35DZ sıcaklığına göre sürer ve PWM duty oranını LCD’de gösterir. | [JSON](docs/wirevo/07-lm35dz-pwm-fan.json) |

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

CCS projeleri Debug yapılandırmasında derlendi ve bağlandı. Dijital saat projesinde TivaWare kesme makroları derleyici uyarısı üretiyor.

## UART seri port uygulaması

[SharpDevelop çözümünü](tools/serial-monitor/seriport.sln) aç, LaunchPad’in **Stellaris Virtual Serial Port** numarasını seç ve portu **9600 baud, 8N1** ile aç. Saat komutu **#HH:MM:SS**, LCD metni ise yıldız işaretiyle başlayıp satır sonuyla biter. Saat projesinde SW2’ye basınca **GELENVERİ** alanına saat düşer. Sıcaklık projesi aynı alana saniyede bir sıcaklık değeri gönderir.

| UART kontrollü saat | Sıcaklık verisi |
| --- | --- |
| ![Seri port saat arayüzü](docs/images/serial-clock.jpg) | ![Seri port sıcaklık arayüzü](docs/images/serial-temperature.jpg) |

Sıcaklık ekranı NTC takılı kartın canlı UART çıktısını gösterir. Saat ekranı örnek verilerle çalıştırılan arayüz demosudur.

## Wirevo simülasyonları

[Wirevo](https://www.technofray.space/wirevo/) üzerinde TM4C123G LaunchPad ve 16×2 LCD ile çekilen çalışma kareleri. Dijital saat, UART saati ve sıcaklık devreleri Wirevo 0.116.0 ile çalıştırıldı. UART saati için Wirevo projesinde TivaWare’ın GPIO kilidi açma işlevine eşdeğer bir uyumluluk başlığı bulunur.

Projelerin JSON dosyaları [LaunchPad örnekleri](#launchpad-örnekleri) tablosunda. İlgili dosyayı indirip Wirevo’da **Dosya → Proje aç** ile yükle. Standart sıcaklık monitörü için 0.116.0, ayrı fan projesi için 5 V fan bileşenini içeren web sürümü 0.114.2 kullanıldı. LED hızı devresi kartın üzerindeki LED ve butonları kullanır. Aynı adlı **5V** ve **GND** etiketleri ortak elektriksel hattı gösterir. LCD kontrastını **VR1**, arka aydınlatma akımını seri **R1** belirler.

### LCD’de kayan yazı

![Wirevo üzerinde 16×2 LCD’de sağdan sola kayan yazı](docs/images/01-lcd-scroll-wirevo.png)

### LCD’de LED süre göstergesi

![Wirevo üzerinde LED süresini gösteren LCD](docs/images/03-led-timing-display-wirevo.png)

### Dijital saat

![Wirevo üzerinde çalışan LCD saat](docs/images/04-digital-clock-wirevo.png)

### UART kontrollü saat

![UART ile gönderilen saat ve mesajı gösteren Wirevo simülasyonu](docs/images/05-uart-clock-wirevo.png)

### LM35DZ sıcaklık monitörü

LCD’nin üst satırında saat ve işlemcinin dahili sıcaklığı, alt satırında UART mesajı ve LM35DZ sıcaklığı görünür.

![UART saati, mesaj ve iki sıcaklık ölçümü](docs/images/06-temperature-monitor-wirevo.png)

### LM35DZ ile PWM fan kontrolü

UART’tan gönderilen saat üst solda, fan duty değeri üst sağda, mesaj alt solda ve LM35DZ sıcaklığı alt sağda görünür. Wirevo dosyasında LM35 başlangıçta **40 °C**’ye ayarlıdır ve LCD **FAN 30%** gösterir.

| LM35DZ sıcaklığı | PWM duty |
| --- | ---: |
| 30 °C altı | %0 |
| 30–34,9 °C | %15 |
| 35–39,9 °C | %20 |
| 40–44,9 °C | %30 |
| 45–49,9 °C | %45 |
| 50–54,9 °C | %60 |
| 55–59,9 °C | %75 |
| 60 °C ve üzeri | %90 |

CCS örneği **PF1 / M1PWM5** üzerinden 1 kHz donanım PWM üretir. Wirevo 0.114.2 projesi, aynı fan eğrisini PF1’de 100 Hz yazılımsal PWM ile uygular.

| Fan sürücüsü | Bağlantı |
| --- | --- |
| Wirevo DC fan 5 V | Artı uç **5 V**, eksi uç **Q1 drain** |
| Q1 N kanallı MOSFET | Source **GND**, gate **100 Ω** üzerinden **PF1** |
| Gate pull-down | Gate ile ortak GND arasına **10 kΩ** |

Gate seri direnci geçiş akımını sınırlar. Pull-down, PF1 boştayken MOSFET’i kapalı tutar. [MOSFET ile fan sürme uygulama notu](https://www.analog.com/en/resources/technical-articles/using-ds1050-programmable-pwms-to-control-a-dc-motor-and-an-lcd-led-backlight.html)

![40 °C ölçümünde FAN 30% gösteren LCD, 5 V fan ve MOSFET sürücüsü](docs/images/07-lm35dz-pwm-fan-wirevo.png)
