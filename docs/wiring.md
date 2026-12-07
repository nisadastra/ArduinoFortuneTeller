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

LCD'nin arkasındaki I2C backpack üzerinde genellikle bir kontrast potansiyometresi bulunur. Ekran boşsa önce bu potu çevirin, ardından adresi kontrol edin.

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

Ekran çalışmazsa `0x27` yerine `0x3F` adresini deneyin. Arduino IDE'de **File → Examples → Wire → i2c_scanner** örneğiyle de adresi tarayabilirsiniz.

## Kütüphane

Arduino IDE → **Tools → Manage Libraries** yolundan `LiquidCrystal I2C` (Frank de Brabander) kütüphanesini kurun.

## Notlar

- LCD arka ışığı ve modül yaklaşık 20–30 mA çeker; Uno'nun `5V` pininden beslemek yeterlidir.
- SDA/SCL kablolarını kısa tutun; uzun ve gevşek kablolar bozuk karakterlere yol açabilir.
- Buton için harici pull-down kullanılmaktadır; `INPUT_PULLUP` ile kurulum yapacaksanız kodu da buna göre değiştirmeniz gerekir.
