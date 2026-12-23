#include <algorithm>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <set>

int main() {
    std::uint64_t intervalle, borne;
    int nombre;
    if (!(std::cin >> intervalle >> borne >> nombre)) {
        return 0;
    }

    std::set<std::uint64_t> numeros;
    for (int i = 0; i < nombre; ++i) {
        std::uint64_t numero;
        std::cin >> numero;
        numeros.insert(numero);
    }

    const auto recus = numeros.size();
    std::uint64_t attendus = 0, perdus = 0, rafale = 0, silence = 0, centiemes = 0;
    if (!numeros.empty()) {
        attendus = *numeros.rbegin() - *numeros.begin() + 1;
        perdus = attendus - recus;
        const auto numerateur = static_cast<__uint128_t>(perdus) * 10000 + attendus / 2;
        centiemes = static_cast<std::uint64_t>(numerateur / attendus);
        auto precedent = *numeros.begin();
        for (auto numero : numeros) {
            if (numero > precedent) {
                rafale = std::max(rafale, numero - precedent - 1);
            }
            precedent = numero;
        }
        silence = (rafale + 1) * intervalle;
    }

    std::cout << "RECUS " << recus << "\nDOUBLONS " << nombre - recus
              << "\nATTENDUS " << attendus << "\nPERDUS " << perdus << "\nTAUX "
              << centiemes / 100 << '.' << std::setfill('0') << std::setw(2)
              << centiemes % 100 << "\nRAFALE " << rafale << "\nSILENCE " << silence
              << "\nVERDICT " << (silence > borne ? "FIGE" : "FLUIDE") << '\n';
}
