#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

struct Pose {
    long long instant, x;
    int lacet;
};

int main() {
    int nombre;
    if (!(std::cin >> nombre)) {
        return 0;
    }

    std::vector<Pose> poses(nombre);
    for (auto& pose : poses) {
        std::cin >> pose.instant >> pose.x >> pose.lacet;
    }
    int images;
    std::cin >> images;
    std::size_t index = 0;
    long double sautBrut = 0, sautLisse = 0, ancienneBrute = 0, ancienneLisse = 0;
    std::cout << std::fixed << std::setprecision(1);
    for (int i = 0; i < images; ++i) {
        long long u;
        std::cin >> u;
        while (index + 1 < poses.size() && poses[index + 1].instant <= u) {
            ++index;
        }
        const auto& a = poses[index];
        long double x = a.x, lacet = a.lacet;
        if (u > a.instant && index + 1 < poses.size()) {
            const auto& b = poses[index + 1];
            const auto f = (static_cast<long double>(u) - a.instant) /
                           (static_cast<long double>(b.instant) - a.instant);
            x += f * (static_cast<long double>(b.x) - a.x);
            const int ecart = (b.lacet - a.lacet + 540) % 360 - 180;
            lacet = std::fmod(lacet + f * ecart + 360.0L, 360.0L);
        }
        if (i > 0) {
            sautBrut = std::max(sautBrut, std::abs(a.x - ancienneBrute));
            sautLisse = std::max(sautLisse, std::abs(x - ancienneLisse));
        }
        ancienneBrute = a.x;
        ancienneLisse = x;
        std::cout << u << " BRUT " << a.x << ' ' << a.lacet << " LISSE "
                  << static_cast<double>(x) << ' ' << static_cast<double>(lacet) << '\n';
    }
    std::cout << "SAUT_MAX BRUT " << static_cast<double>(sautBrut) << " LISSE "
              << static_cast<double>(sautLisse) << '\n';
}
