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
    int total, corriger = 0;
    long long pire = 0;
    std::cin >> total;
    for (int i = 0; i < total; ++i) {
        std::string nom;
        long long echelle, y;
        std::cin >> nom >> echelle >> y;
        const auto bas = y - echelle / 2, haut = y + echelle / 2;
        const char *verdict = "POSE";
        if (haut <= 0) {
            verdict = "SOUS LE SOL";
        } else if (bas < 0) {
            verdict = "ENTERRE";
        } else if (bas > 0) {
            verdict = "FLOTTE";
        }
        corriger += bas != 0;
        pire = std::max(pire, std::abs(bas));
        std::cout << nom << ' ' << bas << ' ' << haut << ' ' << verdict << ' ' << echelle / 2
                  << '\n';
    }
    std::cout << "A CORRIGER " << corriger << "\nPIRE " << pire << '\n';
}
