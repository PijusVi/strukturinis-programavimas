#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>
#include <limits>
#include <cmath>

using namespace std;

const int MAX_PREKIU = 100;

// Pasalina tarpus eilutes pradzioje ir pabaigoje
string pasalintiTarpus(string tekstas) {
    size_t pradzia = tekstas.find_first_not_of(" \t\r\n");

    if (pradzia == string::npos) {
        return "";
    }

    size_t pabaiga = tekstas.find_last_not_of(" \t\r\n");
    return tekstas.substr(pradzia, pabaiga - pradzia + 1);
}

// Patikrina, ar kategorija tinkama
bool tinkamaKategorija(string kategorija) {
    return kategorija == "Dviraciai" ||
           kategorija == "Dalys" ||
           kategorija == "Aksesuarai";
}

// Nuskaito sveikaji skaiciu is eilutes
int nuskaitytiSveikaji(string tekstas) {
    stringstream ss(tekstas);
    int skaicius;
    char papildomas;

    if (!(ss >> skaicius)) {
        return -1;
    }

    if (ss >> papildomas) {
        return -1;
    }

    return skaicius;
}

// Nuskaito kaina is eilutes
double nuskaitytiKaina(string tekstas) {
    double kaina;
    char papildomas;
    stringstream ss(tekstas);

    if (!(ss >> kaina)) {
        return -1;
    }

    if (ss >> papildomas) {
        return -1;
    }

    if (!isfinite(kaina) || kaina <= 0) {
        return -1;
    }

    return kaina;
}

// Duomenu nuskaitymas is failo
int nuskaitytiDuomenis(
    string duomenys,
    string kategorijos[],
    string pavadinimai[],
    double kainos[],
    int kiekiai[]
) {
    int n;
    ifstream failas(duomenys);

    if (!failas.is_open()) {
        cout << "Nepavyko atidaryti failo " << duomenys << "!" << endl;
        return -1;
    }

    string eilute;

    if (!getline(failas, eilute)) {
        cout << "Failas yra tuscias!" << endl;
        return -1;
    }

    eilute = pasalintiTarpus(eilute);
    n = nuskaitytiSveikaji(eilute);

    if (n == -1) {
        cout << "Netinkamas prekiu skaicius!" << endl;
        return -1;
    }

    if (n < 1 || n > MAX_PREKIU) {
        cout << "Prekiu skaicius turi buti nuo 1 iki 100!" << endl;
        return -1;
    }

    for (int i = 0; i < n; i++) {
        if (!getline(failas, eilute)) {
            cout << "Truksta duomenu apie preke " << i + 1 << "!" << endl;
            return -1;
        }

        stringstream ss(eilute);
        string kategorija;
        string pavadinimas;
        string kainaTekstas;
        string kiekisTekstas;
        string papildomas;

        if (!getline(ss, kategorija, ';') ||
            !getline(ss, pavadinimas, ';') ||
            !getline(ss, kainaTekstas, ';') ||
            !getline(ss, kiekisTekstas, ';')) {
            cout << "Netinkamas duomenu formatas " << i + 1 << " eiluteje!" << endl;
            return -1;
        }

        if (getline(ss, papildomas, ';')) {
            cout << "Per daug duomenu " << i + 1 << " eiluteje!" << endl;
            return -1;
        }

        kategorija = pasalintiTarpus(kategorija);
        pavadinimas = pasalintiTarpus(pavadinimas);
        kainaTekstas = pasalintiTarpus(kainaTekstas);
        kiekisTekstas = pasalintiTarpus(kiekisTekstas);

        if (!tinkamaKategorija(kategorija)) {
            cout << "Netinkama kategorija " << i + 1 << " eiluteje!" << endl;
            return -1;
        }

        if (pavadinimas.empty()) {
            cout << "Prekes pavadinimas negali buti tuscias!" << endl;
            return -1;
        }

        kainos[i] = nuskaitytiKaina(kainaTekstas);

        if (kainos[i] == -1) {
            cout << "Netinkama kaina " << i + 1 << " eiluteje!" << endl;
            return -1;
        }

        kiekiai[i] = nuskaitytiSveikaji(kiekisTekstas);

        if (kiekiai[i] <= 0) {
            cout << "Netinkamas kiekis " << i + 1 << " eiluteje!" << endl;
            return -1;
        }

        kategorijos[i] = kategorija;
        pavadinimai[i] = pavadinimas;
    }

    while (getline(failas, eilute)) {
        if (!pasalintiTarpus(eilute).empty()) {
            cout << "Faile yra papildomu eiluciu!" << endl;
            return -1;
        }
    }

    failas.close();
    return n;
}

// Apskaiciuoja vienos eilutes suma
double eilutesSuma(double kaina, int kiekis) {
    return kaina * kiekis;
}

// Apskaiciuoja vienos eilutes nuolaida
double nuolaida(double suma, int kiekis) {
    if (kiekis >= 10) {
        return suma * 0.10;
    }
    return 0;
}

// Apskaiciuoja suma po nuolaidos
double moketinaSuma(double kaina, int kiekis) {
    double suma = eilutesSuma(kaina, kiekis);
    double nuolaidosSuma = nuolaida(suma, kiekis);
    return suma - nuolaidosSuma;
}

// Apskaiciuoja bendra uzsakymo suma
double visoSuma(double kainos[], int kiekiai[], int n) {
    double suma = 0;

    for (int i = 0; i < n; i++) {
        suma += eilutesSuma(kainos[i], kiekiai[i]);
    }

    return suma;
}

// Apskaiciuoja bendra nuolaidu suma
double visoNuolaida(double kainos[], int kiekiai[], int n) {
    double suma = 0;

    for (int i = 0; i < n; i++) {
        double eilute = eilutesSuma(kainos[i], kiekiai[i]);
        suma += nuolaida(eilute, kiekiai[i]);
    }

    return suma;
}

// Apskaiciuoja pasirinktos kategorijos suma po nuolaidu
double kategorijosSuma(
    string kategorija,
    string kategorijos[],
    double kainos[],
    int kiekiai[],
    int n
) {
    double suma = 0;

    for (int i = 0; i < n; i++) {
        if (kategorijos[i] == kategorija) {
            suma += moketinaSuma(kainos[i], kiekiai[i]);
        }
    }

    return suma;
}

// Sukuria prekiu lenteles teksta
string spausdintiPrekes(
    string kategorijos[],
    string pavadinimai[],
    double kainos[],
    int kiekiai[],
    int n,
    string pasirinktaKategorija = ""
) {
    ostringstream out;

    out << left
        << setw(20) << "Kategorija"
        << setw(30) << "Preke"
        << right
        << setw(25) << "Kaina"
        << setw(25) << "Kiekis"
        << setw(25) << "Suma"
        << setw(25) << "Nuolaida"
        << setw(25) << "Moketi"
        << endl;

    out << string(200, '-') << endl;

    for (int i = 0; i < n; i++) {
        if (pasirinktaKategorija != "" &&
            kategorijos[i] != pasirinktaKategorija) {
            continue;
        }

        double suma = eilutesSuma(kainos[i], kiekiai[i]);
        double nuolaidosSuma = nuolaida(suma, kiekiai[i]);
        double moketi = suma - nuolaidosSuma;

        out << left
            << setw(20) << kategorijos[i]
            << setw(30) << pavadinimai[i]
            << right
            << fixed << setprecision(2)
            << setw(25) << kainos[i]
            << setw(25) << kiekiai[i]
            << setw(25) << suma
            << setw(25) << nuolaidosSuma
            << setw(25) << moketi
            << endl;
    }

    out << string(200, '-') << endl;
    return out.str();
}

// Sukuria uzsakymo sumu teksta
string rodytiSumas(double kainos[], int kiekiai[], int n) {
    ostringstream out;

    double suma = visoSuma(kainos, kiekiai, n);
    double nuolaidosSuma = visoNuolaida(kainos, kiekiai, n);
    double moketi = suma - nuolaidosSuma;

    out << fixed << setprecision(2);
    out << "Bendra uzsakymo suma: " << suma << " EUR" << endl;
    out << "Bendra nuolaida: " << nuolaidosSuma << " EUR" << endl;
    out << "Galutine moketina suma: " << moketi << " EUR" << endl;

    return out.str();
}

// Sukuria kategoriju sumu teksta
string rodytiKategorijas(
    string kategorijos[],
    double kainos[],
    int kiekiai[],
    int n
) {
    ostringstream out;

    string kategorijuPavadinimai[3] = {
        "Dviraciai",
        "Dalys",
        "Aksesuarai"
    };

    out << fixed << setprecision(2);
    out << "\nKATEGORIJU SUMOS" << endl;
    out << string(40, '-') << endl;

    for (int i = 0; i < 3; i++) {
        double suma = kategorijosSuma(
            kategorijuPavadinimai[i], kategorijos, kainos, kiekiai, n
        );

        out << left
            << setw(20) << kategorijuPavadinimai[i]
            << right
            << setw(12) << suma
            << " EUR" << endl;
    }

    out << string(40, '-') << endl;
    return out.str();
}

// Sukuria visa ataskaita
string ataskaita(
    string kategorijos[],
    string pavadinimai[],
    double kainos[],
    int kiekiai[],
    int n
) {
    string tekstas;

    tekstas += "\nDVIRACIU PARDUOTUVES UZSAKYMO ATASKAITA\n";
    tekstas += string(200, '=') + "\n";
    tekstas += spausdintiPrekes(kategorijos, pavadinimai, kainos, kiekiai, n);
    tekstas += rodytiSumas(kainos, kiekiai, n);
    tekstas += rodytiKategorijas(kategorijos, kainos, kiekiai, n);

    return tekstas;
}

// Leidzia pasirinkti kategorija
string pasirinktiKategorija() {
    int pasirinkimas;

    while (true) {
        cout << "\nPasirinkite kategorija:" << endl;
        cout << "1. Dviraciai" << endl;
        cout << "2. Dalys" << endl;
        cout << "3. Aksesuarai" << endl;
        cout << "Jusu pasirinkimas: ";

        if (cin >> pasirinkimas) {
            if (pasirinkimas >= 1 && pasirinkimas <= 3) {
                break;
            }
        }

        cout << "Netinkamas pasirinkimas!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (pasirinkimas == 1) {
        return "Dviraciai";
    }

    if (pasirinkimas == 2) {
        return "Dalys";
    }

    return "Aksesuarai";
}

// Pagrindine programa
int main() {
    string kategorijos[MAX_PREKIU];
    string pavadinimai[MAX_PREKIU];
    double kainos[MAX_PREKIU];
    int kiekiai[MAX_PREKIU];

    int n = nuskaitytiDuomenis(
        "duom.txt", kategorijos, pavadinimai, kainos, kiekiai
    );

    if (n == -1) {
        cout << "Programa baigiama del netinkamu duomenu." << endl;
        return 1;
    }

    cout << "Duomenys sekmingai nuskaityti!" << endl;
    cout << "Prekiu skaicius: " << n << endl;

    int pasirinkimas;

    do {
        cout << "\n========== MENIU ==========" << endl;
        cout << "1. Rodyti visas prekes" << endl;
        cout << "2. Rodyti pasirinkta kategorija" << endl;
        cout << "3. Rodyti kategoriju sumas" << endl;
        cout << "4. Rodyti uzsakymo sumas" << endl;
        cout << "5. Rodyti visa ataskaita" << endl;
        cout << "6. Issaugoti ataskaita i faila" << endl;
        cout << "7. Baigti programa" << endl;
        cout << "Pasirinkite: ";

        if (!(cin >> pasirinkimas)) {
            cout << "Iveskite skaiciu!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            pasirinkimas = 0;
            continue;
        }

        switch (pasirinkimas) {
            case 1:
                cout << "\nVISOS PREKES" << endl;
                cout << spausdintiPrekes(
                    kategorijos, pavadinimai, kainos, kiekiai, n
                );
                break;

            case 2: {
                string kategorija = pasirinktiKategorija();

                cout << "\nKATEGORIJA: " << kategorija << endl;
                cout << spausdintiPrekes(
                    kategorijos, pavadinimai, kainos, kiekiai, n, kategorija
                );

                cout << fixed << setprecision(2);
                cout << "Kategorijos moketina suma: "
                     << kategorijosSuma(
                            kategorija, kategorijos, kainos, kiekiai, n
                        )
                     << " EUR" << endl;
                break;
            }

            case 3:
                cout << rodytiKategorijas(kategorijos, kainos, kiekiai, n);
                break;

            case 4:
                cout << rodytiSumas(kainos, kiekiai, n);
                break;

            case 5:
                cout << ataskaita(
                    kategorijos, pavadinimai, kainos, kiekiai, n
                );
                break;

            case 6: {
                ofstream ataskaitosFailas("ataskaita.txt");

                if (!ataskaitosFailas.is_open()) {
                    cout << "Nepavyko sukurti ataskaitos failo!" << endl;
                    break;
                }

                ataskaitosFailas << ataskaita(
                    kategorijos, pavadinimai, kainos, kiekiai, n
                );
                ataskaitosFailas.close();

                if (ataskaitosFailas.fail()) {
                    cout << "Nepavyko issaugoti ataskaitos!" << endl;
                } else {
                    cout << "Ataskaita issaugota faile ataskaita.txt" << endl;
                }
                break;
            }

            case 7:
                cout << "Programa baigiama." << endl;
                break;

            default:
                cout << "Tokio pasirinkimo nera!" << endl;
        }

    } while (pasirinkimas != 7);

    return 0;
}
