#include <cstdint>
#include <iomanip>
#include <iostream>

void rapport(const char* nom, std::uint64_t num, std::uint64_t den) {
    if (den == 0) {
        std::cout << nom << " 0.00\n";
        return;
    }
    const auto reste = static_cast<__uint128_t>(num % den) * 100;
    const auto chiffres = static_cast<unsigned>((reste + den / 2) / den);
    std::cout << nom << ' ' << num / den + chiffres / 100 << '.' << std::setfill('0')
              << std::setw(2) << chiffres % 100 << '\n';
}

int main() {
    std::uint64_t frequence, tailleDebug, tailleRelease, demarrageDebug, demarrageRelease;
    int scenes;
    if (!(std::cin >> frequence >> tailleDebug >> tailleRelease >> demarrageDebug >>
          demarrageRelease >> scenes)) {
        return 0;
    }

    std::uint64_t sommeD = 0, sommeR = 0;
    int faussesAlertes = 0, vraisProblemes = 0;
    for (int i = 1; i <= scenes; ++i) {
        std::uint64_t d, r;
        std::cin >> d >> r;
        sommeD += d;
        sommeR += r;
        const bool debug = static_cast<__uint128_t>(d) * frequence <= 10000;
        const bool release = static_cast<__uint128_t>(r) * frequence <= 10000;
        faussesAlertes += !debug && release;
        vraisProblemes += !release;
        const char* verdict = "RIEN";
        if (!release) {
            verdict = debug ? "A_VERIFIER" : "VRAI_PROBLEME";
        } else if (!debug) {
            verdict = "FAUSSE_ALERTE";
        }
        std::cout << i << ' ' << (debug ? "OK" : "TROP") << ' '
                  << (release ? "OK" : "TROP") << ' ' << verdict << '\n';
    }
    rapport("TAILLE", tailleDebug, tailleRelease);
    rapport("DEMARRAGE", demarrageDebug, demarrageRelease);
    if (scenes != 0) {
        rapport("IMAGE", sommeD, sommeR);
    }
    std::cout << "FAUSSES_ALERTES " << faussesAlertes
              << " VRAIS_PROBLEMES " << vraisProblemes << '\n';
}
