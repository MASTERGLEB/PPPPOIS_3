# Лабораторная работа №3. Природа и экология

Модель экосистемы на C++: биомы, растения, животные, погода, загрязнения, люди и организации. Используются наследование, полиморфизм и собственные исключения.

Сборка: `g++ -std=c++17 main.cpp -o eko && ./eko`

Формат строки: `Класс | число полей | число методов | связанные классы`. Конструкторы и геттеры в методы не входят.

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| Biom | 5 | 6 | Zhivoe |
| Bobr | 2 | 5 | Derevo, Voda |
| Boloto | 2 | 3 | Voda |
| Brakonier | 2 | 3 | Zhivotnoe |
| CepPitaniya | 3 | 3 | Zhivoe |
| Chelovek | 3 | 3 | — |
| Cvetok | 3 | 5 | — |
| Datchik | 3 | 3 | Voda, Vozduh |
| Derevo | 3 | 5 | — |
| Dozhd | 2 | 2 | Pochva, Voda, Vozduh |
| Ekolog | 2 | 3 | Datchik, Populyaciya, Voda |
| Ekosistema | 10 | 7 | Biom, Klimat, Pochva, Pogoda, Sezon, Svet, Voda, Vozduh, Zagryaznenie, Zhurnal |
| Fond | 2 | 2 | Laboratoriya |
| Gribok | 2 | 5 | Zhivoe |
| Hischnik | 2 | 3 | Travoyadnoe |
| Karas | 2 | 4 | — |
| Klimat | 3 | 4 | Pochva, Pogoda, Voda |
| Kust | 2 | 4 | — |
| Laboratoriya | 3 | 3 | Ekolog |
| Les | 2 | 4 | — |
| Lesnik | 2 | 3 | Les |
| Lisa | 2 | 5 | — |
| Luga | 2 | 3 | Pochva |
| Medved | 2 | 6 | Ryba |
| Mokh | 2 | 4 | Pochva |
| Muravei | 2 | 3 | — |
| Nasekomoe | 2 | 5 | — |
| NeftPyatno | 2 | 2 | Pochva, Voda, Vozduh |
| Olen | 2 | 5 | Zhivoe |
| Otchet | 3 | 2 | Chelovek |
| Othody | 2 | 2 | Pochva, Voda, Vozduh |
| Ozero | 2 | 3 | Voda |
| Pchela | 2 | 3 | Cvetok, Zhivoe |
| Pochva | 3 | 5 | — |
| Pogoda | 3 | 2 | Pochva, Voda |
| Populyaciya | 3 | 2 | Zhivoe |
| Pozhar | 3 | 2 | Les, Voda |
| Prognoz | 3 | 2 | Klimat |
| Ptitsa | 2 | 5 | — |
| Pustynya | 2 | 3 | — |
| Rastenie | 3 | 4 | Pochva, Svet |
| Ryba | 2 | 5 | Voda |
| Sezon | 3 | 1 | — |
| Shchuka | 2 | 3 | Karas |
| Sneg | 2 | 2 | Pochva, Voda |
| Solnce | 1 | 2 | Pochva, Svet, Voda |
| Sova | 2 | 5 | — |
| Svet | 3 | 3 | — |
| Trava | 2 | 4 | — |
| Travoyadnoe | 2 | 3 | Rastenie |
| Tundra | 2 | 3 | Mokh |
| Turist | 2 | 3 | Pochva |
| Utka | 2 | 4 | Voda |
| Veter | 2 | 2 | Pochva, Voda, Vozduh |
| Voda | 3 | 6 | — |
| Vodorosl | 2 | 4 | Voda |
| Volk | 2 | 5 | — |
| Vozduh | 3 | 4 | — |
| Vybros | 2 | 2 | Pochva, Voda, Vozduh |
| Zagryaznenie | 2 | 3 | Pochva, Voda, Vozduh |
| Zapovednik | 4 | 2 | Biom, Lesnik |
| Zayac | 2 | 5 | — |
| Zhivoe | 6 | 10 | — |
| Zhivotnoe | 4 | 5 | — |
| Zhurnal | 3 | 3 | — |
| Oshibka и 14 наследников | 2 | 0 | — |

### Исключения (15)

- Oshibka (базовый, наследуется от std::exception)
- OshibkaVody
- OshibkaPochvy
- OshibkaVozduha
- OshibkaSveta
- OshibkaZdorovya
- OshibkaEnergii
- OshibkaEdy
- OshibkaVozrasta
- OshibkaTemperatury
- OshibkaPlosadi
- OshibkaMesta
- OshibkaZagryazneniya
- OshibkaPoiska
- OshibkaDeneg

### Итоговая статистика

| Показатель | Значение |
|---|---|
| Классы | 80 |
| Поля | 169 |
| Поведения | 237 |
| Ассоциации | 77 |
| Исключения | 15 |
