/*
 Arduino temperature display
 LCD setup adapted from the Elegoo tutorial (www.elegoo.com, 2016.12.9)
 and the Arduino LiquidCrystal Hello World example.

 Library originally added 18 Apr 2008
 by David A. Mellis
 library modified 5 Jul 2009
 by Limor Fried (http://www.ladyada.net)
 example added 9 Jul 2009
 by Tom Igoe
 modified 22 Nov 2010
 by Tom Igoe

 This example code is in the public domain.

 http://www.arduino.cc/en/Tutorial/LiquidCrystal
 */

#include <LiquidCrystal.h>
#include <DHT.h>
#define DHTPIN 2
#define DHTTYPE DHT11
DHT myDHT = DHT(DHTPIN, DHTTYPE);

// initialize the library with the numbers of the interface pins
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

void setup() {
  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);
  Serial.begin(9600);
  myDHT.begin();
}

void loop() {

  delay(2000);
  double temp = myDHT.readTemperature();
  double ratio = 1.8;
  double actualTemp = ((temp) * (ratio)) + 32;
  double humidity = myDHT.readHumidity();
  lcd.setCursor(0, 0);
  if(actualTemp < 72) lcd.print("It's Cold        ");
  else if(actualTemp >= 72 and actualTemp <= 76) lcd.print("It's nice       ");
  else lcd.print("It's Hot        ");
  lcd.setCursor(0, 1);
  lcd.print("Temp: ");
  lcd.print(actualTemp);
  Serial.println(actualTemp);
  lcd.print(" F   ");
  lcd.print(" ");
  lcd.print(humidity);
  lcd.print(" %   ");

}
