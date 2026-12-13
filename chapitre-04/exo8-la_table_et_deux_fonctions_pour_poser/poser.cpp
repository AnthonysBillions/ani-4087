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

struct Point {
    long long x, y, z;
};

Point PoserSurTable(long long x, long long z, long long hauteur, long long dessus) {
    return {x, dessus + hauteur / 2, z};
}

Point PoserAuSol(long long x, long long z, long long hauteur) {
    return PoserSurTable(x, z, hauteur, 0);
}

void afficher(const std::string &nom, Point centre) {
    std::cout << nom << ' ' << centre.x << ' ' << centre.y << ' ' << centre.z << '\n';
}

int main() {
    long long l, p, h, ep, pied, tx, tz;
    std::cin >> l >> p >> h >> ep >> pied >> tx >> tz;
    afficher("PLATEAU", {tx, h - ep / 2, tz});
    for (int dz : {-1, 1}) {
        for (int dx : {-1, 1}) {
            afficher("PIED",
                     PoserAuSol(tx + dx * (l / 2 - pied), tz + dz * (p / 2 - pied), h - ep));
        }
    }
    int total;
    std::cin >> total;
    for (int i = 0; i < total; ++i) {
        std::string nom, lieu;
        long long sx, sy, sz, x, z;
        std::cin >> nom >> sx >> sy >> sz >> x >> z >> lieu;
        const auto centre = lieu == "TABLE" ? PoserSurTable(x, z, sy, h) : PoserAuSol(x, z, sy);
        afficher(nom, centre);
    }
}
