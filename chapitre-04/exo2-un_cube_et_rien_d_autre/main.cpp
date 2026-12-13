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
    int total, visibles = 0;
    std::cin >> total;
    for (int i = 0; i < total; ++i) {
        std::string nom;
        std::uint32_t bits;
        long long sx, sy, sz, distance, lumieres, ambiante, proche;
        std::cin >> nom >> bits >> sx >> sy >> sz >> distance >> lumieres >> ambiante >> proche;
        const auto avant = distance - sz / 2;
        const char *verdict = "VISIBLE";
        if ((bits & 2u) == 0) {
            verdict = "RENDER3D ETEINT";
        } else if (sx == 0 || sy == 0 || sz == 0) {
            verdict = "ECHELLE NULLE";
        } else if (avant <= 0) {
            verdict = "CAMERA DANS LE CUBE";
        } else if (avant < proche) {
            verdict = "COUPE PAR LE PLAN PROCHE";
        } else if (lumieres == 0 && ambiante == 0) {
            verdict = "PAS DE LUMIERE";
        } else {
            ++visibles;
        }
        std::cout << nom << ' ' << verdict << '\n';
    }
    std::cout << "VISIBLES " << visibles << "\nEN PANNE " << total - visibles << '\n';
}
