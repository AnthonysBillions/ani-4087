#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
    int total, prisesAvec = 0, prisesSans = 0, chutes = 0, coinces = 0, differences = 0;
    bool precedent = false, avec = false, sans = false, auSol = false;
    std::cin >> total;
    for (int t = 1; t <= total; ++t) {
        char signe;
        std::cin >> signe;
        const bool courant = signe == '1', actif = signe != 'x';
        if (courant != precedent) {
            if (actif) {
                avec = courant;
                prisesAvec += courant;
            }
            if (!auSol) {
                sans = courant;
                prisesSans += courant;
                if (!actif) {
                    ++chutes;
                    auSol = true;
                }
            }
        }
        precedent = courant;
        coinces += signe == '0' && avec;
        differences += avec != sans;
        std::cout << t << ' ' << (avec ? "TENU" : "LIBRE") << ' ' << (sans ? "TENU" : "LIBRE")
                  << '\n';
    }
    std::cout << "PRISES AVEC " << prisesAvec << "\nPRISES SANS " << prisesSans
              << "\nCHUTES SANS " << chutes << "\nCOINCES AVEC " << coinces << "\nDIFFERENCES "
              << differences << '\n';
}
