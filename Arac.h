#ifndef ARAC_H
#define ARAC_H

#include <cctype>
#include <string>

class Arac {
protected:
    std::string plaka;
    std::string sahipTc;
    std::string marka;
    std::string model;
    std::string renk;
    int yil;
    std::string tip; // OTOMOBIL veya MOTOSIKLET

public:
    Arac(const std::string& _plaka, const std::string& _tc, const std::string& _marka,
         const std::string& _model, const std::string& _renk, int _yil,
         const std::string& _tip)
        : sahipTc(_tc), marka(_marka), model(_model),
          renk(_renk), yil(_yil), tip(_tip) {
        setPlaka(_plaka); // Her durumda buyuk harfe cevir
    }

    virtual ~Arac() = default;

    // Getter & Setter
    std::string getPlaka() const { return plaka; }
    void setPlaka(const std::string& _p) {
        plaka = _p;
        for (size_t i = 0; i < plaka.size(); ++i) {
            plaka[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(plaka[i])));
        }
    }

    std::string getSahipTc() const { return sahipTc; }
    void setSahipTc(const std::string& _tc) { sahipTc = _tc; }

    std::string getMarka() const { return marka; }
    void setMarka(const std::string& m) { marka = m; }

    std::string getModel() const { return model; }
    void setModel(const std::string& m) { model = m; }

    std::string getRenk() const { return renk; }
    void setRenk(const std::string& r) { renk = r; }

    int getYil() const { return yil; }
    void setYil(int y) { yil = y; }

    std::string getTip() const { return tip; }
    void setTip(const std::string& _t) { tip = _t; }

    std::string ortakAlanlarStr() const {
        return plaka + "|" + sahipTc + "|" + marka + "|" + model + "|" +
               renk + "|" + std::to_string(yil);
    }

    // Saf sanal fonksiyonlar
    virtual void yazdir() const = 0;
    virtual std::string dosyaStr() const = 0;
};

#endif
