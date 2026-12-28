#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

std::string ecrire(float valeur, int precision) {
    char texte[32];
    std::snprintf(texte, sizeof(texte), "%.*g", precision, static_cast<double>(valeur));
    return texte;
}

int main() {
    int nombres;
    if (!(std::cin >> nombres)) {
        return 0;
    }

    const int precisions[] = {6, 9};
    int perdus[2] = {}, differents[2] = {};
    for (int i = 1; i <= nombres; ++i) {
        std::string entree;
        std::cin >> entree;
        const auto valeur = std::strtof(entree.c_str(), nullptr);
        std::cout << i;
        for (int k = 0; k < 2; ++k) {
            const auto premier = ecrire(valeur, precisions[k]);
            const auto relu = std::strtof(premier.c_str(), nullptr);
            const bool garde = valeur == relu;
            const bool meme = premier == ecrire(relu, precisions[k]);
            perdus[k] += !garde;
            differents[k] += !meme;
            std::cout << ' ' << premier << ' ' << (garde ? "GARDE" : "PERDU")
                      << ' ' << (meme ? "MEME" : "DIFFERENT");
        }
        std::cout << '\n';
    }
    std::cout << "SIX PERDUS " << perdus[0] << " DIFFERENTS " << differents[0]
              << "\nNEUF PERDUS " << perdus[1] << " DIFFERENTS " << differents[1] << '\n';
}
