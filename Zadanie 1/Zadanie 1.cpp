#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;
struct ParametrySymulacji {
    double L1, L2;
    double k1, k2;
    double T1, T2;
    int n1, n2;
};
bool wczytajParametry(const string& nazwaPliku, ParametrySymulacji& parametry) {
    ifstream plikWejsciowy(nazwaPliku);
    if (!plikWejsciowy.is_open()) {
        return false;
    }
    string etykieta;
    plikWejsciowy >> etykieta >> parametry.L1 >> etykieta;
    plikWejsciowy >> etykieta >> parametry.L2 >> etykieta;
    plikWejsciowy >> etykieta >> parametry.k1 >> etykieta;
    plikWejsciowy >> etykieta >> parametry.k2 >> etykieta;
    plikWejsciowy >> etykieta >> parametry.T1 >> etykieta;
    plikWejsciowy >> etykieta >> parametry.T2 >> etykieta;
    plikWejsciowy >> etykieta >> parametry.n1 >> etykieta;
    plikWejsciowy >> etykieta >> parametry.n2 >> etykieta;

    return true;
}

int main() {
    string nazwaPlikuWejsciowego, nazwaPlikuWyjsciowego;
    cout << "Podaj nazwe pliku wejsciowego (z rozszerzeniem, np. wejscie.txt): ";
    cin >> nazwaPlikuWejsciowego;
    ParametrySymulacji parametry;
    if (!wczytajParametry(nazwaPlikuWejsciowego, parametry)) {
        cerr << "Blad: Nie mozna otworzyc pliku wejsciowego '" << nazwaPlikuWejsciowego << "'!" << endl;
        return 1;
    }
    cout << "Podaj nazwe pliku wyjsciowego (z rozszerzeniem, np. wyjscie.txt): ";
    cin >> nazwaPlikuWyjsciowego;
    double T_granicy = ((parametry.k1 * parametry.T1 / parametry.L1) + (parametry.k2 * parametry.T2 / parametry.L2)) / ((parametry.k1 / parametry.L1) + (parametry.k2 / parametry.L2));
    vector<double> polozenia;
    vector<double> temperatury;
    double krok_x1 = parametry.L1 / parametry.n1;
    for (int i = 0; i <= parametry.n1; ++i) {
        double x = i * krok_x1;
        double T = parametry.T1 - (parametry.T1 - T_granicy) * (x / parametry.L1);
        polozenia.push_back(x);
        temperatury.push_back(T);
    }
    double krok_x2 = parametry.L2 / parametry.n2;
    for (int i = 1; i <= parametry.n2; ++i) {
        double x = parametry.L1 + i * krok_x2;
        double T = T_granicy - (T_granicy - parametry.T2) * ((x - parametry.L1) / parametry.L2);
        polozenia.push_back(x);
        temperatury.push_back(T);
    }
    ofstream plikWyjsciowy(nazwaPlikuWyjsciowego);
    if (!plikWyjsciowy.is_open()) {
        cerr << "Blad: Nie mozna utworzyc pliku wyjsciowego '" << nazwaPlikuWyjsciowego << "'!" << endl;
        return 1;
    }
    plikWyjsciowy << left << setw(20) << "x [m]" << setw(20) << "T [K]" << "\n";
    plikWyjsciowy << scientific << setprecision(6) << right;
    for (size_t i = 0; i < polozenia.size(); ++i) {
        plikWyjsciowy << setw(18) << polozenia[i] << setw(20) << temperatury[i] << "\n";
    }
    plikWyjsciowy.close();
    cout << "Obliczenia zakonczone sukcesem. Wyniki zapisano w: " << nazwaPlikuWyjsciowego << endl;
    return 0;
}