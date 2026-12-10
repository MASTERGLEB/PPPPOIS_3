#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <exception>
#include <cstdlib>
#include <ctime>
using namespace std;

class Oshibka : public exception {
protected:
    string tekst;
    int kod;
public:
    Oshibka(string t, int k) : tekst(t), kod(k) {}
    const char* what() const noexcept override { return tekst.c_str(); }
    int kakoyKod() const { return kod; }
};

class OshibkaVody : public Oshibka {
public:
    OshibkaVody(string t) : Oshibka("Oshibka vody: " + t, 1) {}
};

class OshibkaPochvy : public Oshibka {
public:
    OshibkaPochvy(string t) : Oshibka("Oshibka pochvy: " + t, 2) {}
};

class OshibkaVozduha : public Oshibka {
public:
    OshibkaVozduha(string t) : Oshibka("Oshibka vozduha: " + t, 3) {}
};

class OshibkaSveta : public Oshibka {
public:
    OshibkaSveta(string t) : Oshibka("Oshibka sveta: " + t, 4) {}
};

class OshibkaZdorovya : public Oshibka {
public:
    OshibkaZdorovya(string t) : Oshibka("Oshibka zdorovya: " + t, 5) {}
};

class OshibkaEnergii : public Oshibka {
public:
    OshibkaEnergii(string t) : Oshibka("Oshibka energii: " + t, 6) {}
};

class OshibkaEdy : public Oshibka {
public:
    OshibkaEdy(string t) : Oshibka("Oshibka edy: " + t, 7) {}
};

class OshibkaVozrasta : public Oshibka {
public:
    OshibkaVozrasta(string t) : Oshibka("Oshibka vozrasta: " + t, 8) {}
};

class OshibkaTemperatury : public Oshibka {
public:
    OshibkaTemperatury(string t) : Oshibka("Oshibka temperatury: " + t, 9) {}
};

class OshibkaPlosadi : public Oshibka {
public:
    OshibkaPlosadi(string t) : Oshibka("Oshibka plosadi: " + t, 10) {}
};

class OshibkaMesta : public Oshibka {
public:
    OshibkaMesta(string t) : Oshibka("Oshibka mesta: " + t, 11) {}
};

class OshibkaZagryazneniya : public Oshibka {
public:
    OshibkaZagryazneniya(string t) : Oshibka("Oshibka zagryazneniya: " + t, 12) {}
};

class OshibkaPoiska : public Oshibka {
public:
    OshibkaPoiska(string t) : Oshibka("Oshibka poiska: " + t, 13) {}
};

class OshibkaDeneg : public Oshibka {
public:
    OshibkaDeneg(string t) : Oshibka("Oshibka deneg: " + t, 14) {}
};
