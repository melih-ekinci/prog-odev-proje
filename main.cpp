#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
    #include <windows.h>
#endif

#include "Kisi.h"
#include "Personel.h"
#include "Ogrenci.h"
#include "Arac.h"
#include "Otomobil.h"
#include "Motosiklet.h"

using namespace std;

// ----------------------------------------------------------
// SABITLER VE GLOBAL VERILER
// ----------------------------------------------------------

const string PERSONEL_DOSYASI    = "personel.txt";
const string OGRENCI_DOSYASI     = "ogrenci.txt";
const string ARAC_DOSYASI        = "araclar.txt";
const string GIRIS_CIKIS_DOSYASI = "giris_cikis.txt";

vector<Kisi*> personeller;
vector<Kisi*> ogrenciler;
vector<Arac*> araclar;
vector<string> parkPlakalar; // Kayitli + misafir anlik icerideki plakalar

enum KonsolRengi {
    RENK_YESIL,
    RENK_KIRMIZI,
    RENK_SARI
};

#ifdef _WIN32
WORD gVarsayilanRenk = 7;
#endif

// ----------------------------------------------------------
// YARDIMCI FONKSIYONLAR
// ----------------------------------------------------------

void renkAyarla(KonsolRengi renk) {
#ifdef _WIN32
    WORD kod = gVarsayilanRenk;
    if (renk == RENK_YESIL)        kod = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    else if (renk == RENK_KIRMIZI) kod = FOREGROUND_RED   | FOREGROUND_INTENSITY;
    else if (renk == RENK_SARI)    kod = FOREGROUND_RED   | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), kod);
#else
    if (renk == RENK_YESIL)        cout << "\033[1;32m";
    else if (renk == RENK_KIRMIZI) cout << "\033[1;31m";
    else if (renk == RENK_SARI)    cout << "\033[1;33m";
#endif
}

void renkSifirla() {
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), gVarsayilanRenk);
#else
    cout << "\033[0m";
#endif
}

string kirp(const string& s) {
    size_t bas = 0;
    while (bas < s.size() && isspace(static_cast<unsigned char>(s[bas]))) ++bas;
    size_t son = s.size();
    while (son > bas && isspace(static_cast<unsigned char>(s[son - 1]))) --son;
    return s.substr(bas, son - bas);
}

vector<string> bol(const string& satir, char ayirici) {
    vector<string> parcalar;
    string tampon;
    for (char c : satir) {
        if (c == ayirici) {
            parcalar.push_back(tampon);
            tampon.clear();
        } else {
            tampon += c;
        }
    }
    parcalar.push_back(tampon);
    return parcalar;
}

string buyukHarf(string metin) {
    for (char& c : metin) {
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    }
    return metin;
}

string simdiTarihSaat() {
    time_t t = time(nullptr);
    tm tmBilgi{};
#ifdef _WIN32
    localtime_s(&tmBilgi, &t);
#else
    localtime_r(&t, &tmBilgi);
#endif
    char buffer[30];
    strftime(buffer, sizeof(buffer), "%d.%m.%Y %H:%M", &tmBilgi);
    return string(buffer);
}

bool tcGecerliMi(const string& tc) {
    if (tc.length() != 11) return false;
    for (char c : tc) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

bool pipeVarMi(const string& s) {
    return s.find('|') != string::npos;
}

bool tamSayiyaCevir(const string& s, int& cikti) {
    string t = kirp(s);
    if (t.empty()) return false;
    try {
        size_t pos = 0;
        int deger = stoi(t, &pos);
        if (pos != t.size()) return false;
        cikti = deger;
        return true;
    } catch (...) {
        return false;
    }
}

void sistemiTemizle(); // Ileri bildirim

// Tum girdiler getline ile alindigi icin bos Enter da guvenle okunur
string satirOku(const string& soru) {
    string s;
    cout << soru;
    if (!getline(cin, s)) {
        cout << "\nGirdi kapatildi, cikiliyor...\n";
        sistemiTemizle();
        exit(0);
    }
    return kirp(s);
}

// Pipe karakteri icermeyen ve bos olmayan metin okur
bool alanOku(const string& soru, string& cikti) {
    cikti = satirOku(soru);
    if (cikti.empty()) {
        cout << "Hata: Bu alan bos birakilamaz.\n";
        return false;
    }
    if (pipeVarMi(cikti)) {
        cout << "Hata: '|' karakteri kullanilamaz.\n";
        return false;
    }
    return true;
}

int secimOku(const string& soru) {
    int secim = -1;
    if (!tamSayiyaCevir(satirOku(soru), secim)) return -1;
    return secim;
}

bool onayAl(const string& mesaj) {
    string cevap = buyukHarf(satirOku(mesaj));
    return (cevap == "E" || cevap == "EVET");
}

Kisi* kisiBulTc(const string& tc) {
    for (Kisi* k : personeller) {
        if (k->getTc() == tc) return k;
    }
    for (Kisi* k : ogrenciler) {
        if (k->getTc() == tc) return k;
    }
    return nullptr;
}

string sahipTurBul(const string& tc) {
    Kisi* k = kisiBulTc(tc);
    return k ? k->tur() : "MISAFIR"; // Polimorfik tur() cagrisi
}

Arac* aracBulPlaka(const string& plaka) {
    for (Arac* a : araclar) {
        if (a->getPlaka() == plaka) return a;
    }
    return nullptr;
}

int kisiAracSayisi(const string& tc) {
    int sayac = 0;
    for (Arac* a : araclar) {
        if (a->getSahipTc() == tc) ++sayac;
    }
    return sayac;
}

bool parktaMi(const string& plaka) {
    return find(parkPlakalar.begin(), parkPlakalar.end(), plaka) != parkPlakalar.end();
}

// ----------------------------------------------------------
// DOSYA YUKLEME VE KAYDETME
// ----------------------------------------------------------

void dosyaHazirla(const string& dosyaAdi) {
    ofstream olustur(dosyaAdi, ios::app); // Dosya yoksa olusturur, varsa icerige dokunmaz
}

void personelDosyasiniYukle() {
    dosyaHazirla(PERSONEL_DOSYASI);
    ifstream fs(PERSONEL_DOSYASI);
    if (!fs.is_open()) return;

    // Format: TC|Ad|Soyad|Tel|Email|PersNo|Birim|Gorev|Tarih (9 alan)
    string satir;
    while (getline(fs, satir)) {
        if (!satir.empty() && satir.back() == '\r') satir.pop_back();
        if (satir.empty()) continue;

        vector<string> p = bol(satir, '|');
        if (p.size() < 9) continue;

        string tc = kirp(p[0]);
        if (!tcGecerliMi(tc) || kisiBulTc(tc) != nullptr) continue;

        personeller.push_back(new Personel(tc, p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8]));
    }
}

void ogrenciDosyasiniYukle() {
    dosyaHazirla(OGRENCI_DOSYASI);
    ifstream fs(OGRENCI_DOSYASI);
    if (!fs.is_open()) return;

    // Format: TC|Ad|Soyad|Tel|Email|OgrNo|Bolum|Fak|Tarih|Sinif (10 alan)
    string satir;
    while (getline(fs, satir)) {
        if (!satir.empty() && satir.back() == '\r') satir.pop_back();
        if (satir.empty()) continue;

        vector<string> p = bol(satir, '|');
        if (p.size() < 10) continue;

        string tc = kirp(p[0]);
        if (!tcGecerliMi(tc) || kisiBulTc(tc) != nullptr) continue;

        int sinif = 0;
        if (!tamSayiyaCevir(p[9], sinif) || sinif < 1 || sinif > 4) continue;

        ogrenciler.push_back(new Ogrenci(tc, p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], sinif));
    }
}

void aracDosyasiniYukle() {
    dosyaHazirla(ARAC_DOSYASI);
    ifstream fs(ARAC_DOSYASI);
    if (!fs.is_open()) return;

    // Format: TIP|Plaka|TC|Marka|Model|Renk|Yil|EkAlan1|EkAlan2 (9 alan)
    string satir;
    while (getline(fs, satir)) {
        if (!satir.empty() && satir.back() == '\r') satir.pop_back();
        if (satir.empty()) continue;

        vector<string> p = bol(satir, '|');
        if (p.size() < 9) continue;

        string tip = buyukHarf(kirp(p[0]));
        string plaka = buyukHarf(kirp(p[1]));
        if (plaka.empty() || aracBulPlaka(plaka) != nullptr) continue;

        int yil = 0, ekSayi = 0;
        if (!tamSayiyaCevir(p[6], yil) || !tamSayiyaCevir(p[7], ekSayi)) continue;

        if (tip == "OTOMOBIL") {
            araclar.push_back(new Otomobil(plaka, kirp(p[2]), p[3], p[4], p[5], yil, "OTOMOBIL", ekSayi, p[8]));
        } else if (tip == "MOTOSIKLET") {
            araclar.push_back(new Motosiklet(plaka, kirp(p[2]), p[3], p[4], p[5], yil, "MOTOSIKLET", ekSayi, p[8]));
        }
    }
}

void parkDurumunuYukle() {
    dosyaHazirla(GIRIS_CIKIS_DOSYASI);
    parkPlakalar.clear();

    ifstream fs(GIRIS_CIKIS_DOSYASI);
    if (!fs.is_open()) return;

    // Format: Plaka|GIRIS/CIKIS|GG.AA.YYYY SS:DD|PERSONEL/OGRENCI/MISAFIR
    string satir;
    while (getline(fs, satir)) {
        if (!satir.empty() && satir.back() == '\r') satir.pop_back();
        if (satir.empty()) continue;

        vector<string> p = bol(satir, '|');
        if (p.size() < 4) continue;

        string plaka = buyukHarf(kirp(p[0]));
        string islem = buyukHarf(kirp(p[1]));
        auto it = find(parkPlakalar.begin(), parkPlakalar.end(), plaka);

        if (islem == "GIRIS") {
            if (it == parkPlakalar.end()) parkPlakalar.push_back(plaka);
        } else if (islem == "CIKIS") {
            if (it != parkPlakalar.end()) parkPlakalar.erase(it);
        }
    }
}

void personelKaydet() {
    ofstream pf(PERSONEL_DOSYASI);
    if (!pf.is_open()) {
        cout << "Hata: " << PERSONEL_DOSYASI << " dosyasi yazilamadi.\n";
        return;
    }
    for (Kisi* p : personeller) {
        pf << p->dosyaStr() << '\n'; // Polimorfik cagri
    }
}

void ogrenciKaydet() {
    ofstream of(OGRENCI_DOSYASI);
    if (!of.is_open()) {
        cout << "Hata: " << OGRENCI_DOSYASI << " dosyasi yazilamadi.\n";
        return;
    }
    for (Kisi* o : ogrenciler) {
        of << o->dosyaStr() << '\n'; // Polimorfik cagri
    }
}

void aracKaydet() {
    ofstream af(ARAC_DOSYASI);
    if (!af.is_open()) {
        cout << "Hata: " << ARAC_DOSYASI << " dosyasi yazilamadi.\n";
        return;
    }
    for (Arac* a : araclar) {
        af << a->dosyaStr() << '\n'; // Polimorfik cagri
    }
}

// ----------------------------------------------------------
// PERSONEL ISLEMLERI (P1 - P5)
// ----------------------------------------------------------

void personelEkle() {
    cout << "\n--- PERSONEL EKLEME ---\n";
    string tc = satirOku("TC (11 hane): ");
    if (!tcGecerliMi(tc)) {
        cout << "Hata: Gecersiz TC (11 rakam olmali).\n";
        return;
    }
    if (Kisi* mevcut = kisiBulTc(tc)) {
        cout << "Hata: Bu TC sistemde zaten kayitli (" << mevcut->tur() << ").\n";
        return;
    }

    string ad, soyad, tel, em, no, birim, gorev, tarih;
    if (!alanOku("Ad: ", ad)) return;
    if (!alanOku("Soyad: ", soyad)) return;
    if (!alanOku("Telefon: ", tel)) return;
    if (!alanOku("E-posta: ", em)) return;
    if (!alanOku("Personel No (orn: P001): ", no)) return;
    if (!alanOku("Birim: ", birim)) return;
    if (!alanOku("Gorev: ", gorev)) return;

    string varsayilanTarih = simdiTarihSaat().substr(0, 10);
    tarih = satirOku("Ise Baslama Tarihi (GG.AA.YYYY, bugun icin Enter): ");
    if (tarih.empty()) {
        tarih = varsayilanTarih;
    } else if (pipeVarMi(tarih)) {
        cout << "Hata: '|' karakteri kullanilamaz.\n";
        return;
    }

    personeller.push_back(new Personel(tc, ad, soyad, tel, em, no, birim, gorev, tarih));
    personelKaydet();
    cout << "Personel basariyla eklendi.\n";
}

void personelListele() {
    if (personeller.empty()) {
        cout << "\nKayitli personel yok.\n";
        return;
    }

    cout << "\n" << left
         << setw(14) << "TC"
         << setw(14) << "AD"
         << setw(14) << "SOYAD"
         << setw(10) << "PERS NO"
         << setw(22) << "BIRIM"
         << setw(18) << "GOREV" << "\n";
    cout << string(92, '-') << "\n";

    for (Kisi* k : personeller) {
        Personel* p = dynamic_cast<Personel*>(k);
        if (!p) continue;
        cout << left
             << setw(14) << p->getTc()
             << setw(14) << p->getAd()
             << setw(14) << p->getSoyad()
             << setw(10) << p->getPersonelNo()
             << setw(22) << p->getBirim()
             << setw(18) << p->getGorev() << "\n";
    }
    cout << string(92, '-') << "\n";
    cout << "Toplam: " << personeller.size() << " personel\n";
}

void personelAraTC() {
    string tc = satirOku("TC ile Ara: ");
    if (!tcGecerliMi(tc)) {
        cout << "Hata: Gecersiz TC.\n";
        return;
    }

    for (Kisi* k : personeller) {
        if (k->getTc() == tc) {
            k->yazdir(); // Polimorfik cagri (Kisi* -> Personel::yazdir)
            return;
        }
    }
    cout << "Bu TC ile personel bulunamadi.\n";
}

void personelGuncelle() {
    string tc = satirOku("Guncellenecek personelin TC'si: ");
    if (!tcGecerliMi(tc)) {
        cout << "Hata: Gecersiz TC.\n";
        return;
    }

    Personel* p = nullptr;
    for (Kisi* k : personeller) {
        if (k->getTc() == tc) {
            p = dynamic_cast<Personel*>(k);
            break;
        }
    }
    if (!p) {
        cout << "Bu TC ile personel bulunamadi.\n";
        return;
    }

    p->yazdir();
    cout << "Hangi alan guncellenecek?\n"
         << " [1] Ad          [2] Soyad       [3] Telefon\n"
         << " [4] E-posta     [5] Personel No [6] Birim\n"
         << " [7] Gorev       [8] Baslama T.  [0] Iptal\n";
    int sec = secimOku("Secim: ");
    if (sec == 0) { cout << "Iptal edildi.\n"; return; }
    if (sec < 1 || sec > 8) { cout << "Hatali secim.\n"; return; }

    string yeni;
    if (!alanOku("Yeni deger: ", yeni)) return;

    switch (sec) {
        case 1: p->setAd(yeni); break;
        case 2: p->setSoyad(yeni); break;
        case 3: p->setTelefon(yeni); break;
        case 4: p->setEmail(yeni); break;
        case 5: p->setPersonelNo(yeni); break;
        case 6: p->setBirim(yeni); break;
        case 7: p->setGorev(yeni); break;
        case 8: p->setIseBaslamaTarihi(yeni); break;
    }
    personelKaydet();
    cout << "Personel guncellendi.\n";
}

void personelSil() {
    string tc = satirOku("Silinecek personel TC'si: ");
    if (!tcGecerliMi(tc)) {
        cout << "Hata: Gecersiz TC.\n";
        return;
    }

    for (size_t i = 0; i < personeller.size(); ++i) {
        if (personeller[i]->getTc() == tc) {
            personeller[i]->yazdir();
            int aracAdet = kisiAracSayisi(tc);
            if (aracAdet > 0) {
                renkAyarla(RENK_SARI);
                cout << "Uyari: Bu personele ait " << aracAdet
                     << " kayitli arac var (araclar silinmez, girislerde MISAFIR sayilir).\n";
                renkSifirla();
            }
            if (onayAl("Silmek istediginize emin misiniz? (E/H): ")) {
                delete personeller[i];
                personeller.erase(personeller.begin() + i);
                personelKaydet();
                cout << "Personel silindi.\n";
            } else {
                cout << "Iptal edildi.\n";
            }
            return;
        }
    }
    cout << "Bu TC ile personel bulunamadi.\n";
}

// ----------------------------------------------------------
// OGRENCI ISLEMLERI (O1 - O5)
// ----------------------------------------------------------

void ogrenciEkle() {
    cout << "\n--- OGRENCI EKLEME ---\n";
    string tc = satirOku("TC (11 hane): ");
    if (!tcGecerliMi(tc)) {
        cout << "Hata: Gecersiz TC (11 rakam olmali).\n";
        return;
    }
    if (Kisi* mevcut = kisiBulTc(tc)) {
        cout << "Hata: Bu TC sistemde zaten kayitli (" << mevcut->tur() << ").\n";
        return;
    }

    string ad, soyad, tel, em, no, bolum, fakulte, kayit;
    if (!alanOku("Ad: ", ad)) return;
    if (!alanOku("Soyad: ", soyad)) return;
    if (!alanOku("Telefon: ", tel)) return;
    if (!alanOku("E-posta: ", em)) return;
    if (!alanOku("Ogrenci No: ", no)) return;
    if (!alanOku("Bolum: ", bolum)) return;
    if (!alanOku("Fakulte: ", fakulte)) return;

    int sinif = 0;
    if (!tamSayiyaCevir(satirOku("Sinif (1-4): "), sinif) || sinif < 1 || sinif > 4) {
        cout << "Hata: Sinif 1 ile 4 arasinda olmalidir.\n";
        return;
    }

    string varsayilanTarih = simdiTarihSaat().substr(0, 10);
    kayit = satirOku("Kayit Tarihi (GG.AA.YYYY, bugun icin Enter): ");
    if (kayit.empty()) {
        kayit = varsayilanTarih;
    } else if (pipeVarMi(kayit)) {
        cout << "Hata: '|' karakteri kullanilamaz.\n";
        return;
    }

    ogrenciler.push_back(new Ogrenci(tc, ad, soyad, tel, em, no, bolum, fakulte, kayit, sinif));
    ogrenciKaydet();
    cout << "Ogrenci basariyla eklendi.\n";
}

void ogrenciListele() {
    if (ogrenciler.empty()) {
        cout << "\nKayitli ogrenci yok.\n";
        return;
    }

    cout << "\n" << left
         << setw(14) << "TC"
         << setw(13) << "AD"
         << setw(13) << "SOYAD"
         << setw(14) << "OGRENCI NO"
         << setw(24) << "BOLUM"
         << setw(6)  << "SINIF" << "\n";
    cout << string(84, '-') << "\n";

    for (Kisi* k : ogrenciler) {
        Ogrenci* o = dynamic_cast<Ogrenci*>(k);
        if (!o) continue;
        cout << left
             << setw(14) << o->getTc()
             << setw(13) << o->getAd()
             << setw(13) << o->getSoyad()
             << setw(14) << o->getOgrenciNo()
             << setw(24) << o->getBolum()
             << setw(6)  << o->getSinif() << "\n";
    }
    cout << string(84, '-') << "\n";
    cout << "Toplam: " << ogrenciler.size() << " ogrenci\n";
}

void ogrenciAraTC() {
    string tc = satirOku("TC ile Ara: ");
    if (!tcGecerliMi(tc)) {
        cout << "Hata: Gecersiz TC.\n";
        return;
    }

    for (Kisi* k : ogrenciler) {
        if (k->getTc() == tc) {
            k->yazdir(); // Polimorfik cagri (Kisi* -> Ogrenci::yazdir)
            return;
        }
    }
    cout << "Bu TC ile ogrenci bulunamadi.\n";
}

void ogrenciGuncelle() {
    string tc = satirOku("Guncellenecek ogrencinin TC'si: ");
    if (!tcGecerliMi(tc)) {
        cout << "Hata: Gecersiz TC.\n";
        return;
    }

    Ogrenci* o = nullptr;
    for (Kisi* k : ogrenciler) {
        if (k->getTc() == tc) {
            o = dynamic_cast<Ogrenci*>(k);
            break;
        }
    }
    if (!o) {
        cout << "Bu TC ile ogrenci bulunamadi.\n";
        return;
    }

    o->yazdir();
    cout << "Hangi alan guncellenecek?\n"
         << " [1] Ad          [2] Soyad       [3] Telefon\n"
         << " [4] E-posta     [5] Ogrenci No  [6] Bolum\n"
         << " [7] Fakulte     [8] Sinif       [0] Iptal\n";
    int sec = secimOku("Secim: ");
    if (sec == 0) { cout << "Iptal edildi.\n"; return; }
    if (sec < 1 || sec > 8) { cout << "Hatali secim.\n"; return; }

    string yeni;
    if (!alanOku("Yeni deger: ", yeni)) return;

    switch (sec) {
        case 1: o->setAd(yeni); break;
        case 2: o->setSoyad(yeni); break;
        case 3: o->setTelefon(yeni); break;
        case 4: o->setEmail(yeni); break;
        case 5: o->setOgrenciNo(yeni); break;
        case 6: o->setBolum(yeni); break;
        case 7: o->setFakulte(yeni); break;
        case 8: {
            int s = 0;
            if (!tamSayiyaCevir(yeni, s) || s < 1 || s > 4) {
                cout << "Hata: Sinif 1 ile 4 arasinda olmalidir.\n";
                return;
            }
            o->setSinif(s);
            break;
        }
    }
    ogrenciKaydet();
    cout << "Ogrenci guncellendi.\n";
}

void ogrenciSil() {
    string tc = satirOku("Silinecek ogrenci TC'si: ");
    if (!tcGecerliMi(tc)) {
        cout << "Hata: Gecersiz TC.\n";
        return;
    }

    for (size_t i = 0; i < ogrenciler.size(); ++i) {
        if (ogrenciler[i]->getTc() == tc) {
            ogrenciler[i]->yazdir();
            int aracAdet = kisiAracSayisi(tc);
            if (aracAdet > 0) {
                renkAyarla(RENK_SARI);
                cout << "Uyari: Bu ogrenciye ait " << aracAdet
                     << " kayitli arac var (araclar silinmez, girislerde MISAFIR sayilir).\n";
                renkSifirla();
            }
            if (onayAl("Silmek istediginize emin misiniz? (E/H): ")) {
                delete ogrenciler[i];
                ogrenciler.erase(ogrenciler.begin() + i);
                ogrenciKaydet();
                cout << "Ogrenci silindi.\n";
            } else {
                cout << "Iptal edildi.\n";
            }
            return;
        }
    }
    cout << "Bu TC ile ogrenci bulunamadi.\n";
}

// ----------------------------------------------------------
// ARAC ISLEMLERI (A1 - A5)
// ----------------------------------------------------------

void aracEkle() {
    cout << "\n--- ARAC EKLEME ---\n";
    string plaka = buyukHarf(satirOku("Plaka: "));
    if (plaka.empty() || pipeVarMi(plaka)) {
        cout << "Hata: Gecersiz plaka.\n";
        return;
    }
    if (aracBulPlaka(plaka) != nullptr) {
        cout << "Hata: Bu plakaya sahip arac zaten kayitli.\n";
        return;
    }

    string tc = satirOku("Sahip TC (11 hane): ");
    if (!tcGecerliMi(tc)) {
        cout << "Hata: Gecersiz sahip TC.\n";
        return;
    }
    Kisi* sahip = kisiBulTc(tc);
    if (!sahip) {
        cout << "Hata: Bu TC ile kayitli personel/ogrenci yok. Once kisiyi ekleyin.\n";
        return;
    }

    string marka, model, renk;
    if (!alanOku("Marka: ", marka)) return;
    if (!alanOku("Model: ", model)) return;
    if (!alanOku("Renk: ", renk)) return;

    int yil = 0;
    if (!tamSayiyaCevir(satirOku("Yil (1950-2100): "), yil) || yil < 1950 || yil > 2100) {
        cout << "Hata: Gecersiz yil.\n";
        return;
    }

    string tipSec = buyukHarf(satirOku("Arac Tipi (O = Otomobil, M = Motosiklet): "));
    Arac* yeni = nullptr;

    if (tipSec == "O") {
        int kapi = 0;
        if (!tamSayiyaCevir(satirOku("Kapi Sayisi: "), kapi) || kapi < 1 || kapi > 10) {
            cout << "Hata: Gecersiz kapi sayisi.\n";
            return;
        }
        string yakit;
        if (!alanOku("Yakit Tipi (Benzin/Dizel/Elektrik/Hibrit): ", yakit)) return;
        yeni = new Otomobil(plaka, tc, marka, model, renk, yil, "OTOMOBIL", kapi, yakit);
    } else if (tipSec == "M") {
        int hacim = 0;
        if (!tamSayiyaCevir(satirOku("Motor Hacmi (cc): "), hacim) || hacim <= 0 || hacim > 5000) {
            cout << "Hata: Gecersiz motor hacmi.\n";
            return;
        }
        string mTip;
        if (!alanOku("Motosiklet Tipi (Naked/Sport/Touring/Scooter): ", mTip)) return;
        yeni = new Motosiklet(plaka, tc, marka, model, renk, yil, "MOTOSIKLET", hacim, mTip);
    } else {
        cout << "Hata: Gecersiz arac tipi (O veya M giriniz).\n";
        return;
    }

    araclar.push_back(yeni);
    aracKaydet();
    cout << "Arac eklendi. Sahip: " << sahip->getAd() << " " << sahip->getSoyad()
         << " (" << sahip->tur() << ")\n";
}

void aracListele() {
    if (araclar.empty()) {
        cout << "\nKayitli arac yok.\n";
        return;
    }

    cout << "\n" << left
         << setw(12) << "PLAKA"
         << setw(12) << "TIP"
         << setw(13) << "MARKA"
         << setw(13) << "MODEL"
         << setw(10) << "RENK"
         << setw(6)  << "YIL"
         << setw(13) << "SAHIP TC"
         << "DURUM" << "\n";
    cout << string(89, '-') << "\n";

    for (Arac* a : araclar) {
        cout << left
             << setw(12) << a->getPlaka()
             << setw(12) << a->getTip()
             << setw(13) << a->getMarka()
             << setw(13) << a->getModel()
             << setw(10) << a->getRenk()
             << setw(6)  << a->getYil()
             << setw(13) << a->getSahipTc()
             << (parktaMi(a->getPlaka()) ? "PARKTA" : "-") << "\n";
    }
    cout << string(89, '-') << "\n";
    cout << "Toplam: " << araclar.size() << " arac\n";
}

void aracAraPlaka() {
    string plaka = buyukHarf(satirOku("Plaka ile Ara: "));
    Arac* a = aracBulPlaka(plaka);
    if (!a) {
        cout << "Bu plakaya sahip kayitli arac bulunamadi.\n";
        return;
    }

    cout << "\n===== ARAC BILGILERI =====\n";
    a->yazdir(); // Polimorfik cagri (Arac* -> Otomobil/Motosiklet::yazdir)

    Kisi* sahip = kisiBulTc(a->getSahipTc());
    cout << left << "  " << setw(20) << "Sahip" << ": ";
    if (sahip) {
        cout << sahip->getAd() << " " << sahip->getSoyad() << " (" << sahip->tur() << ")\n";
        cout << left << "  " << setw(20) << "Sahip Telefon" << ": " << sahip->getTelefon() << "\n";
    } else {
        cout << "Kayitsiz (Sistemde bulunamadi)\n";
    }
    cout << left << "  " << setw(20) << "Park Durumu" << ": "
         << (parktaMi(a->getPlaka()) ? "PARKTA" : "Disarida") << "\n";
    cout << "==========================\n";
}

void aracGuncelle() {
    string plaka = buyukHarf(satirOku("Guncellenecek arac plakasi: "));
    Arac* a = aracBulPlaka(plaka);
    if (!a) {
        cout << "Arac bulunamadi.\n";
        return;
    }

    cout << "\n===== MEVCUT ARAC =====\n";
    a->yazdir();
    cout << "=======================\n";
    cout << "Hangi alan guncellenecek?\n"
         << " [1] Marka  [2] Model  [3] Renk  [4] Yil  [5] Sahip TC  [0] Iptal\n";
    int sec = secimOku("Secim: ");
    if (sec == 0) { cout << "Iptal edildi.\n"; return; }
    if (sec < 1 || sec > 5) { cout << "Hatali secim.\n"; return; }

    string yeni;
    if (!alanOku("Yeni deger: ", yeni)) return;

    switch (sec) {
        case 1: a->setMarka(yeni); break;
        case 2: a->setModel(yeni); break;
        case 3: a->setRenk(yeni); break;
        case 4: {
            int y = 0;
            if (!tamSayiyaCevir(yeni, y) || y < 1950 || y > 2100) {
                cout << "Hata: Gecersiz yil.\n";
                return;
            }
            a->setYil(y);
            break;
        }
        case 5: {
            if (!tcGecerliMi(yeni)) {
                cout << "Hata: Gecersiz TC.\n";
                return;
            }
            if (!kisiBulTc(yeni)) {
                cout << "Hata: Bu TC ile kayitli kisi yok.\n";
                return;
            }
            a->setSahipTc(yeni);
            break;
        }
    }
    aracKaydet();
    cout << "Arac guncellendi.\n";
}

void aracSil() {
    string plaka = buyukHarf(satirOku("Silinecek arac plakasi: "));
    for (size_t i = 0; i < araclar.size(); ++i) {
        if (araclar[i]->getPlaka() == plaka) {
            cout << "\n";
            araclar[i]->yazdir();
            if (onayAl("Bu araci silmek istediginize emin misiniz? (E/H): ")) {
                delete araclar[i];
                araclar.erase(araclar.begin() + i);
                aracKaydet();
                cout << "Arac silindi.\n";
            } else {
                cout << "Iptal edildi.\n";
            }
            return;
        }
    }
    cout << "Arac bulunamadi.\n";
}

// ----------------------------------------------------------
// GIRIS-CIKIS SISTEMI (G1 - G4)
// ----------------------------------------------------------

void girisCikisKaydet(bool giris) {
    cout << (giris ? "\n--- ARAC GIRISI ---\n" : "\n--- ARAC CIKISI ---\n");
    string plaka = buyukHarf(satirOku("Plaka: "));
    if (plaka.empty() || pipeVarMi(plaka)) {
        cout << "Hata: Gecersiz plaka.\n";
        return;
    }

    Arac* arac = aracBulPlaka(plaka);
    string sahipTur = arac ? sahipTurBul(arac->getSahipTc()) : "MISAFIR";

    auto it = find(parkPlakalar.begin(), parkPlakalar.end(), plaka);
    bool suAnParkta = (it != parkPlakalar.end());

    if (giris) {
        if (suAnParkta) {
            cout << "Bu arac zaten kampuste (parkta) gorunuyor.\n";
            return;
        }
        parkPlakalar.push_back(plaka);
    } else {
        if (!suAnParkta) {
            cout << "Bu arac kampuste (parkta) degil, cikis yapilamaz.\n";
            return;
        }
        parkPlakalar.erase(it);
    }

    // Format: Plaka|GIRIS/CIKIS|GG.AA.YYYY SS:DD|PERSONEL/OGRENCI/MISAFIR
    string tarihSaat = simdiTarihSaat();
    ofstream log(GIRIS_CIKIS_DOSYASI, ios::app);
    if (!log.is_open()) {
        cout << "Hata: " << GIRIS_CIKIS_DOSYASI << " dosyasina yazilamadi.\n";
        return;
    }
    log << plaka << "|" << (giris ? "GIRIS" : "CIKIS") << "|"
        << tarihSaat << "|" << sahipTur << '\n';

    renkAyarla(giris ? RENK_YESIL : RENK_KIRMIZI);
    cout << (giris ? "[GIRIS] " : "[CIKIS] ");
    renkSifirla();
    cout << plaka << " | " << tarihSaat << " | " << sahipTur << "\n";
}

void hareketleriListele(const string& filtrePlaka) {
    ifstream fs(GIRIS_CIKIS_DOSYASI);
    if (!fs.is_open()) {
        cout << "Giris-cikis dosyasi acilamadi.\n";
        return;
    }

    string hedef = buyukHarf(kirp(filtrePlaka));
    string satir;
    int sayac = 0;

    cout << "\n" << left
         << setw(14) << "PLAKA"
         << setw(10) << "ISLEM"
         << setw(20) << "TARIH / SAAT"
         << "SAHIP TURU" << "\n";
    cout << string(56, '-') << "\n";

    while (getline(fs, satir)) {
        if (!satir.empty() && satir.back() == '\r') satir.pop_back();
        if (satir.empty()) continue;

        vector<string> p = bol(satir, '|');
        if (p.size() < 4) continue;

        string plaka = buyukHarf(kirp(p[0]));
        string islem = buyukHarf(kirp(p[1]));
        if (!hedef.empty() && plaka != hedef) continue;

        renkAyarla(islem == "GIRIS" ? RENK_YESIL : RENK_KIRMIZI);
        cout << left
             << setw(14) << plaka
             << setw(10) << islem
             << setw(20) << p[2]
             << p[3] << "\n";
        renkSifirla();
        ++sayac;
    }

    if (sayac == 0) {
        cout << (hedef.empty() ? "(kayit yok)\n" : "(bu plakaya ait hareket bulunamadi)\n");
    } else {
        cout << string(56, '-') << "\n";
        cout << "Toplam kayit: " << sayac << "\n";
    }
}

void parktakileriListele() {
    if (parkPlakalar.empty()) {
        cout << "\nPark alani su an bos.\n";
        return;
    }

    cout << "\n" << left
         << setw(14) << "PLAKA"
         << setw(12) << "SAHIP TURU"
         << setw(14) << "TIP"
         << "MARKA / MODEL" << "\n";
    cout << string(58, '-') << "\n";

    for (const string& plaka : parkPlakalar) {
        Arac* a = aracBulPlaka(plaka);
        string sahipTur = a ? sahipTurBul(a->getSahipTc()) : "MISAFIR";
        cout << left
             << setw(14) << plaka
             << setw(12) << sahipTur
             << setw(14) << (a ? a->getTip() : "-")
             << (a ? (a->getMarka() + " " + a->getModel()) : "Kayitsiz arac") << "\n";
    }
    cout << string(58, '-') << "\n";
    cout << "Parktaki arac sayisi: " << parkPlakalar.size() << "\n";
}

// ----------------------------------------------------------
// RAPORLAMA (R1 - R2)
// ----------------------------------------------------------

void genelIstatistik() {
    int otoSayisi = 0, motoSayisi = 0;
    for (Arac* a : araclar) {
        if (a->getTip() == "OTOMOBIL") ++otoSayisi;
        else if (a->getTip() == "MOTOSIKLET") ++motoSayisi;
    }

    int girisSayisi = 0, cikisSayisi = 0;
    ifstream fs(GIRIS_CIKIS_DOSYASI);
    if (fs.is_open()) {
        string satir;
        while (getline(fs, satir)) {
            if (!satir.empty() && satir.back() == '\r') satir.pop_back();
            vector<string> p = bol(satir, '|');
            if (p.size() < 4) continue;
            string islem = buyukHarf(kirp(p[1]));
            if (islem == "GIRIS") ++girisSayisi;
            else if (islem == "CIKIS") ++cikisSayisi;
        }
    }

    cout << "\n===== GENEL ISTATISTIK =====\n"
         << left
         << "  " << setw(28) << "Personel Sayisi"            << ": " << personeller.size() << "\n"
         << "  " << setw(28) << "Ogrenci Sayisi"             << ": " << ogrenciler.size() << "\n"
         << "  " << setw(28) << "Toplam Kayitli Arac"        << ": " << araclar.size()
         << " (Otomobil: " << otoSayisi << ", Motosiklet: " << motoSayisi << ")\n"
         << "  " << setw(28) << "Toplam Giris Kaydi"         << ": " << girisSayisi << "\n"
         << "  " << setw(28) << "Toplam Cikis Kaydi"         << ": " << cikisSayisi << "\n"
         << "  " << setw(28) << "Toplam G/C Hareketi"        << ": " << (girisSayisi + cikisSayisi) << "\n"
         << "  " << setw(28) << "Su An Parktaki Arac Sayisi" << ": " << parkPlakalar.size() << "\n"
         << "============================\n";
}

void kisiyeAitAraclarRaporu() {
    string tc = satirOku("Kisi TC (11 hane): ");
    if (!tcGecerliMi(tc)) {
        cout << "Hata: Gecersiz TC.\n";
        return;
    }

    Kisi* kisi = kisiBulTc(tc);
    cout << "\nTC: " << tc << " | ";
    if (kisi) {
        cout << kisi->getAd() << " " << kisi->getSoyad() << " (" << kisi->tur() << ")\n";
    } else {
        cout << "KAYITSIZ\n";
    }

    int bulunan = 0;
    for (Arac* a : araclar) {
        if (a->getSahipTc() == tc) {
            cout << "----------------------------\n";
            a->yazdir(); // Polimorfik cagri
            ++bulunan;
        }
    }
    if (bulunan == 0) {
        cout << "Bu TC'ye ait kayitli arac bulunamadi.\n";
    } else {
        cout << "----------------------------\n";
        cout << "Toplam arac: " << bulunan << "\n";
    }
}

// ----------------------------------------------------------
// MENULER
// ----------------------------------------------------------

void menuPersonel() {
    while (true) {
        cout << "\n===== PERSONEL ISLEMLERI =====\n"
             << " [1] Ekle\n"
             << " [2] Listele\n"
             << " [3] Ara (TC)\n"
             << " [4] Guncelle\n"
             << " [5] Sil\n"
             << " [0] Ana menuye don\n";
        int secim = secimOku("Secim: ");
        if (secim == 0) return;

        switch (secim) {
            case 1: personelEkle(); break;
            case 2: personelListele(); break;
            case 3: personelAraTC(); break;
            case 4: personelGuncelle(); break;
            case 5: personelSil(); break;
            default: cout << "Hatali secim.\n"; break;
        }
    }
}

void menuOgrenci() {
    while (true) {
        cout << "\n===== OGRENCI ISLEMLERI =====\n"
             << " [1] Ekle\n"
             << " [2] Listele\n"
             << " [3] Ara (TC)\n"
             << " [4] Guncelle\n"
             << " [5] Sil\n"
             << " [0] Ana menuye don\n";
        int secim = secimOku("Secim: ");
        if (secim == 0) return;

        switch (secim) {
            case 1: ogrenciEkle(); break;
            case 2: ogrenciListele(); break;
            case 3: ogrenciAraTC(); break;
            case 4: ogrenciGuncelle(); break;
            case 5: ogrenciSil(); break;
            default: cout << "Hatali secim.\n"; break;
        }
    }
}

void menuArac() {
    while (true) {
        cout << "\n===== ARAC ISLEMLERI =====\n"
             << " [1] Ekle\n"
             << " [2] Listele\n"
             << " [3] Ara (Plaka)\n"
             << " [4] Guncelle\n"
             << " [5] Sil\n"
             << " [0] Ana menuye don\n";
        int secim = secimOku("Secim: ");
        if (secim == 0) return;

        switch (secim) {
            case 1: aracEkle(); break;
            case 2: aracListele(); break;
            case 3: aracAraPlaka(); break;
            case 4: aracGuncelle(); break;
            case 5: aracSil(); break;
            default: cout << "Hatali secim.\n"; break;
        }
    }
}

void menuGirisCikis() {
    while (true) {
        cout << "\n===== GIRIS-CIKIS ISLEMLERI =====\n"
             << " [1] Arac Girisi\n"
             << " [2] Arac Cikisi\n"
             << " [3] Tum Hareketleri Listele (Renkli)\n"
             << " [4] Plaka Sorgula\n"
             << " [5] Su An Parktaki Araclar\n"
             << " [0] Ana menuye don\n";
        int secim = secimOku("Secim: ");
        if (secim == 0) return;

        switch (secim) {
            case 1: girisCikisKaydet(true); break;
            case 2: girisCikisKaydet(false); break;
            case 3: hareketleriListele(""); break;
            case 4: {
                string plaka = satirOku("Sorgulanacak Plaka: ");
                if (plaka.empty()) cout << "Hata: Plaka bos olamaz.\n";
                else hareketleriListele(plaka);
                break;
            }
            case 5: parktakileriListele(); break;
            default: cout << "Hatali secim.\n"; break;
        }
    }
}

void menuRaporlar() {
    while (true) {
        cout << "\n===== RAPORLAR =====\n"
             << " [1] Genel Istatistik\n"
             << " [2] Kisiye Ait Araclar (TC)\n"
             << " [0] Ana menuye don\n";
        int secim = secimOku("Secim: ");
        if (secim == 0) return;

        switch (secim) {
            case 1: genelIstatistik(); break;
            case 2: kisiyeAitAraclarRaporu(); break;
            default: cout << "Hatali secim.\n"; break;
        }
    }
}

void anaMenu() {
    while (true) {
        cout << "\n=== KAMPUS ARAC KAYIT VE TAKIP SISTEMI ===\n"
             << " [1] Personel Islemleri\n"
             << " [2] Ogrenci Islemleri\n"
             << " [3] Arac Islemleri\n"
             << " [4] Giris-Cikis Islemleri\n"
             << " [5] Raporlar\n"
             << " [0] Cikis\n";
        int secim = secimOku("Secim: ");

        switch (secim) {
            case 1: menuPersonel(); break;
            case 2: menuOgrenci(); break;
            case 3: menuArac(); break;
            case 4: menuGirisCikis(); break;
            case 5: menuRaporlar(); break;
            case 0: return;
            default: cout << "Hatali secim.\n"; break;
        }
    }
}

void sistemiTemizle() {
    for (Kisi* p : personeller) delete p;
    for (Kisi* o : ogrenciler)  delete o;
    for (Arac* a : araclar)     delete a;
    personeller.clear();
    ogrenciler.clear();
    araclar.clear();
    parkPlakalar.clear();
    renkSifirla();
    cout << "Bellek temizlendi, sistem kapatildi.\n";
}

// ----------------------------------------------------------
// MAIN
// ----------------------------------------------------------

int main() {
#ifdef _WIN32
    SetConsoleCP(1254);
    SetConsoleOutputCP(1254);

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        gVarsayilanRenk = csbi.wAttributes;
    }
#endif

    personelDosyasiniYukle();
    ogrenciDosyasiniYukle();
    aracDosyasiniYukle();
    parkDurumunuYukle();

    cout << "Veriler yuklendi -> Personel: " << personeller.size()
         << " | Ogrenci: " << ogrenciler.size()
         << " | Arac: " << araclar.size()
         << " | Parkta: " << parkPlakalar.size() << "\n";

    anaMenu();
    sistemiTemizle();
    return 0;
}
