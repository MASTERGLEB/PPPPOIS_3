#pragma once
#include "oshibki.h"
#include "resursy.h"
#include "zhivoe.h"
#include "rasteniya.h"
#include "zhivotnye.h"
#include "pogoda.h"
#include "zagryaznenie.h"
#include "biomy.h"
#include "nablyudenie.h"

class Chelovek {
protected:
    string imya;
    int vozrast;
    double ustalost;
public:
    Chelovek(string i, int v) : imya(i), vozrast(v), ustalost(0) { if (v < 0) throw OshibkaVozrasta("vozrast ne mozhet byt otricatelnym"); }
    virtual ~Chelovek() {}
    void rabotay() { ustalost += 10; }
    void otdyhay() { ustalost -= 10; if (ustalost < 0) ustalost = 0; }
    string kto() const { return imya; }
    virtual string professiya() const { return "chelovek"; }
};

class Ekolog : public Chelovek {
protected:
    int issledovaniya;
    string specializaciya;
public:
    Ekolog(string i, int v) : Chelovek(i, v), issledovaniya(0), specializaciya("voda") {}
    void izmeriVodu(Voda& v, Datchik& d) { d.izmeriVodu(v); issledovaniya++; }
    void izuchiPopulyaciyu(Populyaciya& p) { if (p.chislo() == 0) throw OshibkaPoiska("populyaciya pusta"); issledovaniya++; }
    string professiya() const override { return "ekolog"; }
};

class Lesnik : public Chelovek {
protected:
    string uchastok;
    int posazheno;
public:
    Lesnik(string i, int v) : Chelovek(i, v), uchastok("sever"), posazheno(0) {}
    void sazhay(Les& l) { l.posadka(1); posazheno++; }
    void ohranyay(Les& l) { l.posadka(0.1); }
    string professiya() const override { return "lesnik"; }
};

class Brakonier : public Chelovek {
protected:
    double shtraf;
    int dobycha;
public:
    Brakonier(string i, int v) : Chelovek(i, v), shtraf(0), dobycha(0) {}
    void strelyay(Zhivotnoe& z) { if (!z.zhivLi()) throw OshibkaZdorovya("zhivotnoe uzhe myortvoe"); z.umri(); dobycha++; shtraf += 1000; }
    void platiShtraf() { shtraf = 0; }
    string professiya() const override { return "brakonier"; }
};

class Turist : public Chelovek {
protected:
    double musor;
    string marshrut;
public:
    Turist(string i, int v) : Chelovek(i, v), musor(0), marshrut("tropa") {}
    void ostavMusor(Pochva& p) { musor += 1; p.podkislit(0.1); }
    void uberiMusor() { musor = 0; }
    string professiya() const override { return "turist"; }
};
