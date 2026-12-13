#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

struct Point {
    long long x, y, z;
};

std::istream &operator>>(std::istream &flux, Point &p) { return flux >> p.x >> p.y >> p.z; }

std::ostream &operator<<(std::ostream &flux, Point p) {
    return flux << p.x << ' ' << p.y << ' ' << p.z;
}

Point transformer(Point origine, int k, Point p) {
    const long long x[] = {p.x, p.z, -p.x, -p.z};
    const long long z[] = {p.z, -p.x, -p.z, p.x};
    return {origine.x + x[k], origine.y + p.y, origine.z + z[k]};
}

std::string prise(const std::vector<Point> &objets, Point main) {
    long double minimum = 22501;
    std::string resultat = "AUCUNE";
    for (std::size_t i = 0; i < objets.size(); ++i) {
        const auto dx = static_cast<long double>(objets[i].x) - main.x;
        const auto dy = static_cast<long double>(objets[i].y) - main.y;
        const auto dz = static_cast<long double>(objets[i].z) - main.z;
        const auto d = dx * dx + dy * dy + dz * dz;
        if (d <= 22500 && d < minimum) {
            minimum = d;
            resultat = std::to_string(i + 1);
        }
    }
    return resultat;
}

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<Point, int>> tetes(n);
    std::vector<Point> objets(m);
    for (auto &[p, k] : tetes) {
        std::cin >> p >> k;
    }
    for (auto &o : objets) {
        std::cin >> o;
    }
    const Point paume{180, -300, -250}, visee{180, -250, -400};
    for (int i = 0; i < n; ++i) {
        const auto [p, k] = tetes[i];
        const Point pd = transformer(p, k, paume), vd = transformer(p, k, visee);
        const Point pg = transformer(p, k, {-paume.x, paume.y, paume.z});
        const Point vg = transformer(p, k, {-visee.x, visee.y, visee.z});
        std::cout << "TETE " << i + 1 << "\nPAUME D " << pd << "\nVISEE D " << vd
                  << "\nPAUME G " << pg << "\nVISEE G " << vg << "\nSAISIE PAUME "
                  << prise(objets, pd) << "\nSAISIE VISEE " << prise(objets, vd) << '\n';
    }
    std::cout << "ECART " << std::llround(std::hypot(visee.y - paume.y, visee.z - paume.z))
              << '\n';
}
