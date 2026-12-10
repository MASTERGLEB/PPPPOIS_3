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
#include "organizacii.h"

class Ekosistema {
protected:
    string nazvanie;
    vector<Biom*> biomy;
    Voda voda;
    Pochva pochva;
    Vozduh vozduh;
    Svet svet;
    Klimat klimat;
    Zhurnal zhurnal;
    Sezon sezon;
    int den;
public:
    Ekosistema(string n) : nazvanie(n), voda(5000, 80, 15), pochva(80, 7, 50), vozduh(90, 21, 1), svet(70, 12, 5), klimat(10, 600), zhurnal("zhurnal", 20), den(0) {}
    ~Ekosistema() { for (Biom* b : biomy) delete b; }
    void dobavBiom(Biom* b) { biomy.push_back(b); zhurnal.zapishi("dobavlen biom " + b->vid()); }
    void zagryazni(Zagryaznenie& z) { z.otravi(voda, pochva, vozduh); zhurnal.zapishi("zagryaznenie " + to_string(z.kakoeKolichestvo())); }
    void smeniPogodu(Pogoda* p) { klimat.smeniPogodu(p); zhurnal.zapishi("pogoda " + p->kakoe()); }
    void shag() { den++; klimat.deystvuy(voda, pochva); for (Biom* b : biomy) b->shag(); zhurnal.zapishi("den " + to_string(den)); }
    void ochistiMyortvyh() { for (Biom* b : biomy) b->ochistiMyortvyh(); }
    void pokazhi() { cout << "Ekosistema " << nazvanie << ", den " << den << ", sezon " << sezon.kakoy() << endl; for (Biom* b : biomy) { cout << b->vid() << " " << b->kakoeImya() << ", zhivyh: " << b->skolkoZhivyh() << endl; b->pokazhiZhiteley(); } }
    void pokazhiZhurnal() const { zhurnal.pokazhi(); }
    Voda& kakayVoda() { return voda; }
    Pochva& kakayaPochva() { return pochva; }
    Vozduh& kakoiVozduh() { return vozduh; }
    Svet& kakoiSvet() { return svet; }
    Klimat& kakoiKlimat() { return klimat; }
};
