#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

int main() {
    long long vitesse, total;
    std::cin >> vitesse >> total;
    long long fausses = 0, pireCasque = 0, pireSimulateur = 0;
    for (long long t = 1; t <= total; ++t) {
        long long predit, soumis, affiche;
        char mode;
        std::cin >> predit >> soumis >> affiche >> mode;
        const auto casque = mode == 'F' ? vitesse * (soumis - predit) : 0;
        const auto simulateur = vitesse * (affiche - predit);
        fausses += casque != 0;
        pireCasque = std::max(pireCasque, std::abs(casque));
        pireSimulateur = std::max(pireSimulateur, std::abs(simulateur));
        std::cout << t << " CASQUE " << casque << " SIMULATEUR " << simulateur << '\n';
    }
    std::cout << "FAUSSES " << fausses << "\nPIRE CASQUE " << pireCasque << "\nPIRE SIMULATEUR "
              << pireSimulateur << '\n';
}
