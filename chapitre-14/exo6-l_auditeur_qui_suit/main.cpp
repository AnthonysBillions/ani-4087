#include <cmath>
#include <iomanip>
#include <iostream>
#include <set>
#include <string>
#include <utility>

int main() {
    long long hx, hy, hz, sx, sy, sz;
    std::string mode;
    int nombre;
    if (!(std::cin >> hx >> hy >> hz >> sx >> sy >> sz >> mode >> nombre)) {
        return 0;
    }

    constexpr double radiansParDegre = 3.14159265358979323846 / 180.0;
    const double vx = (static_cast<double>(sx) - hx) / 100.0;
    const double vy = (static_cast<double>(sy) - hy) / 100.0;
    const double vz = (static_cast<double>(sz) - hz) / 100.0;
    const double distance = std::sqrt(vx * vx + vy * vy + vz * vz);
    const double attenuation = distance > 1.0 ? 1.0 / distance : 1.0;
    std::set<std::pair<long long, long long>> couples;
    long long premierLacet = 0;
    std::cout << std::fixed << std::setprecision(3);

    for (int i = 0; i < nombre; ++i) {
        long long lacet;
        std::cin >> lacet;
        if (i == 0) {
            premierLacet = lacet;
        }
        double gauche = 1.0, droite = 1.0;
        if (distance != 0.0) {
            const long long direction = mode == "FIGEE" ? premierLacet : lacet;
            const double angle = (direction % 360) * radiansParDegre;
            const double c = (vx * std::cos(angle) - vz * std::sin(angle)) / distance;
            gauche = attenuation * (1.0 - c) / 2.0;
            droite = attenuation * (1.0 + c) / 2.0;
        }

        const char* cote = "INCERTAIN";
        if (droite > 1.3 * gauche) {
            cote = "DROITE";
        } else if (gauche > 1.3 * droite) {
            cote = "GAUCHE";
        }
        const long long g = std::llround(gauche * 1000.0);
        const long long d = std::llround(droite * 1000.0);
        couples.emplace(g, d);
        std::cout << lacet << ' ' << g / 1000.0 << ' ' << d / 1000.0 << ' ' << cote << '\n';
    }
    std::cout << "DIFFERENTES " << couples.size() << '\n';
}
