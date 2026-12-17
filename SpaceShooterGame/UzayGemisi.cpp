// Gemi kontrolleri ve çarpışma durumları
#include "UzayGemisi.h"

const unsigned char PROGMEM oyuncu_bmp[] = {
  0x60, 0x78, 0x7E, 0xFF, 0xFF, 0x7E, 0x78, 0x60
};

UzayGemisi::UzayGemisi(int x, int y) {
  _x = x; _y = y; _can = 3; _kalkanAktif = false;
  _sonKalkanBitis = 0;
  _sonHasarZamani = 0;
}

void UzayGemisi::hareketEt(int joyX, int joyY) {
  if(joyY > 700 && _y < 46) _y += 2; 
  if(joyY < 300 && _y > 10) _y -= 2; 
  
  if(joyX < 300 && _x < 60) _x += 2; 
  if(joyX > 700 && _x > 0) _x -= 2;  
}

void UzayGemisi::kalkanKontrol(bool butonBasildi) {
  if (butonBasildi && !_kalkanAktif && (millis() - _sonKalkanBitis > 5000)) {
    _kalkanAktif = true;
    _kalkanBaslangic = millis();
  }
  
  if (_kalkanAktif && (millis() - _kalkanBaslangic > 3000)) {
    _kalkanAktif = false;
    _sonKalkanBitis = millis();
  }
}

void UzayGemisi::ciz(Adafruit_SSD1306 &ekran) {
  if (_kalkanAktif) {
    ekran.drawCircle(_x + 4, _y + 4, 6, WHITE);
  }
  
  if (millis() - _sonHasarZamani < 1500) {
    if ((millis() / 150) % 2 == 0) {
      ekran.drawBitmap(_x, _y, oyuncu_bmp, 8, 8, WHITE);
    }
  } else {
    ekran.drawBitmap(_x, _y, oyuncu_bmp, 8, 8, WHITE);
  }
}

bool UzayGemisi::hasarAl() { 
  if(!_kalkanAktif && (millis() - _sonHasarZamani > 1500)) {
    _can--; 
    _sonHasarZamani = millis(); 
    return true; 
  }
  return false; 
}

int UzayGemisi::getX() { return _x; }
int UzayGemisi::getY() { return _y; }
int UzayGemisi::getCan() { return _can; }

bool UzayGemisi::kalkanHazirMi() {
  return (millis() - _sonKalkanBitis > 5000);
}

void UzayGemisi::resetle() { 
  _x = 10; _y = 30; _can = 3; _kalkanAktif = false; 
  _sonKalkanBitis = 0;
  _sonHasarZamani = 0;
}