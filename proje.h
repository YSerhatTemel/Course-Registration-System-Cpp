#ifndef PROJE_H
#define PROJE_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <clocale>

using namespace std;

const int MAX_DUGUM = 250;
const int SONSUZ = 999999;

extern int mesafeMatrisi[MAX_DUGUM][MAX_DUGUM];
extern int dugumIdleri[MAX_DUGUM];
extern int dugumSayisi;

template <typename T>
class Liste {
    T* veri;
    int kapasite;
    int adet;

public:
    Liste() {
        kapasite = 20;
        adet = 0;
        veri = new T[kapasite];
    }
    ~Liste() { delete[] veri; }

    void ekle(T eleman) {
        if (adet == kapasite) {
            kapasite *= 2;
            T* yeniVeri = new T[kapasite];
            for (int i = 0; i < adet; i++) {
                yeniVeri[i] = veri[i];
            }
            delete[] veri;
            veri = yeniVeri;
        }
        veri[adet++] = eleman;
    }

    int boyut() const { return adet; }
    
    T& operator[](int indeks) { return veri[indeks]; }
    
    const T& operator[](int indeks) const { return veri[indeks]; }
    
    void temizle() { adet = 0; }
};

struct Ders {
    int id;
    char ad[100];
    char tur;
    int akts;
    int onSartId;
    int derslikId;
    int onemPuani;
};

struct Ogrenci {
    int id;
    char ad[100];
    int maxAkts;
};

void satiriParcala(char* satir, char parcalar[10][100], int& parcaSayisi);
int matrisIndeksBul(int gercekId);
void ogrencileriOku(Liste<Ogrenci>& ogrenciler);
void dersleriOku(Liste<Ders>& dersler);
void derslikleriOku();
void puanHesapla(Liste<Ders>& dersler);
int enKisaMesafeBul(int baslangicId, int bitisId);
void cantaHesapla(Ogrenci& ogr, Liste<Ders>& tumDersler, Liste<Ders>& secilenler);
void simulasyonCalistir(Ogrenci& ogr, Liste<Ders>& secilenDersler, std::ofstream& raporDosyasi);

#endif