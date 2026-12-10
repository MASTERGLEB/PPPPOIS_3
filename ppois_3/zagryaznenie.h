#pragma once
#include "oshibki.h"
#include "resursy.h"
#include "zhivoe.h"
#include "rasteniya.h"
#include "zhivotnye.h"
#include "pogoda.h"

class Zagryaznenie {
protected:
    string istochnik;
    double kolichestvo;
public:
    Zagryaznenie(string i, double k) : istochnik(i), kolichestvo(k) { if (k < 0) throw OshibkaZagryazneniya("kolichestvo ne mozhet byt otricatelnym"); }
    virtual ~Zagryaznenie() {}
    virtual void otravi(Voda& v, Pochva& p, Vozduh& vz) = 0;
    void proverka() const { if (kolichestvo > 1000) throw OshibkaZagryazneniya("zagryaznenie slishkom bolshoe: " + istochnik); }
    void ubavit(double x) { kolichestvo -= x; if (kolichestvo < 0) kolichestvo = 0; }
    double kakoeKolichestvo() const { return kolichestvo; }
};

class Othody : public Zagryaznenie {
protected:
    string vid;
    double tonny;
public:
    Othody(string v, double t) : Zagryaznenie("svalka", t * 10), vid(v), tonny(t) {}
    void otravi(Voda& v, Pochva& p, Vozduh& vz) override { proverka(); p.podkislit(kolichestvo / 100); v.zagryaznit(kolichestvo / 20); }
    void utiliziruy() { kolichestvo = 0; tonny = 0; }
};

class Vybros : public Zagryaznenie {
protected:
    string gaz;
    double trubaVysota;
public:
    Vybros(string g, double k) : Zagryaznenie("zavod", k), gaz(g), trubaVysota(50) {}
    void otravi(Voda& v, Pochva& p, Vozduh& vz) override { proverka(); vz.zagryaznit(kolichestvo / 10); }
    void filtruy(double e) { ubavit(e); }
};

class NeftPyatno : public Zagryaznenie {
protected:
    double ploshad;
    double tolshina;
public:
    NeftPyatno(double p, double k) : Zagryaznenie("tanker", k), ploshad(p), tolshina(0.1) {}
    void otravi(Voda& v, Pochva& p, Vozduh& vz) override { proverka(); v.zagryaznit(kolichestvo / 5); }
    void sobirayNeft(double x) { ubavit(x); ploshad -= 1; }
};
