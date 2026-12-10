#pragma once
#include "oshibki.h"
#include "resursy.h"
#include "zhivoe.h"
#include "rasteniya.h"
#include "zhivotnye.h"
#include "pogoda.h"
#include "zagryaznenie.h"

class Biom {
protected:
    string nazvanie;
    double ploshad;
    double temperatura;
    vector<Zhivoe*> zhiteli;
    unsigned maxZhiteley;
public:
    Biom(string n, double p, double t, unsigned m) : nazvanie(n), ploshad(p), temperatura(t), maxZhiteley(m) {}
    virtual ~Biom() { for (Zhivoe* z : zhiteli) delete z; }
    void dobavit(Zhivoe* z) { if (zhiteli.size() >= maxZhiteley) { delete z; throw OshibkaMesta("v biome net mesta: " + nazvanie); } zhiteli.push_back(z); }
    void shag() { for (Zhivoe* z : zhiteli) if (z->zhivLi()) z->zhivi(); osobennost(); }
    void ochistiMyortvyh() { vector<Zhivoe*> zhivye; for (Zhivoe* z : zhiteli) { if (z->zhivLi()) zhivye.push_back(z); else delete z; } zhiteli = zhivye; }
    int skolkoZhivyh() const { int k = 0; for (Zhivoe* z : zhiteli) if (z->zhivLi()) k++; return k; }
    void pokazhiZhiteley() const { for (Zhivoe* z : zhiteli) cout << "  " << z->opisanie() << " [" << (z->zhivLi() ? "zhiv" : "mertv") << "] " << z->zvuk() << endl; }
    string kakoeImya() const { return nazvanie; }
    vector<Zhivoe*>& kakieZhiteli() { return zhiteli; }
    virtual string vid() const = 0;
    virtual void osobennost() = 0;
};

class Les : public Biom {
protected:
    double gustota;
    int vozrastLesa;
public:
    Les(string n, double p, double g) : Biom(n, p, 15, 50), gustota(g), vozrastLesa(0) {}
    void rubka(double x) { if (x > gustota) throw OshibkaPlosadi("v lesu stolko net"); gustota -= x; }
    void posadka(double x) { gustota += x; }
    void osobennost() override { gustota += 0.01; vozrastLesa++; }
    string vid() const override { return "Les"; }
};

class Ozero : public Biom {
protected:
    double glubina;
    Voda voda;
public:
    Ozero(string n, double p, double g) : Biom(n, p, 10, 30), glubina(g), voda(1000, 90, 12) {}
    void napolni(double x) { voda.dobavit(x); }
    void osobennost() override { voda.ochistit(1); }
    Voda& kakayVoda() { return voda; }
    string vid() const override { return "Ozero"; }
};

class Luga : public Biom {
protected:
    double travostoy;
    Pochva pochva;
public:
    Luga(string n, double p) : Biom(n, p, 18, 40), travostoy(1), pochva(70, 7, 50) {}
    void pokos() { travostoy = 0.1; }
    void osobennost() override { pochva.udobrit(1); travostoy += 0.1; }
    string vid() const override { return "Luga"; }
};

class Boloto : public Biom {
protected:
    double torf;
    Voda voda;
public:
    Boloto(string n, double p) : Biom(n, p, 8, 20), torf(0), voda(300, 60, 8) {}
    void osushi(double x) { voda.ubrat(x); }
    void osobennost() override { torf += 1; }
    string vid() const override { return "Boloto"; }
};

class Pustynya : public Biom {
protected:
    double pesok;
    double zhara;
public:
    Pustynya(string n, double p) : Biom(n, p, 40, 10), pesok(100), zhara(45) {}
    void ostudi(double x) { zhara -= x; temperatura -= x; }
    void osobennost() override { pesok += 1; }
    string vid() const override { return "Pustynya"; }
};

class Tundra : public Biom {
protected:
    double merzlota;
    Mokh* mokh;
public:
    Tundra(string n, double p) : Biom(n, p, -10, 15), merzlota(90), mokh(0) {}
    void rastayi(double x) { merzlota -= x; if (merzlota < 0) throw OshibkaTemperatury("merzlota ischezla"); }
    void osobennost() override { merzlota -= 0.1; }
    string vid() const override { return "Tundra"; }
};

class Pozhar {
protected:
    double sila;
    double zona;
    bool potushen;
public:
    Pozhar(double s, double z) : sila(s), zona(z), potushen(false) {}
    void rasprostranis(Les& l) { if (potushen) throw OshibkaPlosadi("pozhar uzhe potushen"); l.rubka(sila); zona += 1; }
    void tushi(Voda& v) { v.ubrat(sila * 2); sila = 0; potushen = true; }
    bool potushenLi() const { return potushen; }
};
