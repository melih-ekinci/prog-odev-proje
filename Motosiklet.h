#ifndef MOTOSIKLET_H
#define MOTOSIKLET_H

#include <iomanip>
#include <iostream>
#include "Arac.h"

class Motosiklet : public Arac {
private:
    int motorHacmi;   // cc
    std::string tipi; // Naked / Sport / Touring / Scooter

public:
    Motosiklet(const std::string& _plaka, const std::string& _tc, const std::string& _marka,
               const std::string& _model, const std::string& _renk, int _yil,
               const std::string& _tip, int _hacim, const std::string& _mTip)
        : Arac(_plaka, _tc, _marka, _model, _renk, _yil, _tip),
          motorHacmi(_hacim), tipi(_mTip) {}

    ~Motosiklet() override = default;

    int getMotorHacmi() const { return motorHacmi; }
    void setMotorHacmi(int h) { motorHacmi = h; }

    std::string getMotosikletTipi() const { return tipi; }
    void setMotosikletTipi(const std::string& t) { tipi = t; }

    void yazdir() const override {
        std::cout << std::left
                  << "  " << std::setw(20) << "Plaka"           << ": " << plaka << "\n"
                  << "  " << std::setw(20) << "Tip"             << ": " << tip << "\n"
                  << "  " << std::setw(20) << "Marka"           << ": " << marka << "\n"
                  << "  " << std::setw(20) << "Model"           << ": " << model << "\n"
                  << "  " << std::setw(20) << "Renk"            << ": " << renk << "\n"
                  << "  " << std::setw(20) << "Yil"             << ": " << yil << "\n"
                  << "  " << std::setw(20) << "Motor Hacmi"     << ": " << motorHacmi << " cc\n"
                  << "  " << std::setw(20) << "Motosiklet Tipi" << ": " << tipi << "\n"
                  << "  " << std::setw(20) << "Sahip TC"        << ": " << sahipTc << "\n";
    }

    // Format: MOTOSIKLET|Plaka|TC|Marka|Model|Renk|Yil|MotorHacmi|Tipi
    std::string dosyaStr() const override {
        return "MOTOSIKLET|" + ortakAlanlarStr() + "|" +
               std::to_string(motorHacmi) + "|" + tipi;
    }
};

#endif
