#include <array>
#include <iostream>

struct Point {
    long long x;
    long long z;
};

Point operator+(Point a, Point b) {
    return {a.x + b.x, a.z + b.z};
}

Point tourner(Point p, int quart) {
    const std::array<Point, 4> positions{p, Point{p.z, -p.x}, Point{-p.x, -p.z}, Point{-p.z, p.x}};
    return positions[quart];
}

int normaliser(int quart) {
    return (quart % 4 + 4) % 4;
}

int main() {
    Point monde, corps, localTete, localMain;
    int nombre;
    if (!(std::cin >> monde.x >> monde.z >> corps.x >> corps.z
                  >> localTete.x >> localTete.z >> localMain.x >> localMain.z >> nombre)) {
        return 0;
    }

    constexpr std::array<const char*, 4> noms{"MONDE", "CORPS", "MAIN", "TETE"};
    std::array<int, noms.size()> comptes{};
    for (int t = 1; t <= nombre; ++t) {
        Point tete, main;
        int lacetTete, lacetMain;
        std::cin >> tete.x >> tete.z >> lacetTete >> main.x >> main.z >> lacetMain;
        const int quartTete = normaliser(lacetTete);
        const int quartMain = normaliser(lacetMain);
        const Point avant = tourner({0, -1}, quartTete);
        const Point droite = tourner({1, 0}, quartTete);
        const std::array<Point, noms.size()> panneaux{
            monde, tete + corps, main + tourner(localMain, quartMain),
            tete + tourner(localTete, quartTete)};

        for (std::size_t i = 0; i < panneaux.size(); ++i) {
            const auto& panneau = panneaux[i];
            const Point relatif{panneau.x - tete.x, panneau.z - tete.z};
            const long long f = relatif.x * avant.x + relatif.z * avant.z;
            const long long g = relatif.x * droite.x + relatif.z * droite.z;
            const bool vu = f > 0 && -f <= g && g <= f;
            if (vu) {
                ++comptes[i];
            }
            std::cout << t << ' ' << noms[i] << ' ' << panneau.x << ' ' << panneau.z
                      << (vu ? " VU\n" : " HORS\n");
        }
    }

    std::cout << "VU";
    for (std::size_t i = 0; i < noms.size(); ++i) {
        std::cout << ' ' << noms[i] << ' ' << comptes[i];
    }
    std::cout << '\n';
}
