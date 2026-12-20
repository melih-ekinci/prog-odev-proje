#ifndef KISI_H
#define KISI_H

#include <string>

class Kisi {
protected:
    std::string tc;
    std::string ad;
    std::string soyad;
    std::string telefon;
    std::string email;

public:
    Kisi(const std::string& _tc, const std::string& _ad, const std::string& _soyad,
         const std::string& _telefon, const std::string& _email)
        : tc(_tc), ad(_ad), soyad(_soyad), telefon(_telefon), email(_email) {}

    virtual ~Kisi() = default;

    // Getter & Setter
    std::string getTc() const { return tc; }
    void setTc(const std::string& _tc) { tc = _tc; }

    std::string getAd() const { return ad; }
    void setAd(const std::string& _ad) { ad = _ad; }

    std::string getSoyad() const { return soyad; }
    void setSoyad(const std::string& _soyad) { soyad = _soyad; }

    std::string getTelefon() const { return telefon; }
    void setTelefon(const std::string& _telefon) { telefon = _telefon; }

    std::string getEmail() const { return email; }
    void setEmail(const std::string& _email) { email = _email; }

    // Saf sanal fonksiyonlar
    virtual void yazdir() const = 0;
    virtual std::string dosyaStr() const = 0;
    virtual std::string tur() const = 0;
};

#endif
