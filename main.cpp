#include "Proje.h"

int mesafeMatrisi[MAX_DUGUM][MAX_DUGUM];
int dugumIdleri[MAX_DUGUM];
int dugumSayisi = 0;

void satiriParcala(char* satir, char parcalar[10][100], int& parcaSayisi) {
    parcaSayisi = 0;
    int k = 0;
    int i = 0;
    
    int uzunluk = strlen(satir);
    while (uzunluk > 0 && (satir[uzunluk-1] == '\r' || satir[uzunluk-1] == '\n')) {
        satir[--uzunluk] = '\0';
    }

    while (satir[i] != '\0') {
        if (satir[i] == '\t') { 
            parcalar[parcaSayisi][k] = '\0';
            parcaSayisi++;
            k = 0;
        } else {
            unsigned char c = (unsigned char)satir[i];
            if (c > 31) { 
                parcalar[parcaSayisi][k++] = satir[i];
            }
        }
        i++;
    }
    parcalar[parcaSayisi][k] = '\0';
    parcaSayisi++;
}

int matrisIndeksBul(int gercekId) {
    for (int i = 0; i < dugumSayisi; i++) {
        if (dugumIdleri[i] == gercekId) return i;
    }
    return -1;
}

void ogrencileriOku(Liste<Ogrenci>& ogrenciler) {
    ifstream dosya("ogrenciler.txt");
    if (!dosya.is_open()) { 
        cerr << "HATA: ogrenciler.txt bulunamadi!" << endl; 
        return; 
    }

    char satir[300];
    dosya.getline(satir, 300); 

    while (dosya.getline(satir, 300)) {
        if (strlen(satir) < 5) continue;
        char kelimeler[10][100];
        int adet = 0;
        satiriParcala(satir, kelimeler, adet);
        
        Ogrenci ogr;
        ogr.id = atoi(kelimeler[0]);
        strcpy(ogr.ad, kelimeler[1]);
        if (adet >= 3) ogr.maxAkts = atoi(kelimeler[adet-1]);
        else ogr.maxAkts = 30;

        ogrenciler.ekle(ogr);
    }
    dosya.close();
}

void dersleriOku(Liste<Ders>& dersler) {
    ifstream dosya("AcilanDersler.txt");
    if (!dosya.is_open()) { 
        dosya.open("dersler.txt");
        if(!dosya.is_open()) {
            cerr << "HATA: AcilanDersler.txt veya dersler.txt bulunamadi!" << endl; 
            return; 
        }
    }

    char satir[300];
    dosya.getline(satir, 300);

    while (dosya.getline(satir, 300)) {
        if (strlen(satir) < 5) continue;
        char kelimeler[10][100];
        int adet = 0;
        satiriParcala(satir, kelimeler, adet);

        Ders d;
        d.id = atoi(kelimeler[0]);
        strcpy(d.ad, kelimeler[1]);
        d.tur = kelimeler[2][0];
        d.akts = atoi(kelimeler[3]);
        
        if (kelimeler[4][0] == '\0') d.onSartId = 0;
        else d.onSartId = atoi(kelimeler[4]);

        d.derslikId = atoi(kelimeler[5]);
        d.onemPuani = 0;
        dersler.ekle(d);
    }
    dosya.close();
}

void derslikleriOku() {
    ifstream dosya("derslikler.txt");
    if (!dosya.is_open()) { cerr << "HATA: derslikler.txt bulunamadi!" << endl; return; }

    for(int i=0; i<MAX_DUGUM; i++)
        for(int j=0; j<MAX_DUGUM; j++)
            mesafeMatrisi[i][j] = (i==j) ? 0 : SONSUZ;

    char satir[2000];
    dosya.getline(satir, 2000); 

    char kelimeler[MAX_DUGUM][100];
    int sayac = 0;
    int i = 0, k = 0;
    bool kelimeIcinde = false;

    while(satir[i] != '\0') {
        unsigned char c = (unsigned char)satir[i];
        if(c <= 32) {
            if(kelimeIcinde) {
                kelimeler[sayac][k] = '\0';
                sayac++;
                k = 0;
                kelimeIcinde = false;
            }
        } else {
            if(satir[i] != '*') {
                 kelimeler[sayac][k++] = satir[i];
                 kelimeIcinde = true;
            }
        }
        i++;
    }
    if(kelimeIcinde) { kelimeler[sayac][k] = '\0'; sayac++; }

    dugumSayisi = sayac;
    for(int m=0; m<dugumSayisi; m++) dugumIdleri[m] = atoi(kelimeler[m]);

    for(int r=0; r<dugumSayisi; r++) {
        if (!dosya.getline(satir, 2000)) break;
        int sutun = -1;
        int degerIdx = 0;
        char degerStr[50];
        
        for(int x=0; satir[x] != '\0' && satir[x] != '\r' && satir[x] != '\n'; x++) {
             unsigned char c = (unsigned char)satir[x];
             if(c <= 32) {
                 if(degerIdx > 0) {
                     degerStr[degerIdx] = '\0';
                     if(sutun >= 0 && sutun < dugumSayisi) {
                         if(degerStr[0] == '*') mesafeMatrisi[r][sutun] = SONSUZ;
                         else mesafeMatrisi[r][sutun] = atoi(degerStr);
                     }
                     sutun++;
                     degerIdx = 0;
                 }
             } else {
                 degerStr[degerIdx++] = satir[x];
             }
        }
        if(degerIdx > 0) { 
             degerStr[degerIdx] = '\0';
             if(sutun >= 0 && sutun < dugumSayisi) {
                if(degerStr[0] == '*') mesafeMatrisi[r][sutun] = SONSUZ;
                else mesafeMatrisi[r][sutun] = atoi(degerStr);
             }
        }
    }
    dosya.close();
}

void puanHesapla(Liste<Ders>& dersler) {
    for (int i = 0; i < dersler.boyut(); i++) {
        int puan = dersler[i].akts;
        if (dersler[i].tur == 'Z') puan += 20; else puan += 10;
        
        int onSartSayisi = 0;
        for (int j = 0; j < dersler.boyut(); j++) {
            if (dersler[j].onSartId == dersler[i].id) onSartSayisi++;
        }
        puan += (onSartSayisi * 5);
        dersler[i].onemPuani = puan;
    }
}

int enKisaMesafeBul(int baslangicId, int bitisId) {
    int baslangic = matrisIndeksBul(baslangicId);
    int bitis = matrisIndeksBul(bitisId);
    if(baslangic == -1 || bitis == -1) return SONSUZ;
    if(baslangic == bitis) return 0;

    int mesafe[MAX_DUGUM];
    bool ziyaret[MAX_DUGUM];
    for(int i=0; i<dugumSayisi; i++) { mesafe[i] = SONSUZ; ziyaret[i] = false; }
    
    mesafe[baslangic] = 0;
    for(int i=0; i < dugumSayisi-1; i++) {
        int u = -1, minDeger = SONSUZ;
        for(int j=0; j<dugumSayisi; j++) {
            if(!ziyaret[j] && mesafe[j] <= minDeger) { minDeger = mesafe[j]; u = j; }
        }
        if(u == -1 || mesafe[u] == SONSUZ) break;
        ziyaret[u] = true;
        for(int v=0; v<dugumSayisi; v++) {
            if(!ziyaret[v] && mesafeMatrisi[u][v] != SONSUZ && mesafe[u] + mesafeMatrisi[u][v] < mesafe[v])
                mesafe[v] = mesafe[u] + mesafeMatrisi[u][v];
        }
    }
    return mesafe[bitis];
}

void cantaHesapla(Ogrenci& ogr, Liste<Ders>& tumDersler, Liste<Ders>& secilenler) {
    int n = tumDersler.boyut();
    int kapasite = ogr.maxAkts;
    int** tablo = new int*[n + 1];
    for (int i = 0; i <= n; i++) tablo[i] = new int[kapasite + 1];

    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= kapasite; w++) {
            if (i == 0 || w == 0) tablo[i][w] = 0;
            else if (tumDersler[i - 1].akts <= w) {
                int alirsak = tumDersler[i - 1].onemPuani + tablo[i - 1][w - tumDersler[i - 1].akts];
                int almazsak = tablo[i - 1][w];
                tablo[i][w] = (alirsak > almazsak) ? alirsak : almazsak;
            } else tablo[i][w] = tablo[i - 1][w];
        }
    }
    
    int sonuc = tablo[n][kapasite];
    int w = kapasite;
    for (int i = n; i > 0 && sonuc > 0; i--) {
        if (sonuc != tablo[i - 1][w]) {
            secilenler.ekle(tumDersler[i - 1]);
            sonuc -= tumDersler[i - 1].onemPuani;
            w -= tumDersler[i - 1].akts;
        }
    }
    for(int i=0; i<=n; i++) delete[] tablo[i];
    delete[] tablo;
}

void simulasyonCalistir(Ogrenci& ogr, Liste<Ders>& secilenDersler, ofstream& raporDosyasi) {
    int mevcutKonum = 100;
    int mevcutZaman = 480; 
    
    Liste<Ders> havuz;
    for(int i=0; i<secilenDersler.boyut(); i++) havuz.ekle(secilenDersler[i]);

    raporDosyasi << "--------------------------------------------------\n";
    raporDosyasi << "Ogrenci: " << ogr.ad << " (Max AKTS: " << ogr.maxAkts << ")\n";
    
    while(havuz.boyut() > 0) {
        int enYakinIndeks = -1;
        int minMesafe = SONSUZ;
        for(int i=0; i<havuz.boyut(); i++) {
            int d = enKisaMesafeBul(mevcutKonum, havuz[i].derslikId);
            if(d < minMesafe) { minMesafe = d; enYakinIndeks = i; }
        }
        
        if(enYakinIndeks != -1) {
            int yurumeSuresi = minMesafe / 80;
            int varisZamani;
            if (mevcutKonum == 100) {
                varisZamani = 465 + yurumeSuresi;
                if (varisZamani < 480) varisZamani = 480;
            } else {
                 varisZamani = mevcutZaman + yurumeSuresi;
            }

            int dersBaslangic = varisZamani;
            if (varisZamani % 60 != 0) dersBaslangic = ((varisZamani / 60) + 1) * 60;
            
            if (dersBaslangic >= 1070) {
                 raporDosyasi << "X Giremedigi Ders: " << havuz[enYakinIndeks].ad << " (Yetisemedi)\n";
            } else {
                raporDosyasi << "-> Ders: " << havuz[enYakinIndeks].ad 
                           << " | Derslik: " << havuz[enYakinIndeks].derslikId
                           << " | Giris Saati: " << (dersBaslangic < 600 ? "0" : "") << dersBaslangic/60 << ":00" << endl;
                mevcutZaman = dersBaslangic + 50;
                mevcutKonum = havuz[enYakinIndeks].derslikId;
            }
            
            Liste<Ders> gecici;
            for(int k=0; k<havuz.boyut(); k++) {
                if(k != enYakinIndeks) gecici.ekle(havuz[k]);
            }
            havuz.temizle(); 
            for(int k=0; k<gecici.boyut(); k++) havuz.ekle(gecici[k]);
        } else break;
    }
}

int main() {
    setlocale(LC_ALL, "Turkish"); 

    cout << "Dosyalar okunuyor, lutfen bekleyin..." << endl;
    
    Liste<Ders> tumDersler;
    Liste<Ogrenci> ogrenciler;
    
    derslikleriOku();
    dersleriOku(tumDersler);
    ogrencileriOku(ogrenciler);
    puanHesapla(tumDersler);

    cout << "Hesaplamalar yapiliyor. Toplam Ogrenci: " << ogrenciler.boyut() << endl;

    ofstream kayitDosyasi("dersKaydi.txt");
    if (!kayitDosyasi.is_open()) {
        cerr << "HATA: dersKaydi.txt acilamadi!" << endl;
        return 1;
    }

    ofstream raporDosyasi("rapor.txt");
    if (!raporDosyasi.is_open()) {
        cerr << "HATA: rapor.txt acilamadi!" << endl;
        return 1;
    }

    for (int i = 0; i < ogrenciler.boyut(); i++) {
        Liste<Ders> secilenDersler;
        cantaHesapla(ogrenciler[i], tumDersler, secilenDersler);
        
        kayitDosyasi << "Ogrenci ID: " << ogrenciler[i].id << " (" << ogrenciler[i].ad << ")\n";
        kayitDosyasi << "Secilen Dersler (" << secilenDersler.boyut() << " adet):\n";
        int toplamAkts = 0;
        int toplamPuan = 0;
        for(int j=0; j<secilenDersler.boyut(); j++) {
            kayitDosyasi << "\t- " << secilenDersler[j].ad 
                      << " (AKTS: " << secilenDersler[j].akts 
                      << ", Puan: " << secilenDersler[j].onemPuani << ")\n";
            toplamAkts += secilenDersler[j].akts;
            toplamPuan += secilenDersler[j].onemPuani;
        }
        kayitDosyasi << "Toplam AKTS: " << toplamAkts << " / " << ogrenciler[i].maxAkts << "\n";
        kayitDosyasi << "Toplam Onem Puani: " << toplamPuan << "\n";
        kayitDosyasi << "------------------------------------------\n";
        
        kayitDosyasi.flush();
        simulasyonCalistir(ogrenciler[i], secilenDersler, raporDosyasi);
        raporDosyasi.flush();
    }
    
    kayitDosyasi.close();
    raporDosyasi.close();
    
    cout << "BASARILI! 'dersKaydi.txt' ve 'rapor.txt' dosyalari olusturuldu." << endl;
    cout << "Cikmak icin ENTER'a basin...";
    cin.get();

    return 0;
}