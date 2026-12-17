#ifndef UZAYGEMISI_H
#define UZAYGEMISI_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

class UzayGemisi {
  private:
    int _x, _y, _can;
    bool _kalkanAktif;
    unsigned long _kalkanBaslangic;
    unsigned long _sonKalkanBitis;
    unsigned long _sonHasarZamani;

  public:
    UzayGemisi(int x, int y);
    
    void hareketEt(int joyX, int joyY);
    void kalkanKontrol(bool butonBasildi);
    void ciz(Adafruit_SSD1306 &ekran);
    bool hasarAl();
    
    int getX();
    int getY();
    int getCan();
    bool kalkanHazirMi();
    void resetle();
};

#endif