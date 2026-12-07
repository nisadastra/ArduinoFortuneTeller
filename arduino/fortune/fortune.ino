#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <avr/pgmspace.h>

// LCD address is usually 0x27. If the screen stays blank, try 0x3F.
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int buttonPin = 2;

// Button with an external pull-down resistor:
// 5V -> Button -> D2
// D2 -> 10K resistor -> GND
// Not pressed = LOW
// Pressed     = HIGH

// The HD44780 LCD has no Turkish glyphs, so the strings below are ASCII.
// Every fortune is at most 32 characters so it fits on the 16x2 screen.
// The strings live in flash (PROGMEM) to keep the Uno's 2 KB SRAM free.
const char turkishFortunes[][33] PROGMEM = {
    "3 vakte kadar staj geliyor.",
    "Kalbinin sifresi kirilamaz.",
    "Emeklerinin karsiligini al.",
    "Sansli gunundesin",
    "404: Fal bulunamadi.",
    "Gulumse her sey guzel olacak.",
    "Buyuk bir proje teklifi kapida.",
    "Yolculuk var bavulunu hazirla.",
    "Ask algoritman dogru calisiyor.",
    "Onunde parlak kapilar aciliyor.",
    "Beklenmedik iyi bir haber yolda.",
    "Bozuk paralar sans getirecek.",
    "Gulumsemen gunu aydinlatacak.",
    "Cesur adim at meyvesini al.",
    "Yildizin her yerde parlayacak.",
    "Seni sessizce izleyen biri var.",
    "Kalbini attiracak biri geliyor.",
    "Birinden bir sir alacaksin.",
    "Eski bir dost ariyor.",
    "Aski uzaklarda arama, yakinda",
    "Zor mesele kolayca cozulecek.",
    "Sabret, bekledigin teklif yolda",
    "Icindeki sesi dinle, yaniltmaz",
    "Buyuk bir degisime hazir ol.",
    "Sans yaninda, gozlerini ac",
    "Bugun senin gunun, tadini cikar!",
    "Bir dilek tut, cok yakinda",
    "Gelecegin Girne kadar parlak.",
    "Sansli gunundesin!"
};

const char englishFortunes[][33] PROGMEM = {
    "Internship is coming soon.",
    "Your heart's pass is secure.",
    "Get rewarded for your work.",
    "Lucky day",
    "404: Fortune not found.",
    "Smile, everything will be fine",
    "Big project offer is coming.",
    "Travel ahead, pack your bags",
    "Love algorithm works fine.",
    "Bright doors are opening.",
    "Unexpected good news is coming.",
    "Loose coins will bring luck.",
    "Your smile will light the day.",
    "Take a bold step, get result",
    "Your star will shine anywhere.",
    "Someone admires you silently",
    "Someone exciting is coming.",
    "You will get a secret.",
    "An old friend is calling.",
    "Love is closer than you think.",
    "Hard issue will be solved.",
    "Be patient, offer is coming",
    "Trust your gut, it won't fail",
    "Be ready for a big change.",
    "Luck is near, keep eyes open",
    "Today is your day, enjoy it!",
    "Make a wish, it's coming soon",
    "Future is bright like Girne.",
    "You are in your lucky day!"
};

const int fortuneCount = sizeof(turkishFortunes) / sizeof(turkishFortunes[0]);

// Keep both lists in sync; a mismatch would show the wrong translation.
static_assert(sizeof(englishFortunes) / sizeof(englishFortunes[0]) == fortuneCount,
              "Turkish and English fortune lists must have the same length");

bool lastButtonState = LOW;

void setup() {
  pinMode(buttonPin, INPUT);

  lcd.init();
  lcd.backlight();

  randomSeed(analogRead(A0));

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ACM FORTUNE");
  lcd.setCursor(0, 1);
  lcd.print("Click Button :)");
}

void loop() {
  bool buttonState = digitalRead(buttonPin);

  if (lastButtonState == LOW && buttonState == HIGH) {
    delay(50);

    if (digitalRead(buttonPin) == HIGH) {
      showRandomFortune();

      while (digitalRead(buttonPin) == HIGH) {
        delay(10);
      }
    }
  }

  lastButtonState = buttonState;
}

void showRandomFortune() {
  int index = random(fortuneCount);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Loading...");
  lcd.setCursor(0, 1);
  lcd.print("fortune.exe");
  delay(1000);

  showText(turkishFortunes[index]);
  delay(5000);

  showText(englishFortunes[index]);
  delay(5000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ACM FORTUNE");
  lcd.setCursor(0, 1);
  lcd.print("Click Button :)");
}

void showText(const char* text) {
  lcd.clear();

  for (int i = 0; i < 16; i++) {
    char c = (char)pgm_read_byte(text + i);
    if (c == '\0') {
      break;
    }
    lcd.setCursor(i, 0);
    lcd.print(c);
  }

  for (int i = 16; i < 32; i++) {
    char c = (char)pgm_read_byte(text + i);
    if (c == '\0') {
      break;
    }
    lcd.setCursor(i - 16, 1);
    lcd.print(c);
  }
}
