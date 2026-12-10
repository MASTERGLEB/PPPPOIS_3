#pragma once
#include "oshibki.h"
#include "resursy.h"

class Zhivoe {
protected:
    string imya;
    int vozrast;
    double zdorovye;
    double energiya;
    double ves;
    bool zhiv;
public:
    Zhivoe(string i, double v) : imya(i), vozrast(0), zdorovye(100), energiya(100), ves(v), zhiv(true) {}
    virtual ~Zhivoe() {}
    string kto() const { return imya; }
    bool zhivLi() const { return zhiv; }
    int kakVozrast() const { return vozrast; }
    double kakZdorovye() const { return zdorovye; }
    double kakEnergiya() const { return energiya; }
    double kakVes() const { return ves; }
    void postarey() { vozrast++; if (vozrast > predel()) umri(); }
    void poluchiUron(double u) { if (u < 0) throw OshibkaZdorovya("uron ne mozhet byt otricatelnym"); zdorovye -= u; if (zdorovye <= 0) umri(); }
    void vylechi(double l) { if (!zhiv) throw OshibkaZdorovya("nelzya vylechit myortvogo"); zdorovye += l; if (zdorovye > 100) zdorovye = 100; }
    void potratitEnergiyu(double e) { if (e > energiya) throw OshibkaEnergii("ne hvataet energii u " + imya); energiya -= e; }
    void poluchiEnergiyu(double e) { energiya += e; if (energiya > 100) energiya = 100; }
    void umri() { zhiv = false; zdorovye = 0; }
    virtual int predel() const { return 50; }
    virtual void zhivi() = 0;
    virtual string opisanie() const = 0;
    virtual string zvuk() const { return "tishina"; }
};
