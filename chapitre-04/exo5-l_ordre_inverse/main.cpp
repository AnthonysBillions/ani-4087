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
    int total, deplaces = 0;
    long long pire = 0;
    std::cin >> total;
    for (int i = 0; i < total; ++i) {
        std::string nom;
        long long tx, ty, tz, sx, sy, sz;
        std::cin >> nom >> tx >> ty >> tz >> sx >> sy >> sz;
        const long long x = sx * tx / 1000, y = sy * ty / 1000, z = sz * tz / 1000;
        const auto ecart = std::max({std::abs(x - tx), std::abs(y - ty), std::abs(z - tz)});
        deplaces += ecart != 0;
        pire = std::max(pire, ecart);
        std::cout << nom << ' ' << x << ' ' << y << ' ' << z << ' ' << ecart << '\n';
    }
    std::cout << "DEPLACES " << deplaces << "\nPIRE " << pire << '\n';
}
