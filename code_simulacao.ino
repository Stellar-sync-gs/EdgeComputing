#include <LiquidCrystal.h>

LiquidCrystal lcd(12,11,10,9,8,7);

int ledVerde = 2;
int ledAmarelo = 3;
int ledVermelho = 4;
int buzzer = 5;
int pot = A0;

void setup()
{
  pinMode(ledVerde, OUTPUT);
  pinMode(ledAmarelo, OUTPUT);
  pinMode(ledVermelho, OUTPUT);
  pinMode(buzzer, OUTPUT);

  lcd.begin(16,2);
}

void loop()
{
  int valor = analogRead(pot);

  if(valor > 700)
  {
    
    digitalWrite(ledVerde,HIGH);
    digitalWrite(ledAmarelo,LOW);
    digitalWrite(ledVermelho,LOW);
    digitalWrite(buzzer,LOW);

    
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("SAT: STELLAR SYNC");

    lcd.setCursor(0,1);
    lcd.print("RISCO: BAIXO");

    delay(2000);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("DIST: 850 KM");

    lcd.setCursor(0,1);
    lcd.print("COL: 12 MIN");

    delay(2000);
  }

  else if(valor > 300)
  {
    
    digitalWrite(ledVerde,LOW);
    digitalWrite(ledAmarelo,HIGH);
    digitalWrite(ledVermelho,LOW);
    digitalWrite(buzzer,LOW);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("SAT: STELLAR SYNC");

    lcd.setCursor(0,1);
    lcd.print("RISCO: MEDIO");

    delay(2000);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("DIST: 400 KM");

    lcd.setCursor(0,1);
    lcd.print("COL: 5 MIN");

    delay(2000);
  }

  else
  {
    digitalWrite(ledVerde,LOW);
    digitalWrite(ledAmarelo,LOW);
    digitalWrite(ledVermelho,HIGH);
    digitalWrite(buzzer,HIGH);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("SAT: STELLAR SYNC");

    lcd.setCursor(0,1);
    lcd.print("RISCO: CRITICO");

    delay(2000);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("DIST: 50 KM");

    lcd.setCursor(0,1);
    lcd.print("COL: 30 SEG");

    delay(2000);
  }
}