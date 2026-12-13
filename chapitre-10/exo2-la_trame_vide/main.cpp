#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

int main() {
    int taille, total;
    std::cin >> taille >> total;
    if (taille < 1 || taille > 4) {
        std::cout << "CHAINE REFUSEE\n";
        return 0;
    }
    int suivante = 0;
    int rendues = 0;
    for (int t = 1; t <= total; ++t) {
        char demande;
        std::cin >> demande;
        if (demande == '1') {
            std::cout << t << " OUI 1 " << t - 1 << ' ' << suivante << '\n';
            suivante = (suivante + 1) % taille;
            ++rendues;
        } else {
            std::cout << t << " NON 0\n";
        }
    }
    std::cout << "FINS " << total << "\nRENDUES " << rendues << "\nSAUTEES " << total - rendues
              << "\nPROCHAINE " << suivante << '\n';
}
