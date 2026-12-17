#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Ayarlar.h"
#include "UzayGemisi.h"
#include "OyunMotoru.h"

#define EKRAN_GENISLIGI 128
#define EKRAN_YUKSEKLIGI 64
Adafruit_SSD1306 ekran(EKRAN_GENISLIGI, EKRAN_YUKSEKLIGI, &Wire, -1);

UzayGemisi oyuncu(10, 30);
OyunMotoru motor(&ekran, &oyuncu);

void setup() {
  Serial.begin(9600); 
  
  pinMode(butonAtes, INPUT_PULLUP); 
  pinMode(butonKalkan, INPUT_PULLUP);
  pinMode(butonMenu, INPUT_PULLUP);
  
  pinMode(tetikPin, OUTPUT); 
  pinMode(yankiPin, INPUT);
  pinMode(zilPin, OUTPUT);

  delay(100); 

  if(!ekran.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED Bulunamadi")); 
    for(;;);
  }
  ekran.clearDisplay();

  motor.baslat();
}

void loop() {
  motor.guncelle();
}