#ifndef OGRENCI_H
#define OGRENCI_H

#include <iomanip>
#include <iostream>
#include "Kisi.h"

class Ogrenci : public Kisi {
private:
    std::string ogrenciNo;
    std::string bolum;
    std::string fakulte;
    std::string kayitTarihi;
    int sinif; // 1, 2, 3 veya 4

public:
    Ogrenci(const std::string& _tc, const std::string& _ad, const std::string& _soyad,
            const std::string& _telefon, const std::string& _email,
            const std::string& _no, const std::string& _bolum,
            const std::string& _fakulte, const std::string& _tarih, int _sinif)
        : Kisi(_tc, _ad, _soyad, _telefon, _email),
          ogrenciNo(_no), bolum(_bolum), fakulte(_fakulte),
          kayitTarihi(_tarih), sinif(_sinif) {}

    ~Ogrenci() override = default;

    // Getter & Setter
    std::string getOgrenciNo() const { return ogrenciNo; }
    void setOgrenciNo(const std::string& v) { ogrenciNo = v; }

    std::string getBolum() const { return bolum; }
    void setBolum(const std::string& v) { bolum = v; }

    std::string getFakulte() const { return fakulte; }
    void setFakulte(const std::string& v) { fakulte = v; }

    std::string getKayitTarihi() const { return kayitTarihi; }
    void setKayitTarihi(const std::string& v) { kayitTarihi = v; }

    int getSinif() const { return sinif; }
    void setSinif(int v) { sinif = v; }

    void yazdir() const override {
        std::cout << "\n===== OGRENCI BILGILERI =====\n"
                  << std::left
                  << "  " << std::setw(20) << "TC Kimlik No" << ": " << tc << "\n"
                  << "  " << std::setw(20) << "Ad"           << ": " << ad << "\n"
                  << "  " << std::setw(20) << "Soyad"        << ": " << soyad << "\n"
                  << "  " << std::setw(20) << "Telefon"      << ": " << telefon << "\n"
                  << "  " << std::setw(20) << "E-posta"      << ": " << email << "\n"
                  << "  " << std::setw(20) << "Ogrenci No"   << ": " << ogrenciNo << "\n"
                  << "  " << std::setw(20) << "Bolum"        << ": " << bolum << "\n"
                  << "  " << std::setw(20) << "Fakulte"      << ": " << fakulte << "\n"
                  << "  " << std::setw(20) << "Kayit Tarihi" << ": " << kayitTarihi << "\n"
                  << "  " << std::setw(20) << "Sinif"        << ": " << sinif << "\n"
                  << "=============================\n";
    }

    // Format: TC|Ad|Soyad|Tel|Email|OgrNo|Bolum|Fak|Tarih|Sinif
    std::string dosyaStr() const override {
        return tc + "|" + ad + "|" + soyad + "|" + telefon + "|" + email + "|" +
               ogrenciNo + "|" + bolum + "|" + fakulte + "|" + kayitTarihi + "|" +
               std::to_string(sinif);
    }

    std::string tur() const override {
        return "OGRENCI";
    }
};

#endif
