#include "OyunMotoru.h"
const unsigned char PROGMEM dusman_bmp[] = { 0xC3, 0xC3, 0xFF, 0x7E, 0x7E, 0xFF, 0xC3, 0xC3 };

OyunMotoru::OyunMotoru(Adafruit_SSD1306* e, UzayGemisi* o) { ekran=e; oyuncu=o; eepromHazirla(); }

void OyunMotoru::eepromHazirla() {
  byte k; EEPROM.get(0, k);
  if (k != 0xAB) {
    SkorKaydi v[3] = { {"---",0}, {"---",0}, {"---",0} };
    EEPROM.put(1, v); EEPROM.put(0, (byte)0xAB); 
  }
  EEPROM.get(1, yuksekSkorlar); 
}

void OyunMotoru::skorKaydet(int ySkor, const char* isim) {
  int h = -1;
  for(int i=0; i<3; i++) { if(ySkor>yuksekSkorlar[i].skor){h=i; break;} }
  if (h != -1) {
    for(int i=2; i>h; i--) yuksekSkorlar[i] = yuksekSkorlar[i-1]; 
    yuksekSkorlar[h].skor = ySkor; strncpy(yuksekSkorlar[h].isim, isim, 3);
    EEPROM.put(1, yuksekSkorlar); 
  }
}

void OyunMotoru::isimGirisEkrani() {
  ekran->clearDisplay(); ekran->setTextSize(1);
  ekran->setCursor(15, 5); ekran->print(F("YENI REKOR: ")); ekran->print(skor);
  ekran->setCursor(10, 20); ekran->print(F("Ismini Gir:"));
  ekran->setTextSize(2);
  for(int i=0; i<3; i++) {
    ekran->setCursor(30+(i*20), 35); ekran->print(yeniIsim[i]);
    if(i==harfIndeksi) ekran->drawLine(30+(i*20), 52, 42+(i*20), 52, WHITE);
  }
  ekran->display();
  int jY = analogRead(joystickYPin);
  if(jY<300){ yeniIsim[harfIndeksi]++; if(yeniIsim[harfIndeksi]>'Z') yeniIsim[harfIndeksi]='A'; delay(150); }
  if(jY>700){ yeniIsim[harfIndeksi]--; if(yeniIsim[harfIndeksi]<'A') yeniIsim[harfIndeksi]='Z'; delay(150); }
  if(digitalRead(butonAtes)==LOW){ harfIndeksi++; if(harfIndeksi>2) harfIndeksi=0; delay(250); }
  if(digitalRead(butonKalkan)==LOW){ skorKaydet(skor, yeniIsim); durum=OYUN_BITTI; delay(250); }
}

void OyunMotoru::baslat() { oyunuSifirla(); durum = ANA_MENU; menuSecimi = 0; }

long OyunMotoru::mesafeOlc() {
  digitalWrite(tetikPin, LOW); delayMicroseconds(2);
  digitalWrite(tetikPin, HIGH); delayMicroseconds(10); digitalWrite(tetikPin, LOW);
  long s = pulseIn(yankiPin, HIGH, 15000); return (s==0)?999:s/58.2;
}

void OyunMotoru::empPatlat() {
  tone(zilPin, 2000, 200); 
  for(int r=10; r<128; r+=25) { ekran->drawCircle(oyuncu->getX()+4, oyuncu->getY()+4, r, WHITE); ekran->display(); delay(15); }
  for(int i=0; i<3; i++) { if(dusmanlar[i].aktif) { dusmanlar[i].aktif=false; skor+=20; } }
  for(int i=0; i<15; i++) { if(mermiler[i].aktif && mermiler[i].dusmanMermisi) mermiler[i].aktif=false; }
}

void OyunMotoru::oyunuSifirla() {
  oyuncu->resetle(); skor=0; sonUltiZamani=0; elYakinda=false;
  for(int i=0; i<15; i++) mermiler[i].aktif = false;
  for(int i=0; i<3; i++) dusmanlar[i].aktif = false;
}

void OyunMotoru::anaMenuEkrani() {
  ekran->clearDisplay(); ekran->setTextSize(1); ekran->setTextColor(WHITE);
  ekran->setCursor(15, 20); ekran->print(F("GALAKTIK SAVUNMA"));
  ekran->setCursor(10, 45); ekran->print(F("Menu Butonuna Bas")); ekran->display();
}

void OyunMotoru::duraklatmaMenusu() {
  ekran->clearDisplay(); ekran->setTextSize(1);
  ekran->setCursor(20, 10); ekran->print(F("-- DURAKLATILDI --"));
  int jY = analogRead(joystickYPin);
  if(jY>700){ menuSecimi=1; delay(150); } else if(jY<300){ menuSecimi=0; delay(150); }
  ekran->setCursor(25, 35); ekran->print(menuSecimi==0 ? F("> Devam Et") : F("  Devam Et"));
  ekran->setCursor(25, 50); ekran->print(menuSecimi==1 ? F("> Cikis") : F("  Cikis"));
  ekran->display();
  if(digitalRead(butonAtes)==LOW) { (menuSecimi==0) ? durum=OYUN : (oyunuSifirla(), durum=ANA_MENU); delay(200); }
}

void OyunMotoru::oyunBittiEkrani() {
  ekran->clearDisplay(); ekran->setTextSize(2); ekran->setCursor(10, 5); ekran->print(F("GAME OVER"));
  ekran->setTextSize(1); ekran->setCursor(30, 25); ekran->print(F("Skor: ")); ekran->print(skor);
  ekran->setCursor(5, 40); ekran->print(F("1.")); ekran->print(yuksekSkorlar[0].isim); ekran->print(F("-")); ekran->print(yuksekSkorlar[0].skor);
  ekran->setCursor(65, 40); ekran->print(F("2.")); ekran->print(yuksekSkorlar[1].isim); ekran->print(F("-")); ekran->print(yuksekSkorlar[1].skor);
  ekran->setCursor(15, 55); ekran->print(F("Cikis: Menu Butonu")); ekran->display();
}

void OyunMotoru::oyunDongusu() {
  ekran->clearDisplay(); int zorluk = skor/100; 
  ekran->setCursor(0,0); ekran->print(F("C:")); ekran->print(oyuncu->getCan());
  ekran->print(oyuncu->kalkanHazirMi() ? F("  K:OK") : F("  K:--"));
  ekran->print((millis()-sonUltiZamani>30000) ? F("  E:OK") : F("  E:--"));
  ekran->drawLine(0, 9, 128, 9, WHITE); ekran->drawLine(0, 55, 128, 55, WHITE); 
  
  if (mesafeOlc() > 0 && mesafeOlc() < 8) {
    if(!elYakinda){ elYakinda=true; elYaklasmaZamani=millis(); } 
    else if(millis()-elYaklasmaZamani>1000 && millis()-sonUltiZamani>30000){ empPatlat(); sonUltiZamani=millis(); elYakinda=false; }
  } else elYakinda = false;

  oyuncu->kalkanKontrol(digitalRead(butonKalkan)==LOW);
  oyuncu->hareketEt(analogRead(joystickXPin), analogRead(joystickYPin));
  oyuncu->ciz(*ekran);

  if (digitalRead(butonAtes)==LOW && millis()-sonOyuncuAtes>300) { 
    for(int i=0; i<15; i++) if(!mermiler[i].aktif){ mermiler[i]={oyuncu->getX()+8, oyuncu->getY()+4, true, false}; tone(zilPin, 2000, 20); sonOyuncuAtes=millis(); break; }
  }

  if (millis()-sonDusmanUretim > max(700, 1500-(zorluk*80))) {
    for(int i=0; i<3; i++) if(!dusmanlar[i].aktif){ dusmanlar[i]={128, random(10, 45), true, millis()}; sonDusmanUretim=millis(); break; }
  }

  for(int i=0; i<3; i++) {
    if(dusmanlar[i].aktif) {
      dusmanlar[i].x -= 1+(zorluk/5); 
      if(dusmanlar[i].x<0){ dusmanlar[i].aktif=false; if(oyuncu->hasarAl()) tone(zilPin, 150, 150); } 
      else if (dusmanlar[i].x < oyuncu->getX()+8 && dusmanlar[i].x+8 > oyuncu->getX() && dusmanlar[i].y < oyuncu->getY()+8 && dusmanlar[i].y+8 > oyuncu->getY()) {
          if(oyuncu->hasarAl()) { dusmanlar[i].aktif=false; ekran->fillCircle(oyuncu->getX()+4, oyuncu->getY()+4, 10, WHITE); ekran->display(); tone(zilPin, 50, 100); }
      } else {
        ekran->drawBitmap(dusmanlar[i].x, dusmanlar[i].y, dusman_bmp, 8, 8, WHITE);
        if (millis()-dusmanlar[i].sonAtes > random(max(1200, 2500-(zorluk*100)), max(2500, 5000-(zorluk*200)))) {
          for(int j=0; j<15; j++) if(!mermiler[j].aktif){ mermiler[j]={dusmanlar[i].x, dusmanlar[i].y+4, true, true}; dusmanlar[i].sonAtes=millis(); break; }
        }
      }
    }
  }

  for(int i=0; i<15; i++) {
    if(mermiler[i].aktif) {
      if(mermiler[i].dusmanMermisi) {
        mermiler[i].x -= 3; ekran->drawLine(mermiler[i].x, mermiler[i].y, mermiler[i].x-2, mermiler[i].y, WHITE);
        if(mermiler[i].x>=oyuncu->getX() && mermiler[i].x<=oyuncu->getX()+8 && mermiler[i].y>=oyuncu->getY() && mermiler[i].y<=oyuncu->getY()+8) {
             if(oyuncu->hasarAl()) { mermiler[i].aktif=false; tone(zilPin, 500, 50); }
        }
      } else {
        mermiler[i].x += 4; ekran->drawPixel(mermiler[i].x, mermiler[i].y, WHITE);
        for(int j=0; j<3; j++) {
          if(dusmanlar[j].aktif && mermiler[i].x>=dusmanlar[j].x && mermiler[i].x<=dusmanlar[j].x+8 && mermiler[i].y>=dusmanlar[j].y && mermiler[i].y<=dusmanlar[j].y+8) {
               dusmanlar[j].aktif=false; mermiler[i].aktif=false; skor+=10; 
               ekran->fillCircle(dusmanlar[j].x+4, dusmanlar[j].y+4, 4, WHITE); ekran->display(); tone(zilPin, 100, 20);
          }
        }
      }
      if(mermiler[i].x<0 || mermiler[i].x>128) mermiler[i].aktif=false;
    }
  }
  ekran->setCursor(0,56); ekran->print(F("Skor: ")); ekran->print(skor); ekran->print(F(" Lvl: ")); ekran->print(zorluk+1); ekran->display();
}

void OyunMotoru::guncelle() {
  switch(durum) {
    case ANA_MENU: 
      anaMenuEkrani(); 
      
      if(digitalRead(butonKalkan) == LOW) {
        EEPROM.put(0, (byte)0x00); 
        eepromHazirla();         
        
        ekran->clearDisplay(); 
        ekran->setCursor(10, 30); 
        ekran->print(F("SKORLAR SIFIRLANDI")); 
        ekran->display();
        tone(zilPin, 500, 800);    
        delay(1500);
      }
      
      else if(digitalRead(butonMenu)==LOW || digitalRead(butonAtes)==LOW){ 
        oyunuSifirla(); durum=OYUN; delay(200); 
      } 
      break;

    case OYUN:
      if(digitalRead(butonMenu)==LOW){ durum=DURAKLAT; menuSecimi=0; delay(200); } 
      else {
        oyunDongusu();
        if(oyuncu->getCan()<=0){ tone(zilPin, 200, 1000); durum = (skor>yuksekSkorlar[2].skor) ? YUKSEK_SKOR_GIRIS : OYUN_BITTI; strcpy(yeniIsim, "AAA"); harfIndeksi=0; }
      } break;
    case YUKSEK_SKOR_GIRIS: isimGirisEkrani(); break;
    case DURAKLAT: duraklatmaMenusu(); break;
    case OYUN_BITTI: oyunBittiEkrani(); if(digitalRead(butonMenu)==LOW){ durum=ANA_MENU; delay(200); } break;
  }
}