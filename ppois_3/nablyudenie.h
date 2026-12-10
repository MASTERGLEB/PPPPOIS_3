#pragma once
#include "oshibki.h"
#include "resursy.h"
#include "zhivoe.h"
#include "rasteniya.h"
#include "zhivotnye.h"
#include "pogoda.h"
#include "zagryaznenie.h"
#include "biomy.h"

class Datchik {
protected:
    string nazvanie;
    double znachenie;
    double tochnost;
public:
    Datchik(string n, double t) : nazvanie(n), znachenie(0), tochnost(t) {}
    void izmeriVodu(Voda& v) { znachenie = v.kakayChistota() * tochnost; }
    void izmeriVozduh(Vozduh& v) { znachenie = v.kakayChistota() * tochnost; }
    void kalibruy(double t) { if (t <= 0) throw OshibkaTemperatury("tochnost dolzhna byt polozhitelnoi"); tochnost = t; }
    double kakoeZnachenie() const { return znachenie; }
};

class Zhurnal {
protected:
    string nazvanie;
    vector<string> zapisi;
    unsigned maxZapisey;
public:
    Zhurnal(string n, unsigned m) : nazvanie(n), maxZapisey(m) {}
    void zapishi(string s) { if (zapisi.size() >= maxZapisey) zapisi.erase(zapisi.begin()); zapisi.push_back(s); }
    void pokazhi() const { for (const string& s : zapisi) cout << "  > " << s << endl; }
    void ochisti() { zapisi.clear(); }
    int skolkoZapisey() const { return zapisi.size(); }
};

class Populyaciya {
protected:
    string vid;
    vector<Zhivoe*> osobi;
    unsigned maxChislo;
public:
    Populyaciya(string v, unsigned m) : vid(v), maxChislo(m) {}
    void dobav(Zhivoe* z) { if (osobi.size() >= maxChislo) throw OshibkaMesta("populyaciya perepolnena: " + vid); osobi.push_back(z); }
    int chislo() const { return osobi.size(); }
    Zhivoe* naydi(string imya) { for (Zhivoe* z : osobi) if (z->kto() == imya) return z; throw OshibkaPoiska("ne naydeno: " + imya); }
    double sredniyVozrast() const { if (osobi.empty()) return 0; double s = 0; for (Zhivoe* z : osobi) s += z->kakVozrast(); return s / osobi.size(); }
};

class CepPitaniya {
protected:
    string nazvanie;
    vector<Zhivoe*> zvenya;
    double poteri;
public:
    CepPitaniya(string n) : nazvanie(n), poteri(0.9) {}
    void dobavZveno(Zhivoe* z) { zvenya.push_back(z); }
    void perediEnergiyu(double e) { for (Zhivoe* z : zvenya) { z->poluchiEnergiyu(e); e *= (1 - poteri); } }
    string pokazhi() const { string s = nazvanie + ": "; for (Zhivoe* z : zvenya) s += z->kto() + " -> "; return s + "konec"; }
};

class Sezon {
protected:
    string nazvanie;
    int nomer;
    int dlinaDney;
public:
    Sezon() : nazvanie("vesna"), nomer(0), dlinaDney(90) {}
    void sleduyuschiy() { string imena[4] = {"vesna", "leto", "osen", "zima"}; nomer = (nomer + 1) % 4; nazvanie = imena[nomer]; }
    string kakoy() const { return nazvanie; }
    bool zimaLi() const { return nomer == 3; }
};

class Klimat {
protected:
    double srednyayaTemperatura;
    double osadki;
    Pogoda* tekushaya;
public:
    Klimat(double t, double o) : srednyayaTemperatura(t), osadki(o), tekushaya(0) {}
    ~Klimat() { delete tekushaya; }
    void smeniPogodu(Pogoda* p) { delete tekushaya; tekushaya = p; }
    void deystvuy(Voda& v, Pochva& p) { if (!tekushaya) throw OshibkaPoiska("pogoda ne zadana"); tekushaya->vliyayNa(v, p); }
    void potoplei(double x) { srednyayaTemperatura += x; }
    void poholodai(double x) { srednyayaTemperatura -= x; }
    double kakayTemperatura() const { return srednyayaTemperatura; }
    Pogoda* kakayPogoda() { return tekushaya; }
};
