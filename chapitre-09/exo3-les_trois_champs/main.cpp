#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
    int total, appuis = 0, relaches = 0, faux = 0, tenues = 0;
    std::cin >> total;
    bool precedent = false;
    for (int t = 1; t <= total; ++t) {
        char signe;
        std::cin >> signe;
        const bool actif = signe != 'x', courant = signe == '1', change = courant != precedent;
        appuis += courant && change;
        relaches += !courant && change;
        faux += !courant && change && !actif;
        tenues += courant;
        precedent = courant;
        std::cout << t << ' ' << courant << ' ' << change << ' ' << actif << '\n';
    }
    std::cout << "APPUIS " << appuis << "\nRELACHES " << relaches << "\nFAUX RELACHES " << faux
              << "\nTENUES " << tenues << '\n';
}
