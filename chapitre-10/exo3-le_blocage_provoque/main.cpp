#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

int main() {
    std::string politique;
    int total;
    std::cin >> politique >> total;
    bool ouverte = false;
    int rendues = 0, perdues = 0, erreurs = 0, premier = 0;
    for (int t = 1; t <= total; ++t) {
        char signe;
        std::cin >> signe;
        const bool accepte = !ouverte;
        const bool dessin = accepte && signe == '1';
        if (!accepte) {
            erreurs += 2;
            if (premier == 0) {
                premier = t;
            }
        }
        ouverte = true;
        const bool cloture = dessin || politique == "TOUJOURS";
        if (cloture) {
            ouverte = false;
        }
        rendues += dessin;
        perdues += signe == '1' && !dessin;
        const char *statut = accepte ? "OK" : "REFUSE";
        std::cout << t << ' ' << statut << ' ' << statut << ' ' << (dessin ? "OUI" : "NON")
                  << ' ' << (cloture ? "OK" : "-") << '\n';
    }
    std::cout << "RENDUES " << rendues << "\nPERDUES " << perdues << "\nERREURS " << erreurs
              << "\nPREMIER REFUS " << (premier == 0 ? "AUCUN" : std::to_string(premier))
              << '\n';
}
