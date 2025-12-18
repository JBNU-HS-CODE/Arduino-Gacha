#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 20, 4);

bool spinning = false;

void setup() {
  pinMode(13, OUTPUT);
  Serial.begin(9600);

  randomSeed(analogRead(A0));

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("PULL TO GACHA");
}

void loop() {
  int sw = analogRead(A1);

  digitalWrite(13, LOW);
  if (!spinning && sw < 300) {
    spinning = true;

    String result = "";

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("ROLLING...");

    for (int i = 0; i < 10; i++) {
      int value = random(0, 10);
      result += value;

      lcd.setCursor(0, 1);
      lcd.print(result);

      Serial.println(value);
      delay(120);
    }

    if (result == "7777777777") {
      digitalWrite(13, HIGH);
      lcd.setCursor(0, 2);
      lcd.print("!!!JACKPOT!!!");
    }
  }

  if (spinning && sw > 500) {
    spinning = false;
    digitalWrite(13, LOW);
  }
}
