#ifndef PERSONEL_H
#define PERSONEL_H

#include <iomanip>
#include <iostream>
#include "Kisi.h"

class Personel : public Kisi {
private:
    std::string personelNo; // Orn: P001
    std::string birim;
    std::string gorev;
    std::string iseBaslamaTarihi;

public:
    Personel(const std::string& _tc, const std::string& _ad, const std::string& _soyad,
             const std::string& _telefon, const std::string& _email,
             const std::string& _no, const std::string& _birim,
             const std::string& _gorev, const std::string& _tarih)
        : Kisi(_tc, _ad, _soyad, _telefon, _email),
          personelNo(_no), birim(_birim), gorev(_gorev), iseBaslamaTarihi(_tarih) {}

    // Sanal destructor (taban sinif pointeri ile guvenli silme icin)
    ~Personel() override = default;

    // Getter & Setter
    std::string getPersonelNo() const { return personelNo; }
    void setPersonelNo(const std::string& no) { personelNo = no; }

    std::string getBirim() const { return birim; }
    void setBirim(const std::string& _birim) { birim = _birim; }

    std::string getGorev() const { return gorev; }
    void setGorev(const std::string& _gorev) { gorev = _gorev; }

    std::string getIseBaslamaTarihi() const { return iseBaslamaTarihi; }
    void setIseBaslamaTarihi(const std::string& _tarih) { iseBaslamaTarihi = _tarih; }

    void yazdir() const override {
        std::cout << "\n===== PERSONEL BILGILERI =====\n"
                  << std::left
                  << "  " << std::setw(20) << "TC Kimlik No"       << ": " << tc << "\n"
                  << "  " << std::setw(20) << "Ad"                 << ": " << ad << "\n"
                  << "  " << std::setw(20) << "Soyad"              << ": " << soyad << "\n"
                  << "  " << std::setw(20) << "Telefon"            << ": " << telefon << "\n"
                  << "  " << std::setw(20) << "E-posta"            << ": " << email << "\n"
                  << "  " << std::setw(20) << "Personel No"        << ": " << personelNo << "\n"
                  << "  " << std::setw(20) << "Birim"              << ": " << birim << "\n"
                  << "  " << std::setw(20) << "Gorev"              << ": " << gorev << "\n"
                  << "  " << std::setw(20) << "Ise Baslama Tarihi" << ": " << iseBaslamaTarihi << "\n"
                  << "==============================\n";
    }

    // Format: TC|Ad|Soyad|Tel|Email|PersNo|Birim|Gorev|Tarih
    std::string dosyaStr() const override {
        return tc + "|" + ad + "|" + soyad + "|" + telefon + "|" + email + "|" +
               personelNo + "|" + birim + "|" + gorev + "|" + iseBaslamaTarihi;
    }

    std::string tur() const override {
        return "PERSONEL";
    }
};

#endif
