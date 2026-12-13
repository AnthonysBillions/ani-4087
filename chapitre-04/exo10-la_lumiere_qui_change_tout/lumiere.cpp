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
    long long ambiante;
    int total;
    std::cin >> ambiante >> total;
    const char *faces[] = {"SOL", "FOND", "ENTREE", "GAUCHE", "DROIT"};
    for (int i = 0; i < total; ++i) {
        std::string nom;
        long double dx, dy, dz, intensite;
        std::cin >> nom >> dx >> dy >> dz >> intensite;
        const auto norme = std::hypot(dx, dy, dz);
        const long double proj[] = {-dy, -dz, dz, -dx, dx};
        long long plus = ambiante, moins = ambiante;
        for (int j = 0; j < 5; ++j) {
            const auto c = norme == 0 ? 0 : std::max(0.L, proj[j]) / norme;
            const auto lux = std::llround(ambiante + intensite * c);
            if (j == 0) {
                moins = lux;
            }
            plus = std::max(plus, lux);
            moins = std::min(moins, lux);
            std::cout << nom << ' ' << faces[j] << ' ' << lux << '\n';
        }
        std::cout << nom << " CONTRASTE " << plus - moins << '\n';
    }
}
