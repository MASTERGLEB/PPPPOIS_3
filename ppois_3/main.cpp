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
#include "ekosistema.h"

int main() {
    srand(time(0));
    Ekosistema eko("Belovezhskaya pusha");

    Les* les = new Les("Dubrava", 500, 0.8);
    Ozero* ozero = new Ozero("Svityaz", 100, 20);
    Luga* luga = new Luga("Zelenaya luga", 80);
    eko.dobavBiom(les);
    eko.dobavBiom(ozero);
    eko.dobavBiom(luga);
    eko.smeniPogodu(new Dozhd(2, 3));

    Derevo* dub = new Derevo("Dub");
    Zayac* zayac = new Zayac("Zayac");
    Volk* volk = new Volk("Volk");
    Lisa* lisa = new Lisa("Lisa");
    Olen* olen = new Olen("Olen");
    les->dobavit(dub);
    les->dobavit(new Kust("Malina"));
    les->dobavit(new Gribok("Lisichka", "s'edobnyi"));
    les->dobavit(zayac);
    les->dobavit(volk);
    les->dobavit(lisa);
    les->dobavit(olen);
    les->dobavit(new Sova("Sova"));
    les->dobavit(new Medved("Medved"));
    ozero->dobavit(new Shchuka("Shchuka"));
    ozero->dobavit(new Karas("Karas"));
    ozero->dobavit(new Utka("Utka"));
    ozero->dobavit(new Vodorosl("Tina"));
    luga->dobavit(new Trava("Klever"));
    luga->dobavit(new Cvetok("Romashka", "belyi"));
    luga->dobavit(new Pchela("Pchela"));
    luga->dobavit(new Muravei("Muravei"));

    cout << "Nachalo " << endl;
    eko.pokazhi();

    for (int i = 0; i < 3; i++) eko.shag();
    cout << "Posle 3 shagov " << endl;
    eko.pokazhi();

    cout << " Polimorfizm " << endl;
    vector<Zhivoe*> vse;
    vse.push_back(dub);
    vse.push_back(zayac);
    vse.push_back(volk);
    for (Zhivoe* z : vse) cout << z->opisanie() << ", zvuk: " << z->zvuk() << endl;

    cout << " Ohota " << endl;
    try {
        if (volk->ohotitsya(*zayac)) cout << "Volk pojmal zayca" << endl;
        else cout << "Zayac ubezhal" << endl;
        volk->ohotitsya(*zayac);
    } catch (Oshibka& e) {
        cout << e.what() << " (kod " << e.kakoyKod() << ")" << endl;
    }

    cout << "Oshibki" << endl;
    try { eko.kakayVoda().ubrat(100000); } catch (Oshibka& e) { cout << e.what() << endl; }
    try { les->rubka(1000); } catch (Oshibka& e) { cout << e.what() << endl; }
    try { Chelovek c("Ivan", -5); } catch (Oshibka& e) { cout << e.what() << endl; }
    try { Populyaciya p("volki", 5); p.naydi("Volk"); } catch (Oshibka& e) { cout << e.what() << endl; }
    try { Fond f("WWF", 100); Laboratoriya l("Lab", 10); f.vydelyayGrant(l, 500); } catch (Oshibka& e) { cout << e.what() << endl; }
    try { Vybros v("CO2", 5000); eko.zagryazni(v); } catch (Oshibka& e) { cout << e.what() << endl; }
    try { dub->poluchiUron(-1); } catch (Oshibka& e) { cout << e.what() << endl; }
    try { Svet s(10, 5, 1); s.oslabit(50); } catch (Oshibka& e) { cout << e.what() << endl; }

    cout << "Lyudi " << endl;
    Ekolog ekolog("Anna", 30);
    Datchik datchik("datchik vody", 1);
    ekolog.izmeriVodu(eko.kakayVoda(), datchik);
    cout << ekolog.professiya() << " " << ekolog.kto() << " izmeril chistotu vody: " << datchik.kakoeZnachenie() << endl;
    Lesnik lesnik("Petr", 40);
    lesnik.sazhay(*les);
    Brakonier brakonier("Oleg", 35);
    brakonier.strelyay(*olen);
    cout << brakonier.professiya() << " " << brakonier.kto() << " ubil olenya, olen zhiv: " << olen->zhivLi() << endl;

    eko.ochistiMyortvyh();
    cout << "=== Konec ===" << endl;
    eko.pokazhi();
    eko.pokazhiZhurnal();
    return 0;
}
