#pragma once
#include "oshibki.h"
#include "resursy.h"
#include "zhivoe.h"

class Rastenie : public Zhivoe {
protected:
    double vysota;
    int listya;
    double silaFotosinteza;
public:
    Rastenie(string i, double v, int l, double s) : Zhivoe(i, 1), vysota(v), listya(l), silaFotosinteza(s) {}
    void fotosintez(Svet& s) { poluchiEnergiyu(s.kakayYarkost() * silaFotosinteza / 100); }
    void vyrasti(Pochva& p) { p.istoschit(1); vysota += 0.1; listya++; }
    void zhivi() override { postarey(); vysota += 0.05; }
    string opisanie() const override { return "Rastenie " + imya + ", vysota " + to_string(vysota); }
};

class Derevo : public Rastenie {
protected:
    double tolshinaStvola;
    int vetki;
    double tenb;
public:
    Derevo(string i) : Rastenie(i, 5, 100, 2), tolshinaStvola(0.5), vetki(20), tenb(10) {}
    double davayTenb() const { return tenb; }
    void sbrosLisya() { listya = 0; }
    void utolsti() { tolshinaStvola += 0.01; }
    int predel() const override { return 200; }
    string opisanie() const override { return "Derevo " + imya + ", vetok " + to_string(vetki); }
    string zvuk() const override { return "shelest"; }
};

class Kust : public Rastenie {
protected:
    int yagody;
    bool kolyuchki;
public:
    Kust(string i) : Rastenie(i, 1, 30, 1), yagody(0), kolyuchki(true) {}
    void sozrevay() { yagody += 5; }
    int sobiraiYagody() { int k = yagody; yagody = 0; return k; }
    int predel() const override { return 30; }
    string opisanie() const override { return "Kust " + imya + ", yagod " + to_string(yagody); }
};

class Trava : public Rastenie {
protected:
    double dlina;
    double sochnost;
public:
    Trava(string i) : Rastenie(i, 0.2, 10, 1), dlina(0.2), sochnost(80) {}
    void skosi(double x) { dlina -= x; if (dlina < 0) dlina = 0; }
    void zasohni() { sochnost -= 10; if (sochnost < 0) umri(); }
    int predel() const override { return 3; }
    string opisanie() const override { return "Trava " + imya + ", dlina " + to_string(dlina); }
};

class Cvetok : public Rastenie {
protected:
    string cvet;
    double nektar;
    bool opyleno;
public:
    Cvetok(string i, string c) : Rastenie(i, 0.3, 6, 1), cvet(c), nektar(5), opyleno(false) {}
    void opylit() { opyleno = true; }
    double otdayNektar() { double n = nektar; nektar = 0; return n; }
    void napolniNektar() { nektar += 1; }
    int predel() const override { return 5; }
    string opisanie() const override { return "Cvetok " + imya + " cveta " + cvet; }
};

class Vodorosl : public Rastenie {
protected:
    double glubina;
    double solenost;
public:
    Vodorosl(string i) : Rastenie(i, 0.5, 1, 3), glubina(2), solenost(0) {}
    void ochistiVodu(Voda& v) { v.ochistit(1); }
    void pogruzis(double g) { glubina += g; }
    int predel() const override { return 4; }
    string opisanie() const override { return "Vodorosl " + imya + ", glubina " + to_string(glubina); }
};

class Mokh : public Rastenie {
protected:
    double vlazhnost;
    double pokrytie;
public:
    Mokh(string i) : Rastenie(i, 0.05, 1, 1), vlazhnost(60), pokrytie(1) {}
    void vpitayVlagu(Pochva& p) { p.osushit(1); vlazhnost += 1; }
    void razrastis() { pokrytie += 0.1; }
    int predel() const override { return 20; }
    string opisanie() const override { return "Mokh " + imya + ", pokrytie " + to_string(pokrytie); }
};

class Gribok : public Zhivoe {
protected:
    string tipGriba;
    int spory;
public:
    Gribok(string i, string t) : Zhivoe(i, 0.1), tipGriba(t), spory(0) {}
    void razmnozhay() { spory += 10; }
    void razrushayMertvoe(Zhivoe& z) { if (z.zhivLi()) throw OshibkaEdy("gribok est tolko myortvoe"); spory += 1; }
    void zhivi() override { postarey(); razmnozhay(); }
    int predel() const override { return 10; }
    string opisanie() const override { return "Gribok " + imya + ", tip " + tipGriba; }
};
