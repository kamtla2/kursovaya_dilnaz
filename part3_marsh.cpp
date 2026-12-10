#include <iostream>
#include <fstream>
#include <string>
using namespace std;
struct MARSH {
    string bastapkyPunkt;
    string songyPunkt;
    int marshrutNomiri;
};
bool onSanBa(string s) {
    if (s.empty()) return false;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    if (stoi(s) <= 0) return false;
    return true;
}
bool tekAripPe(string s) {
    if (s.empty()) return false;
    for (int i = 0; i < s.size(); i++) {
        unsigned char c = s[i];
        bool arip = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= 128);
        if (!arip && c != ' ') return false;
    }
    return true;
}
bool kestedenOkuJaneShygaru(string failAty, MARSH bagyttar[], int olshem) {
    ifstream fail(failAty);
    if (!fail.is_open()) { cout << "Қате! Файл табылмады.\n"; return false; }
    string nomirStr;
    bool kateBar = false;
    for (int i = 0; i < olshem; i++) {
        if (!getline(fail, nomirStr)) { cout << "Қате! Деректер жеткіліксіз.\n"; return false; }
        getline(fail, bagyttar[i].bastapkyPunkt);
        getline(fail, bagyttar[i].songyPunkt);
        string* p[3] = { &nomirStr, &bagyttar[i].bastapkyPunkt, &bagyttar[i].songyPunkt };
        for (int k = 0; k < 3; k++)
            if (!p[k]->empty() && p[k]->back() == '\r') p[k]->pop_back();
        bagyttar[i].marshrutNomiri = -1;
        if (!onSanBa(nomirStr)) {
            cout << "Қате (" << i + 1 << "): нөмір оң сан болуы керек -> '" << nomirStr << "'\n";
            kateBar = true;
        } else {
            bagyttar[i].marshrutNomiri = stoi(nomirStr);
            for (int j = 0; j < i; j++)
                if (bagyttar[j].marshrutNomiri == bagyttar[i].marshrutNomiri) {
                    cout << "Қате (" << i + 1 << "): " << nomirStr << "-нөмір қайталанған!\n";
                    kateBar = true; break;
                }
        }
        if (!tekAripPe(bagyttar[i].bastapkyPunkt) || !tekAripPe(bagyttar[i].songyPunkt)) {
            cout << "Қате (" << i + 1 << "): аялдама тек әріптерден тұруы керек!\n";
            kateBar = true;
        }
    }
    if (kateBar) return false;
    cout << "\nФайлдан оқылған маршруттар:\n";
    for (int i = 0; i < olshem; i++)
        cout << "№" << bagyttar[i].marshrutNomiri << ": " << bagyttar[i].bastapkyPunkt << " -> " << bagyttar[i].songyPunkt << endl;
    return true;
}
void kopirshikSuryptau(MARSH bagyttar[], int olshem) {
    for (int i = 0; i < olshem - 1; i++) {
        for (int j = 0; j < olshem - i - 1; j++) {
            if (bagyttar[j].marshrutNomiri > bagyttar[j + 1].marshrutNomiri)
                swap(bagyttar[j], bagyttar[j + 1]);
        }
    }
    for (int i = 0; i < olshem; i++) {
        cout << "№" << bagyttar[i].marshrutNomiri << ": "
             << bagyttar[i].bastapkyPunkt << " -> "
             << bagyttar[i].songyPunkt << endl;
    }
}
int main() {
    const int OLSHEM = 8;
    MARSH bagyttar[OLSHEM];
    if (!kestedenOkuJaneShygaru("marshruttar.txt", bagyttar, OLSHEM)) {
        return 1;
    }
    cout << "\nНөмірлері бойынша реттелген маршруттар (көпіршік сұрыптау):\n";
    kopirshikSuryptau(bagyttar, OLSHEM);
    string izdeuStr;
    while (true) {
        cout << "\nІзделетін маршрут нөмірі: ";
        if (!getline(cin, izdeuStr)) break;
        if (!onSanBa(izdeuStr)) {
            cout << "Қате! Нөмір оң сан болуы керек. Қайта енгізіңіз.\n";
            continue;
        }
        int nom = stoi(izdeuStr);
        bool tabyldy = false;
        for (int i = 0; i < OLSHEM; i++) {
            if (bagyttar[i].marshrutNomiri == nom) {
                cout << "№" << bagyttar[i].marshrutNomiri << ": " << bagyttar[i].bastapkyPunkt << " -> " << bagyttar[i].songyPunkt << endl;
                tabyldy = true;
                break;
            }
        }
        if (tabyldy) break;
        cout << nom << "-нөмір табылмады! Қайта енгізіңіз.\n";
    }
    return 0;
}
