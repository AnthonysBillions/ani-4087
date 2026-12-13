#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <set>
#include <string>
#include <vector>

int main() {
    const std::map<std::string, std::uint32_t> bits{
        {"RENDER2D", 1}, {"RENDER3D", 2},      {"TEXT", 4},        {"UI", 8},
        {"SHADOW", 16},  {"POST_PROCESS", 32}, {"ALL", UINT32_MAX}};
    long long medianes[2], moyennes[2];
    for (int c = 0; c < 2; ++c) {
        std::string nom;
        int total;
        std::cin >> nom >> total;
        std::uint32_t valeur = 0;
        for (int i = 0; i < total; ++i) {
            std::string drapeau;
            std::cin >> drapeau;
            valeur |= bits.at(drapeau);
        }
        std::array<long long, 10> valeurs{};
        for (auto &v : valeurs) {
            std::cin >> v;
        }
        std::sort(valeurs.begin(), valeurs.end());
        medianes[c] = (valeurs[4] + valeurs[5]) / 2;
        moyennes[c] = std::accumulate(valeurs.begin(), valeurs.end(), 0LL) / 10;
        std::cout << nom << " VALEUR " << valeur << '\n'
                  << nom << " MEDIANE " << medianes[c] << '\n'
                  << nom << " MOYENNE " << moyennes[c] << '\n';
    }
    std::cout << "ECART MEDIANES " << medianes[0] - medianes[1] << "\nECART MOYENNES "
              << moyennes[0] - moyennes[1] << '\n';
}
