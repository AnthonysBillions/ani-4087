#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

struct Pose {
    long long x = 0, y = 0;
    int k = 0;
};

std::istream &operator>>(std::istream &flux, Pose &p) { return flux >> p.x >> p.y >> p.k; }

std::ostream &operator<<(std::ostream &flux, Pose p) {
    return flux << p.x << ' ' << p.y << ' ' << p.k;
}

Pose composer(Pose a, Pose b) {
    const long long x[] = {b.x, -b.y, -b.x, b.y};
    const long long y[] = {b.y, b.x, -b.y, -b.x};
    return {a.x + x[a.k], a.y + y[a.k], (a.k + b.k) % 4};
}

int plusProche(const std::vector<Pose> &objets, Pose main) {
    long double meilleur = 22501;
    int indice = -1;
    for (std::size_t j = 0; j < objets.size(); ++j) {
        const auto dx = static_cast<long double>(objets[j].x) - main.x;
        const auto dy = static_cast<long double>(objets[j].y) - main.y;
        const auto d = dx * dx + dy * dy;
        if (d <= 22500 && d < meilleur) {
            meilleur = d;
            indice = static_cast<int>(j);
        }
    }
    return indice;
}

int main() {
    int n, total, saisies = 0, ratees = 0, prise = -1;
    std::cin >> n >> total;
    std::vector<Pose> objets(n);
    for (auto &p : objets) {
        std::cin >> p;
    }
    bool precedent = false;
    Pose attache;
    for (int t = 1; t <= total; ++t) {
        Pose main;
        bool b;
        std::cin >> main >> b;
        const bool appui = b && !precedent;
        precedent = b;
        if (!b) {
            prise = -1;
        } else if (appui) {
            prise = plusProche(objets, main);
            if (prise >= 0) {
                const auto inverse = composer({0, 0, (4 - main.k) % 4}, {-main.x, -main.y, 0});
                attache = composer(inverse, objets[prise]);
                ++saisies;
            } else {
                ++ratees;
            }
        }
        if (prise >= 0) {
            objets[prise] = composer(main, attache);
            std::cout << t << " TIENT " << prise + 1 << ' ' << objets[prise] << '\n';
        } else {
            std::cout << t << (appui ? " RATE\n" : " LIBRE\n");
        }
    }
    std::cout << "SAISIES " << saisies << "\nRATEES " << ratees << '\n';
    for (int i = 0; i < n; ++i) {
        std::cout << "OBJET " << i + 1 << ' ' << objets[i] << '\n';
    }
}
