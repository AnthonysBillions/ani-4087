#include <cstdint>
#include <iostream>

int main() {
    std::uint32_t identifiant;
    int paquets;
    if (!(std::cin >> identifiant >> paquets)) {
        return 0;
    }

    int recus = 0;
    int soi = 0;
    int invalides = 0;
    for (int i = 1; i <= paquets; ++i) {
        int longueur;
        std::cin >> std::dec >> longueur;
        std::uint32_t champs[2] = {};
        for (int j = 0; j < longueur; ++j) {
            std::uint32_t octet;
            std::cin >> std::hex >> octet;
            if (longueur == 8) {
                champs[j / 4] = (champs[j / 4] << 8) | octet;
            }
        }
        std::cout << i << ' ';
        if (longueur != 8) {
            std::cout << "INVALIDE\n";
            ++invalides;
        } else if (champs[0] == identifiant) {
            std::cout << "SOI\n";
            ++soi;
        } else {
            std::cout << champs[0] << ' ' << champs[1] << '\n';
            ++recus;
        }
    }
    std::cout << "RECUS " << recus << " SOI " << soi << " INVALIDES " << invalides << '\n';
}
