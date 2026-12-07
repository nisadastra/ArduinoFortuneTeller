# ACM Fortune Teller 🎲

Arduino Uno ile yapılmış küçük bir festival projesi: butona bastığında 16x2 LCD ekranda rastgele **Türkçe + İngilizce fal** gösteriyor.

![LCD önizleme](images/lcd-preview.svg)

## Özellikler

- **29 Türkçe + 29 İngilizce** fal; ikisi aynı indeksten gösterilir
- Butonla tetikleme ve 1 saniyelik `Loading... / fortune.exe` ekranı
- Türkçe fal 5 saniye, İngilizce fal 5 saniye
- Fallar HD44780 LCD'de görünecek şekilde ASCII ve en fazla 32 karakter
- Fallar **PROGMEM** ile flash'ta tutulur; Uno'nun 2 KB SRAM'i korunur
- Kolayca değiştirilebilir: fal listesi, süreler, LCD adresi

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

> Buton basılı değilken `D2 = LOW`, basılıyken `HIGH` okunur. Kod bu kablolamaya göre yazıldı; `INPUT_PULLUP` kullanacaksan buton mantığını ters çevirmen gerekir.

Ayrıntılı açıklama: [docs/wiring.md](docs/wiring.md)

![Bağlantı şeması](docs/wiring.svg)

## Kurulum

1. [Arduino IDE](https://www.arduino.cc/en/software)'yi kur.
2. **Library Manager**'dan `LiquidCrystal I2C` kütüphanesini kur (Frank de Brabander).
3. `arduino/fortune/fortune.ino` dosyasını aç.
4. Board olarak **Arduino Uno**, doğru portu seç.
5. **Upload** et.

Kütüphane veya çekirdek sürümü:

```text
Arduino AVR Boards 1.8.8
LiquidCrystal I2C 1.1.2
```

## Kullanım

1. Arduino'yu USB ile bağla.
2. Ekranda `ACM FORTUNE / Click Button :)` yazısını gör.
3. Butona bas.
4. `Loading... / fortune.exe` → Türkçe fal → İngilizce fal → tekrar bekleme ekranı.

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

CSV dosyaları UTF-8 (BOM'lu) olarak kaydedildi; Excel'de Türkçe karakterler bozulmadan açılır. Orijinal `.xlsx` dosyaları eski encoding bozuklukları içerdiği için repoya dahil edilmedi; temizlenmiş halleri CSV olarak `data/` altında.

Koddaki listeyi değiştirirsen iki dilin **aynı uzunlukta** olduğundan emin ol; `static_assert` bunu derleme sırasında kontrol eder.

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
| Ekran tamamen boş | I2C adresini `0x27` yerine `0x3F` dene; kontrast potunu çevir; SDA/SCL bağlantısını kontrol et |
| Ekranda kare/bozuk karakterler | I2C adresi veya kablo teması yanlış olabilir |
| Buton kendi kendine basıyor | 10 kΩ pull-down direnci ve `D2–GND` bağlantısını kontrol et |
| Yükleme hatası | Doğru board/port seçildiğinden emin ol; USB kablosunu değiştir |
| Aynı fal tekrar ediyor gibi | Tohum `A0` gürültüsünden gelir; açılışta farklı gürültü yeterli olur |

## Lisans

MIT License — ayrıntılar için [LICENSE](LICENSE).

---

## English Summary

A small Arduino Uno festival project: press the button and a 16x2 I2C LCD shows a random fortune in Turkish for 5 seconds, then the English version for 5 seconds. The 29 Turkish/English pairs are stored in flash with `PROGMEM` to save SRAM. Wiring, library setup, and troubleshooting are documented above and in [docs/wiring.md](docs/wiring.md).

Built for the ACM Arduino Festival. Licensed under MIT.
