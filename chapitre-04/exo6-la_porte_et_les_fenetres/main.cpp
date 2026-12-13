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
    long long w, h, seuil;
    int total, justes = 0;
    std::cin >> w >> h >> seuil >> total;
    for (int i = 0; i < total; ++i) {
        std::string nom;
        long long u, y, largeur, hauteur, epaisseur, profondeur;
        std::cin >> nom >> u >> y >> largeur >> hauteur >> epaisseur >> profondeur;
        const auto saillie = profondeur + epaisseur / 2;
        const char *verdict = "OK";
        if (u - largeur / 2 < -w / 2 || u + largeur / 2 > w / 2 || y - hauteur / 2 < 0 ||
            y + hauteur / 2 > h) {
            verdict = "DEBORDE";
        } else if (saillie <= 0) {
            verdict = "INVISIBLE";
        } else if (saillie < seuil) {
            verdict = "CLIGNOTE";
        } else if (profondeur - epaisseur / 2 > seuil) {
            verdict = "DECOLLE";
        } else {
            ++justes;
        }
        std::cout << nom << ' ' << saillie << ' ' << verdict << '\n';
    }
    std::cout << "OK " << justes << "\nA REPRENDRE " << total - justes << '\n';
}
