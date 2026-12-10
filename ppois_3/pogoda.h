#pragma once
#include "oshibki.h"
#include "resursy.h"
#include "zhivoe.h"
#include "rasteniya.h"
#include "zhivotnye.h"

class Pogoda {
protected:
    string nazvanie;
    double temperatura;
    double vlazhnost;
public:
    Pogoda(string n, double t, double v) : nazvanie(n), temperatura(t), vlazhnost(v) {}
    virtual ~Pogoda() {}
    virtual void vliyayNa(Voda& v, Pochva& p) = 0;
    void izmeni(double t) { temperatura += t; }
    double kakayTemperatura() const { return temperatura; }
    string kakoe() const { return nazvanie; }
};

class Solnce : public Pogoda {
protected:
    double yarkost;
public:
    Solnce(double y) : Pogoda("solnce", 30, 20), yarkost(y) {}
    void vliyayNa(Voda& v, Pochva& p) override { v.nagret(yarkost / 10); p.osushit(yarkost / 5); }
    void svetit(Svet& s) { s.usilit(yarkost); }
};

class Dozhd : public Pogoda {
protected:
    double sila;
    double dlitelnost;
public:
    Dozhd(double s, double d) : Pogoda("dozhd", 12, 90), sila(s), dlitelnost(d) {}
    void vliyayNa(Voda& v, Pochva& p) override { v.dobavit(sila * dlitelnost); p.uvlazhnit(sila); }
    void promoyVozduh(Vozduh& vz) { vz.ochistit(sila); }
};

class Veter : public Pogoda {
protected:
    double skorost;
    string napravlenie;
public:
    Veter(double s, string n) : Pogoda("veter", 15, 40), skorost(s), napravlenie(n) {}
    void vliyayNa(Voda& v, Pochva& p) override { v.ohladit(skorost / 10); p.osushit(skorost / 2); }
    void razgoniVozduh(Vozduh& vz) { vz.ochistit(skorost); }
};

class Sneg : public Pogoda {
protected:
    double tolshina;
    double plotnost;
public:
    Sneg(double t, double p) : Pogoda("sneg", -5, 70), tolshina(t), plotnost(p) {}
    void vliyayNa(Voda& v, Pochva& p) override { v.ohladit(tolshina / 10); p.uvlazhnit(tolshina / 2); }
    void taet(Voda& v) { v.dobavit(tolshina * plotnost / 100); tolshina = 0; }
};
