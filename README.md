# ACM Fortune Teller 🎲

Arduino Uno ile geliştirilmiş küçük bir festival projesidir: butona basıldığında 16x2 LCD ekranda rastgele **Türkçe + İngilizce fal** gösterir.

![LCD önizleme](images/lcd-preview.svg)

## Özellikler

- **29 Türkçe + 29 İngilizce** fal bulunur; iki dil aynı indeksten gösterilir.
- Butonla tetikleme ve 1 saniyelik `Loading... / fortune.exe` ekranı vardır.
- Türkçe fal 5 saniye, İngilizce fal 5 saniye gösterilir.
- Fallar HD44780 LCD'de görünecek şekilde ASCII karakterlerle ve en fazla 32 karakter olacak biçimde hazırlanmıştır.
- Fallar **PROGMEM** ile flash'ta tutulur; Uno'nun 2 KB SRAM'i korunur.
- Fal listesi, süreler ve LCD adresi kolayca değiştirilebilir.

## Malzemeler

| Malzeme | Adet | Not |
|---|---:|---|
| Arduino Uno (veya uyumlu) | 1 | ATmega328P |
| 16x2 I2C LCD | 1 | PCF8574 backpack, genelde `0x27` |
| Push buton | 1 | Anlık (momentary) |
| 10 kΩ direnç | 1 | Buton için pull-down |
| Jumper kablo | ~8 | Dişi-dişi / uygun olan |
| Breadboard | 1 | İsteğe bağlı |

## Bağlantılar

| LCD pini | Arduino Uno |
|---|---|
| `GND` | `GND` |
| `VCC` | `5V` |
| `SDA` | `A4` |
| `SCL` | `A5` |

| Buton | Bağlantı |
|---|---|
| 1. bacak | `5V` |
| 2. bacak | `D2` |
| `D2` | 10 kΩ üzerinden `GND` |

> Buton basılı değilken `D2 = LOW`, basılıyken `HIGH` okunur. Kod bu kablolamaya göre yazılmıştır; `INPUT_PULLUP` kullanacaksanız buton mantığını ters çevirmeniz gerekir.

Ayrıntılı açıklama için [docs/wiring.md](docs/wiring.md) dosyasına bakabilirsiniz.

![Bağlantı şeması](docs/wiring.svg)

## Kurulum

1. [Arduino IDE](https://www.arduino.cc/en/software)'yi kurun.
2. **Library Manager**'dan `LiquidCrystal I2C` kütüphanesini kurun (Frank de Brabander).
3. `arduino/fortune/fortune.ino` dosyasını açın.
4. Board olarak **Arduino Uno** ve doğru portu seçin.
5. **Upload** edin.

Kütüphane veya çekirdek sürümü:

```text
Arduino AVR Boards 1.8.8
LiquidCrystal I2C 1.1.2
```

## Kullanım

1. Arduino'yu USB ile bağlayın.
2. Ekranda `ACM FORTUNE / Click Button :)` yazısı görünecektir.
3. Butona basın.
4. `Loading... / fortune.exe`, Türkçe fal ve İngilizce fal ekranlarını sırasıyla izleyin.

## Nasıl Çalışır?

- `setup()` LCD'yi başlatır, butonu giriş yapar ve `A0` üzerindeki analog gürültüyle rastgelelik tohumunu atar.
- `loop()` butonda `LOW → HIGH` geçişini yakalar (debounce için 50 ms bekler).
- `showRandomFortune()` rastgele bir indeks seçer, önce Türkçe sonra İngilizce falı gösterir.
- `showText()` 32 karaktere kadar metni 16x2 ekrana iki satır olarak yazar; fazlası zaten veri tarafında engellenmiştir.
- Metinler `PROGMEM` ile flash'ta tutulur ve `pgm_read_byte()` ile okunur.

Referans derleme sonucu (Arduino Uno, `arduino:avr` 1.8.8):

```text
Flash: 6366 bayt (%19)
SRAM :   314 bayt (%15)
```

## Fal Verisi

| Dosya | İçerik |
|---|---|
| [`data/fortunes.csv`](data/fortunes.csv) | Koddaki 29 Türkçe/İngilizce çift; `fal_tr`, LCD için ASCII `fal_tr_lcd`, `fal_en` |
| [`data/fortunes_full.csv`](data/fortunes_full.csv) | 59 falden oluşan tam içerik havuzu (Türkçe + İngilizce) |

CSV dosyaları UTF-8 (BOM'lu) olarak kaydedilmiştir; Excel'de Türkçe karakterler bozulmadan açılır. Orijinal `.xlsx` dosyaları eski encoding bozuklukları içerdiği için repoya dahil edilmemiştir; temizlenmiş hâlleri CSV olarak `data/` altında sunulmaktadır.

Koddaki listeyi değiştirirseniz iki dilin **aynı uzunlukta** olduğundan emin olun; `static_assert` bunu derleme sırasında kontrol eder.

## Proje Yapısı

```text
.
├── arduino/
│   └── fortune/
│       └── fortune.ino
├── data/
│   ├── fortunes.csv
│   ├── fortunes_full.csv
│   └── source/            (yerel, repoya dahil değil)
├── docs/
│   ├── wiring.md
│   └── wiring.svg
├── images/
│   └── lcd-preview.svg
├── .gitignore
├── LICENSE
└── README.md
```

## Sorun Giderme

| Sorun | Çözüm |
|---|---|
| Ekran tamamen boş | I2C adresi olarak `0x3F`'i deneyin; kontrast potunu çevirin; SDA/SCL bağlantısını kontrol edin |
| Ekranda kare/bozuk karakterler | I2C adresi veya kablo teması yanlış olabilir; bağlantıları yeniden kontrol edin |
| Buton kendi kendine basıyor | 10 kΩ pull-down direncini ve `D2–GND` bağlantısını kontrol edin |
| Yükleme hatası | Doğru board ve port seçildiğinden emin olun; USB kablosunu değiştirin |
| Aynı fal tekrar ediyor gibi | Tohum `A0` gürültüsünden gelir; açılışta farklı gürültü yeterli olur |

## Lisans

MIT License — ayrıntılar için [LICENSE](LICENSE) dosyasına bakabilirsiniz.

---

## English Summary

A small Arduino Uno festival project: press the button and a 16x2 I2C LCD shows a random fortune in Turkish for 5 seconds, then the English version for 5 seconds. The 29 Turkish/English pairs are stored in flash with `PROGMEM` to save SRAM. Wiring, library setup, and troubleshooting are documented above and in [docs/wiring.md](docs/wiring.md).

Built for the ACM Arduino Festival. Licensed under MIT.
