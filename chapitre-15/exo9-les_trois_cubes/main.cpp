#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    long long soi, ex, ey, ez;
    std::string mode;
    int nombreCouleurs;
    if (!(std::cin >> soi >> mode >> ex >> ey >> ez >> nombreCouleurs)) {
        return 0;
    }

    std::vector<std::string> couleurs(nombreCouleurs);
    for (auto& couleur : couleurs) {
        std::cin >> couleur;
    }
    int poses;
    std::cin >> poses;
    constexpr int avantX[] = {0, -1, 0, 1}, avantZ[] = {-1, 0, 1, 0};
    constexpr int droiteX[] = {1, 0, -1, 0}, droiteZ[] = {0, -1, 0, 1};
    std::map<long long, std::size_t> rangs;
    int dessines = 0;
    bool ecranUni = false;
    for (int i = 0; i < poses; ++i) {
        long long id, hx, hy, hz, lacet;
        std::cin >> id >> hx >> hy >> hz >> lacet;
        if (mode == "FILTRE" && id == soi) {
            std::cout << id << " SOI IGNORE\n";
            continue;
        }
        const auto rang = rangs.try_emplace(id, rangs.size()).first->second;
        const auto k = (lacet % 4 + 4) % 4;
        const auto dx = ex - hx, dy = ey - hy, dz = ez - hz;
        const auto g = dx * droiteX[k] + dz * droiteZ[k];
        const auto f = dx * avantX[k] + dz * avantZ[k];
        ecranUni |= g > -90 && g < 90 && dy > -110 && dy < 110 && f > -100 && f < 100;
        ++dessines;
        std::cout << id << " COULEUR " << couleurs[rang % couleurs.size()] << " REGARD "
                  << hx + 100 * avantX[k] << ' ' << hy << ' ' << hz + 100 * avantZ[k] << '\n';
    }
    std::cout << "DESSINES " << dessines << " CUBES " << 3LL * dessines << "\nECRAN "
              << (ecranUni ? "UNI" : "NORMAL") << '\n';
}
