#ifndef OYUNMOTORU_H
#define OYUNMOTORU_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <EEPROM.h> 
#include "Ayarlar.h"
#include "UzayGemisi.h"

struct Mermi { int x, y; bool aktif; bool dusmanMermisi; };
struct Dusman { int x, y; bool aktif; unsigned long sonAtes; };

struct SkorKaydi { 
  char isim[4]; 
  int skor; 
};

enum OyunDurumu { ANA_MENU, OYUN, DURAKLAT, OYUN_BITTI, YUKSEK_SKOR_GIRIS };

class OyunMotoru {
  private:
    Adafruit_SSD1306* ekran;
    UzayGemisi* oyuncu;

    Mermi mermiler[15];
    Dusman dusmanlar[3];

    int skor;
    unsigned long sonDusmanUretim;
    unsigned long sonOyuncuAtes; 
    unsigned long sonUltiZamani;
    unsigned long elYaklasmaZamani;
    bool elYakinda;
    
    OyunDurumu durum;
    int menuSecimi;

    SkorKaydi yuksekSkorlar[3];
    char yeniIsim[4];
    int harfIndeksi;

    void eepromHazirla();
    void skorKaydet(int yeniSkor, const char* isim);
    void isimGirisEkrani();

    void sesPatlamaBuyuk();
    void sesPatlamaKucuk();
    long mesafeOlc();
    void empPatlat();
    
    void anaMenuEkrani();
    void duraklatmaMenusu();
    void oyunBittiEkrani();
    void oyunDongusu();

  public:
    OyunMotoru(Adafruit_SSD1306* e, UzayGemisi* o);
    void baslat();
    void guncelle();
    void oyunuSifirla();
};

#endif