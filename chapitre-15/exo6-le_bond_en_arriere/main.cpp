#include <algorithm>
#include <cstdint>
#include <iostream>

int main() {
    int paquets;
    if (!(std::cin >> paquets)) {
        return 0;
    }

    std::uint64_t precedent = 0, dernierApplique = 0;
    long long positionSans = 0, positionAvec = 0, reculSans = 0, reculAvec = 0;
    int bonds = 0, jetes = 0;
    for (int i = 1; i <= paquets; ++i) {
        std::uint64_t numero;
        long long x;
        std::cin >> numero >> x;
        if (i > 1) {
            bonds += numero < precedent;
            reculSans = std::max(reculSans, positionSans - x);
        }
        precedent = numero;
        positionSans = x;
        std::cout << i << ' ' << numero << " SANS " << x << " AVEC ";
        if (i > 1 && numero < dernierApplique) {
            ++jetes;
            std::cout << "JETE\n";
        } else {
            if (i > 1) {
                reculAvec = std::max(reculAvec, positionAvec - x);
            }
            dernierApplique = numero;
            positionAvec = x;
            std::cout << x << '\n';
        }
    }
    // Le dernier numéro appliqué reste le maximum des numéros reçus.
    std::cout << "BONDS SANS " << bonds << " AVEC 0\n"
              << "RECUL_MAX SANS " << reculSans << " AVEC " << reculAvec
              << "\nDESORDRE " << jetes << " SUR " << paquets << "\nJETES " << jetes << '\n';
}
