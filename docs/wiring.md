# Bağlantı Şeması

## Gerekli malzemeler

- Arduino Uno
- 16x2 I2C LCD (PCF8574 backpack)
- 1 adet push buton
- 1 adet 10 kΩ direnç
- Jumper kablolar
- Breadboard (isteğe bağlı)

## LCD bağlantısı

| LCD pini | Arduino Uno | Açıklama |
|---|---|---|
| `GND` | `GND` | Toprak |
| `VCC` | `5V` | Besleme |
| `SDA` | `A4` | I2C veri hattı |
| `SCL` | `A5` | I2C saat hattı |

LCD'nin arkasındaki I2C backpack üzerinde genellikle bir kontrast potansiyometresi bulunur. Ekran boşsa önce bu potu çevir, sonra adresi kontrol et.

## Buton bağlantısı

```text
5V ----[ buton ]----+---- D2
                    |
                 [10 kΩ]
                    |
                   GND
```

- Buton basılı değilken `D2` tarafı 10 kΩ ile `GND`'ye çekilir → `LOW`
- Buton basılıyken `D2` tarafı `5V`'a bağlanır → `HIGH`

Kod `LOW → HIGH` geçişini tetikleme olarak kullanır.

## Şema

![Bağlantı şeması](wiring.svg)

## I2C adresi

Kod varsayılan olarak `0x27` adresini kullanır:

```cpp
LiquidCrystal_I2C lcd(0x27, 16, 2);
```

Ekran çalışmazsa `0x27` yerine `0x3F` dene. Arduino IDE'de **File → Examples → Wire → i2c_scanner** ile de adresi tarayabilirsin.

## Kütüphane

Arduino IDE → **Tools → Manage Libraries** → `LiquidCrystal I2C` (Frank de Brabander) kur.

## Notlar

- LCD arka ışığı ve modül yaklaşık 20–30 mA çeker; Uno'nun `5V` pininden beslemek yeterlidir.
- SDA/SCL kablolarını kısa tut; uzun ve gevşek kablolar bozuk karakterlere yol açabilir.
- Buton için harici pull-down kullanılıyor; `INPUT_PULLUP` ile kurulum yapacaksan kodu da buna göre değiştirmelisin.
