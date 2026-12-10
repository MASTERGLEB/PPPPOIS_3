#pragma once
#include "oshibki.h"
#include "resursy.h"
#include "zhivoe.h"
#include "rasteniya.h"

class Zhivotnoe : public Zhivoe {
protected:
    double skorost;
    double golod;
    int x;
    int y;
public:
    Zhivotnoe(string i, double v, double s) : Zhivoe(i, v), skorost(s), golod(0), x(0), y(0) {}
    void dvigaysya(int dx, int dy) { potratitEnergiyu(1); x += dx; y += dy; }
    void progolodaysya() { golod += 10; if (golod > 100) poluchiUron(10); }
    void poesh(double e) { if (e < 0) throw OshibkaEdy("otricatelnaya eda"); golod -= e; if (golod < 0) golod = 0; poluchiEnergiyu(e); }
    void zhivi() override { postarey(); progolodaysya(); }
    double kakGolod() const { return golod; }
    int gdeX() const { return x; }
    int gdeY() const { return y; }
    string opisanie() const override { return "Zhivotnoe " + imya + ", golod " + to_string(golod); }
};

class Travoyadnoe : public Zhivotnoe {
protected:
    double razmer;
    double shansUbezhat;
public:
    Travoyadnoe(string i, double v, double s, double r, double sh) : Zhivotnoe(i, v, s), razmer(r), shansUbezhat(sh) {}
    void eshRastenie(Rastenie& r) { if (!r.zhivLi()) throw OshibkaEdy("rastenie uzhe myortvoe"); r.poluchiUron(razmer * 5); poesh(razmer * 5); }
    bool ubegi() { return (rand() % 100) < shansUbezhat * 100; }
    double kakRazmer() const { return razmer; }
    string opisanie() const override { return "Travoyadnoe " + imya + ", razmer " + to_string(razmer); }
};

class Zayac : public Travoyadnoe {
protected:
    double dlinaUshei;
    double vysotaPryzhka;
public:
    Zayac(string i) : Travoyadnoe(i, 3, 5, 1, 0.6), dlinaUshei(10), vysotaPryzhka(1) {}
    void pryzhok(int dx) { dvigaysya(dx * 2, 0); }
    void zamri() { skorost = 0; }
    int predel() const override { return 10; }
    string opisanie() const override { return "Zayac " + imya + ", golod " + to_string(golod); }
    string zvuk() const override { return "fyr-fyr"; }
};

class Olen : public Travoyadnoe {
protected:
    int rogaVetvi;
    int stado;
public:
    Olen(string i) : Travoyadnoe(i, 120, 8, 4, 0.4), rogaVetvi(8), stado(5) {}
    void boday(Zhivoe& v) { v.poluchiUron(rogaVetvi * 3); }
    void zovyStado() { stado++; }
    int predel() const override { return 20; }
    string opisanie() const override { return "Olen " + imya + ", stado " + to_string(stado); }
    string zvuk() const override { return "rev"; }
};

class Bobr : public Travoyadnoe {
protected:
    double plotina;
    double zuby;
public:
    Bobr(string i) : Travoyadnoe(i, 25, 2, 2, 0.2), plotina(0), zuby(5) {}
    void stroiPlotinu(Voda& v) { v.dobavit(10); plotina += 1; }
    void grizi(Derevo& d) { d.poluchiUron(zuby); }
    int predel() const override { return 15; }
    string opisanie() const override { return "Bobr " + imya + ", plotina " + to_string(plotina); }
    string zvuk() const override { return "pleschet"; }
};

class Karas : public Zhivotnoe {
protected:
    double cheshuya;
    int stayka;
public:
    Karas(string i) : Zhivotnoe(i, 0.5, 2), cheshuya(5), stayka(10) {}
    void pryachsya() { skorost += 1; }
    void metayIkru() { stayka += 100; }
    int predel() const override { return 8; }
    string opisanie() const override { return "Karas " + imya + ", stayka " + to_string(stayka); }
};

class Ryba : public Zhivotnoe {
protected:
    double glubina;
    int plavniki;
public:
    Ryba(string i) : Zhivotnoe(i, 1, 3), glubina(1), plavniki(5) {}
    void plyvi(Voda& v) { if (v.skolko() < 1) throw OshibkaVody("net vody dlya ryby"); x += 1; }
    void nyrni(double g) { glubina += g; }
    int predel() const override { return 10; }
    string opisanie() const override { return "Ryba " + imya + ", glubina " + to_string(glubina); }
    string zvuk() const override { return "bul-bul"; }
};

class Shchuka : public Ryba {
protected:
    int zuby;
    bool zasada;
public:
    Shchuka(string i) : Ryba(i), zuby(100), zasada(false) {}
    void atakuy(Karas& k) { if (!k.zhivLi()) throw OshibkaEdy("karas uzhe myortv"); k.umri(); poesh(30); }
    void zhdiVZasade() { zasada = true; }
    string opisanie() const override { return "Shchuka " + imya + ", zuby " + to_string(zuby); }
};

class Ptitsa : public Zhivotnoe {
protected:
    double razmahKrylev;
    double vysotaPoleta;
public:
    Ptitsa(string i, double r) : Zhivotnoe(i, 1, 10), razmahKrylev(r), vysotaPoleta(0) {}
    void leti(double h) { potratitEnergiyu(h / 10); vysotaPoleta = h; }
    void sadis() { vysotaPoleta = 0; }
    int predel() const override { return 12; }
    string opisanie() const override { return "Ptitsa " + imya + ", vysota " + to_string(vysotaPoleta); }
    string zvuk() const override { return "chik-chirik"; }
};

class Utka : public Ptitsa {
protected:
    int perya;
    double vodoplavanie;
public:
    Utka(string i) : Ptitsa(i, 0.8), perya(5000), vodoplavanie(1) {}
    void plyvi(Voda& v) { v.zagryaznit(0.1); }
    void nyrni() { vysotaPoleta = -1; }
    string opisanie() const override { return "Utka " + imya + ", perev " + to_string(perya); }
    string zvuk() const override { return "kria"; }
};

class Nasekomoe : public Zhivotnoe {
protected:
    int kryl;
    int kolonia;
public:
    Nasekomoe(string i, int k) : Zhivotnoe(i, 0.01, 3), kryl(k), kolonia(1) {}
    void letaiBlizko() { dvigaysya(1, 1); }
    void razmnozhaysya() { kolonia += 10; }
    int predel() const override { return 2; }
    string opisanie() const override { return "Nasekomoe " + imya + ", kolonia " + to_string(kolonia); }
    string zvuk() const override { return "zhzhzh"; }
};

class Pchela : public Nasekomoe {
protected:
    double med;
    bool zhalo;
public:
    Pchela(string i) : Nasekomoe(i, 2), med(0), zhalo(true) {}
    void opylyay(Cvetok& c) { c.opylit(); med += c.otdayNektar(); }
    void zhalit(Zhivoe& z) { zhalo = false; z.poluchiUron(1); umri(); }
    string opisanie() const override { return "Pchela " + imya + ", med " + to_string(med); }
};

class Muravei : public Nasekomoe {
protected:
    double noshaGruz;
    int muraveynik;
public:
    Muravei(string i) : Nasekomoe(i, 0), noshaGruz(0), muraveynik(1) {}
    void nesiGruz(double g) { noshaGruz += g; }
    void stroiMuraveynik() { muraveynik++; }
    string opisanie() const override { return "Muravei " + imya + ", gruz " + to_string(noshaGruz); }
};

class Hischnik : public Zhivotnoe {
protected:
    double sila;
    double instinkt;
public:
    Hischnik(string i, double v, double s, double si, double in) : Zhivotnoe(i, v, s), sila(si), instinkt(in) {}
    bool ohotitsya(Travoyadnoe& z) {
        if (!z.zhivLi()) throw OshibkaEdy("zhertva uzhe myortva");
        if (z.ubegi()) return false;
        z.umri();
        poesh(z.kakRazmer() * 10);
        return true;
    }
    void vyslezhivay(Travoyadnoe& z) { if (!z.zhivLi()) throw OshibkaPoiska("net sledov zhertvy " + z.kto()); instinkt += 1; }
    string opisanie() const override { return "Hischnik " + imya + ", sila " + to_string(sila); }
};

class Volk : public Hischnik {
protected:
    int staya;
    bool voy;
public:
    Volk(string i) : Hischnik(i, 40, 9, 8, 5), staya(5), voy(false) {}
    void vyi() { voy = true; }
    void sobreiStayu(Volk& drugoy) { staya += drugoy.staya; }
    int predel() const override { return 14; }
    string opisanie() const override { return "Volk " + imya + ", staya " + to_string(staya); }
    string zvuk() const override { return "au-u-u"; }
};

class Lisa : public Hischnik {
protected:
    double hvost;
    double hitrost;
public:
    Lisa(string i) : Hischnik(i, 8, 7, 4, 7), hvost(0.5), hitrost(9) {}
    void pryachsya() { skorost += 1; }
    void kopayNoru() { potratitEnergiyu(5); }
    int predel() const override { return 12; }
    string opisanie() const override { return "Lisa " + imya + ", hitrost " + to_string(hitrost); }
    string zvuk() const override { return "tyaf"; }
};

class Medved : public Hischnik {
protected:
    bool spyachka;
    double kogti;
public:
    Medved(string i) : Hischnik(i, 300, 5, 20, 4), spyachka(false), kogti(10) {}
    void zasnut() { spyachka = true; }
    void prosnis() { spyachka = false; }
    void lovyRybu(Ryba& r) { if (!r.zhivLi()) throw OshibkaEdy("ryba uzhe myortva"); r.umri(); poesh(40); }
    int predel() const override { return 30; }
    string opisanie() const override { return "Medved " + imya + ", kogti " + to_string(kogti); }
    string zvuk() const override { return "rrr"; }
};

class Sova : public Hischnik {
protected:
    double razmahKrylev;
    bool nochnaya;
public:
    Sova(string i) : Hischnik(i, 2, 10, 3, 8), razmahKrylev(1.2), nochnaya(true) {}
    void letayNochyu() { potratitEnergiyu(2); }
    void povernuGolovu() { instinkt += 0.5; }
    int predel() const override { return 25; }
    string opisanie() const override { return "Sova " + imya + ", razmah " + to_string(razmahKrylev); }
    string zvuk() const override { return "uhu"; }
};
