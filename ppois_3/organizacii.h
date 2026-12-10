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
#include "lyudi.h"

class Otchet {
protected:
    string zagolovok;
    vector<string> stroki;
    Chelovek* avtor;
public:
    Otchet(string z, Chelovek* a) : zagolovok(z), avtor(a) {}
    void dobavStroku(string s) { stroki.push_back(s); }
    void pechatay() const { cout << zagolovok << " (avtor: " << avtor->kto() << ")" << endl; for (const string& s : stroki) cout << "  - " << s << endl; }
    int skolkoStrok() const { return stroki.size(); }
};

class Prognoz {
protected:
    Klimat* klimat;
    int dney;
    double tochnost;
public:
    Prognoz(Klimat* k, int d, double t) : klimat(k), dney(d), tochnost(t) {}
    string schitay() const { return "cherez " + to_string(dney) + " dney temperatura " + to_string(klimat->kakayTemperatura() + dney * 0.1); }
    void utochni(double t) { if (t > 1) throw OshibkaTemperatury("tochnost bolshe edinitsy"); tochnost = t; }
};

class Laboratoriya {
protected:
    string nazvanie;
    vector<Ekolog*> ekologi;
    double byudzhet;
public:
    Laboratoriya(string n, double b) : nazvanie(n), byudzhet(b) {}
    void naniy(Ekolog* e) { ekologi.push_back(e); }
    void zakupi(double x) { if (x > byudzhet) throw OshibkaDeneg("ne hvataet byudzheta"); byudzhet -= x; }
    void polichiDengi(double x) { byudzhet += x; }
    int skolkoEkologov() const { return ekologi.size(); }
};

class Fond {
protected:
    string nazvanie;
    double dengi;
public:
    Fond(string n, double d) : nazvanie(n), dengi(d) {}
    void pozhertvuy(double x) { dengi += x; }
    void vydelyayGrant(Laboratoriya& l, double x) { if (x > dengi) throw OshibkaDeneg("v fonde net deneg"); dengi -= x; l.polichiDengi(x); }
    double skolkoDeneg() const { return dengi; }
};

class Zapovednik {
protected:
    string nazvanie;
    double ploshad;
    vector<Biom*> biomy;
    vector<Lesnik*> lesniki;
public:
    Zapovednik(string n, double p) : nazvanie(n), ploshad(p) {}
    void dobavBiom(Biom* b) { biomy.push_back(b); }
    void naniyLesnika(Lesnik* l) { lesniki.push_back(l); }
    int skolkoBiomov() const { return biomy.size(); }
    int skolkoLesnikov() const { return lesniki.size(); }
};
