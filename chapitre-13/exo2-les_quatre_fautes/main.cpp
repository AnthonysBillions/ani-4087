#include <array>
#include <cmath>
#include <iostream>

int main() {
    long long vitesse;
    int nombrePoses;
    if (!(std::cin >> vitesse >> nombrePoses)) {
        return 0;
    }
    if (nombrePoses == 0) {
        std::cout << "AUCUNE POSE\n";
        return 0;
    }

    constexpr double radiansParDegre = 3.14159265358979323846 / 180.0;
    constexpr std::array<const char*, 5> etiquettes{"PLONGE", "MONTE", "LENT", "ROULE", "GARDE"};
    std::array<int, etiquettes.size()> comptes{};

    for (int i = 1; i <= nombrePoses; ++i) {
        double lacet, tangage, roulis;
        std::cin >> lacet >> tangage >> roulis;
        const double horizontal = std::cos(tangage * radiansParDegre);
        const double fx = -horizontal * std::sin(lacet * radiansParDegre);
        const double fz = -horizontal * std::cos(lacet * radiansParDegre);
        const double norme = std::sqrt(fx * fx + fz * fz);
        const long long vy = std::llround(vitesse * std::sin(tangage * radiansParDegre));
        const long long h = std::llround(vitesse * norme);
        const long long ly =
            std::llround(vitesse * std::sin(roulis * radiansParDegre) * horizontal);
        const std::array<bool, etiquettes.size()> symptomes{
            vy < 0, vy > 0, h < vitesse, ly != 0, norme <= 0.0001};

        std::cout << i << ' ' << vy << ' ' << h << ' ' << ly;
        bool aucune = true;
        for (std::size_t j = 0; j < etiquettes.size(); ++j) {
            if (symptomes[j]) {
                std::cout << ' ' << etiquettes[j];
                ++comptes[j];
                aucune = false;
            }
        }
        if (aucune) {
            std::cout << " AUCUNE";
        }
        std::cout << '\n';
    }

    for (std::size_t j = 0; j < etiquettes.size(); ++j) {
        if (j != 0) {
            std::cout << ' ';
        }
        std::cout << etiquettes[j] << ' ' << comptes[j];
    }
    std::cout << '\n';
}
