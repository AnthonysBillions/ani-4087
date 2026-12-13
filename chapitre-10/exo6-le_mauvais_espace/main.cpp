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
    int total;
    std::cin >> ancre >> total;
    int justes = 0;
    for (int i = 1; i <= total; ++i) {
        char demande, couche;
        Pose p;
        std::cin >> demande >> couche >> p;
        const Pose vraie = demande == 'L' ? composer(ancre, p) : p;
        const Pose crue = couche == 'L' ? composer(ancre, p) : p;
        const auto dx = crue.x - vraie.x, dy = crue.y - vraie.y, dz = crue.z - vraie.z;
        const int dk = (crue.k - vraie.k + 4) % 4;
        std::cout << i << " CRU " << crue.x << ' ' << crue.y << ' ' << crue.z << ' ' << crue.k
                  << '\n';
        std::cout << i << " ECART " << dx << ' ' << dy << ' ' << dz << ' ' << dk << '\n';
        justes += dx == 0 && dy == 0 && dz == 0 && dk == 0;
    }
    std::cout << "JUSTES " << justes << "\nFAUSSES " << total - justes << '\n';
}
