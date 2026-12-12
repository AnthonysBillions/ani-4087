#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>

struct Point {
    long long x = 0;
    long long z = 0;
};

Point operator+(Point a, Point b) {
    return {a.x + b.x, a.z + b.z};
}

struct Ecoute {
    long long distance;
    const char* cote;
};

Ecoute calculerEcoute(Point auditeur, Point source, Point droite) {
    const long long vx = source.x - auditeur.x;
    const long long vz = source.z - auditeur.z;
    const long long carre = vx * vx + vz * vz;
    auto distance = static_cast<long long>(std::sqrt(static_cast<long double>(carre)));
    if (distance + 1 <= carre / (distance + 1)) {
        ++distance;
    } else if (distance > 0 && distance > carre / distance) {
        --distance;
    }

    const long long lateral = vx * droite.x + vz * droite.z;
    const char* cote = "AXE";
    if (lateral > 0) {
        cote = "DROITE";
    } else if (lateral < 0) {
        cote = "GAUCHE";
    }
    return {distance, cote};
}

int main() {
    Point source;
    int nombre;
    if (!(std::cin >> source.x >> source.z >> nombre)) {
        return 0;
    }

    constexpr std::array<Point, 4> directions{{{1, 0}, {0, -1}, {-1, 0}, {0, 1}}};
    Point decalage;
    long long ecartMax = 0;
    for (int t = 1; t <= nombre; ++t) {
        Point tete, pas;
        int k;
        std::cin >> tete.x >> tete.z >> k >> pas.x >> pas.z;
        decalage = decalage + pas;
        const Point droite = directions[(k % 4 + 4) % 4];
        const Point auditeurAvec = tete + decalage;
        const auto avec = calculerEcoute(auditeurAvec, source, droite);
        const auto sans = calculerEcoute(tete, source, droite);
        ecartMax = std::max(ecartMax, std::abs(avec.distance - sans.distance));
        std::cout << t << " AVEC " << avec.distance << ' ' << avec.cote
                  << " SANS " << sans.distance << ' ' << sans.cote << '\n';
    }
    std::cout << "ECART_MAX " << ecartMax << '\n';
}
