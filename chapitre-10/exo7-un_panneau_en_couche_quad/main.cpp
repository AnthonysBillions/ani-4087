#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

struct Pose {
    long long x, y, z;
    int k;
};

Pose composer(Pose a, Pose p) {
    const long long xs[] = {p.x, p.z, -p.x, -p.z};
    const long long zs[] = {p.z, -p.x, -p.z, p.x};
    return {a.x + xs[a.k], a.y + p.y, a.z + zs[a.k], (a.k + p.k) % 4};
}

std::istream &operator>>(std::istream &flux, Pose &p) {
    return flux >> p.x >> p.y >> p.z >> p.k;
}

int main() {
    Pose ancre;
    long long ex, ey, ez;
    int total;
    std::cin >> ancre >> ex >> ey >> ez >> total;
    for (int i = 1; i <= total; ++i) {
        char espace;
        Pose centre;
        long long largeur, hauteur;
        std::cin >> espace >> centre >> largeur >> hauteur;
        if (espace != 'S') {
            centre = composer(ancre, centre);
        }
        std::cout << "PANNEAU " << i << ' ' << (espace == 'S' ? "STAGE" : "LOCAL") << '\n';
        const long long x[] = {-largeur / 2, largeur / 2, largeur / 2, -largeur / 2};
        const long long y[] = {-hauteur / 2, -hauteur / 2, hauteur / 2, hauteur / 2};
        for (int coin = 0; coin < 4; ++coin) {
            const auto p = composer(centre, {x[coin], y[coin], 0, 0});
            std::cout << p.x << ' ' << p.y << ' ' << p.z << '\n';
        }
        const auto d = std::hypot(static_cast<long double>(centre.x) - ex,
                                  static_cast<long double>(centre.y) - ey,
                                  static_cast<long double>(centre.z) - ez);
        std::cout << "DISTANCE " << std::llround(d) << '\n';
    }
    std::cout << "PANNEAUX " << total << '\n';
}
