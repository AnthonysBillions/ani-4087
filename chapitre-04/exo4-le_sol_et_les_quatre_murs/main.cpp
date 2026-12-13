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

struct Rectangle {
    long long xmin, xmax, zmin, zmax;

    bool contient(Rectangle cible) const {
        return xmin <= cible.xmin && xmax >= cible.xmax && zmin <= cible.zmin &&
               zmax >= cible.zmax;
    }
};

int main() {
    long long cote, e;
    int total;
    std::cin >> cote >> e >> total;
    const auto h = cote / 2;
    std::vector<Rectangle> murs;
    for (int i = 0; i < total; ++i) {
        std::string nom;
        long long x, z, sx, sz;
        std::cin >> nom >> x >> z >> sx >> sz;
        const Rectangle mur{x - sx / 2, x + sx / 2, z - sz / 2, z + sz / 2};
        murs.push_back(mur);
        std::cout << nom << ' ' << mur.xmin << ' ' << mur.xmax << ' ' << mur.zmin << ' '
                  << mur.zmax << '\n';
    }
    const Rectangle coins[] = {{-h - e, -h, -h - e, -h},
                               {h, h + e, -h - e, -h},
                               {-h - e, -h, h, h + e},
                               {h, h + e, h, h + e}};
    const char *noms[] = {"FOND_GAUCHE", "FOND_DROIT", "ENTREE_GAUCHE", "ENTREE_DROIT"};
    int trous = 0;
    for (int i = 0; i < 4; ++i) {
        const bool bouche = std::any_of(murs.begin(), murs.end(),
                                        [&](Rectangle mur) { return mur.contient(coins[i]); });
        trous += !bouche;
        std::cout << noms[i] << ' ' << (bouche ? "BOUCHE" : "TROU") << '\n';
    }
    std::cout << "TROUS " << trous << '\n';
}
