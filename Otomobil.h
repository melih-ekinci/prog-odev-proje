#ifndef OTOMOBIL_H
#define OTOMOBIL_H

#include <iomanip>
#include <iostream>
#include "Arac.h"

class Otomobil : public Arac {
private:
    int kapiSayisi;
    std::string yakitTipi; // Benzin / Dizel / Elektrik / Hibrit

public:
    Otomobil(const std::string& _plaka, const std::string& _tc, const std::string& _marka,
             const std::string& _model, const std::string& _renk, int _yil,
             const std::string& _tip, int _kapiSayisi, const std::string& _yakitTipi)
        : Arac(_plaka, _tc, _marka, _model, _renk, _yil, _tip),
          kapiSayisi(_kapiSayisi), yakitTipi(_yakitTipi) {}

    ~Otomobil() override = default;

    int getKapiSayisi() const { return kapiSayisi; }
    void setKapiSayisi(int s) { kapiSayisi = s; }

    std::string getYakitTipi() const { return yakitTipi; }
    void setYakitTipi(const std::string& t) { yakitTipi = t; }

    void yazdir() const override {
        std::cout << std::left
                  << "  " << std::setw(20) << "Plaka"       << ": " << plaka << "\n"
                  << "  " << std::setw(20) << "Tip"         << ": " << tip << "\n"
                  << "  " << std::setw(20) << "Marka"       << ": " << marka << "\n"
                  << "  " << std::setw(20) << "Model"       << ": " << model << "\n"
                  << "  " << std::setw(20) << "Renk"        << ": " << renk << "\n"
                  << "  " << std::setw(20) << "Yil"         << ": " << yil << "\n"
                  << "  " << std::setw(20) << "Kapi Sayisi" << ": " << kapiSayisi << "\n"
                  << "  " << std::setw(20) << "Yakit Tipi"  << ": " << yakitTipi << "\n"
                  << "  " << std::setw(20) << "Sahip TC"    << ": " << sahipTc << "\n";
    }

    // Format: OTOMOBIL|Plaka|TC|Marka|Model|Renk|Yil|KapiSayisi|YakitTipi
    std::string dosyaStr() const override {
        return "OTOMOBIL|" + ortakAlanlarStr() + "|" +
               std::to_string(kapiSayisi) + "|" + yakitTipi;
    }
};

#endif
