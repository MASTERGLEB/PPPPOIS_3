#pragma once
#include "oshibki.h"

class Voda {
private:
    double obem;
    double chistota;
    double temperatura;
public:
    Voda(double o, double c, double t) : obem(o), chistota(c), temperatura(t) {}
    void dobavit(double x) { if (x < 0) throw OshibkaVody("nelzya dobavit otricatelnyi obem"); obem += x; }
    void ubrat(double x) { if (x > obem) throw OshibkaVody("ne hvataet vody"); obem -= x; }
    void zagryaznit(double x) { chistota -= x; if (chistota < 0) chistota = 0; }
    void ochistit(double x) { chistota += x; if (chistota > 100) chistota = 100; }
    void nagret(double x) { temperatura += x; if (temperatura > 100) throw OshibkaTemperatury("voda zakipela"); }
    void ohladit(double x) { temperatura -= x; if (temperatura < 0) throw OshibkaTemperatury("voda zamerzla"); }
    double skolko() const { return obem; }
    double kakayChistota() const { return chistota; }
    double kakayTemperatura() const { return temperatura; }
};

class Pochva {
private:
    double plodorodie;
    double kislotnost;
    double vlaga;
public:
    Pochva(double p, double k, double v) : plodorodie(p), kislotnost(k), vlaga(v) {}
    void udobrit(double x) { plodorodie += x; if (plodorodie > 100) plodorodie = 100; }
    void istoschit(double x) { if (x > plodorodie) throw OshibkaPochvy("pochva istoschena"); plodorodie -= x; }
    void uvlazhnit(double x) { vlaga += x; if (vlaga > 100) vlaga = 100; }
    void osushit(double x) { vlaga -= x; if (vlaga < 0) vlaga = 0; }
    void podkislit(double x) { kislotnost += x; if (kislotnost > 14) throw OshibkaPochvy("pochva slishkom kislaya"); }
    double kakoePlodorodie() const { return plodorodie; }
    double kakayVlaga() const { return vlaga; }
    double kakayKislotnost() const { return kislotnost; }
};

class Vozduh {
private:
    double chistota;
    double kislorod;
    double uglekislyi;
public:
    Vozduh(double c, double k, double u) : chistota(c), kislorod(k), uglekislyi(u) {}
    void zagryaznit(double x) { chistota -= x; if (chistota < 0) chistota = 0; }
    void ochistit(double x) { chistota += x; if (chistota > 100) chistota = 100; }
    void dyshat(double x) { kislorod -= x; if (kislorod < 0) throw OshibkaVozduha("net kisloroda"); uglekislyi += x; }
    void proizvestiKislorod(double x) { kislorod += x; uglekislyi -= x; if (uglekislyi < 0) uglekislyi = 0; }
    double kakayChistota() const { return chistota; }
    double skolkoKisloroda() const { return kislorod; }
};

class Svet {
private:
    double yarkost;
    double dlitelnost;
    double ultrafiolet;
public:
    Svet(double y, double d, double u) : yarkost(y), dlitelnost(d), ultrafiolet(u) {}
    void usilit(double x) { yarkost += x; if (yarkost > 100) yarkost = 100; }
    void oslabit(double x) { if (x > yarkost) throw OshibkaSveta("svet nelzya sdelat otricatelnym"); yarkost -= x; }
    void sdelatNoch() { yarkost = 0; dlitelnost = 0; }
    double kakayYarkost() const { return yarkost; }
};
