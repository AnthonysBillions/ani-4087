#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <vector>

struct Point {
    long long x;
    long long z;
};

struct Segment {
    Point a;
    Point b;
};

long long orientation(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.z - a.z) - (b.z - a.z) * (c.x - a.x);
}

bool dansBornes(Point p, Segment s) {
    return std::min(s.a.x, s.b.x) <= p.x && p.x <= std::max(s.a.x, s.b.x)
        && std::min(s.a.z, s.b.z) <= p.z && p.z <= std::max(s.a.z, s.b.z);
}

bool signesOpposes(long long a, long long b) {
    return (a < 0 && b > 0) || (a > 0 && b < 0);
}

bool seTouchent(Segment rayon, Segment mur) {
    const long long a = orientation(rayon.a, rayon.b, mur.a);
    const long long b = orientation(rayon.a, rayon.b, mur.b);
    const long long c = orientation(mur.a, mur.b, rayon.a);
    const long long d = orientation(mur.a, mur.b, rayon.b);
    return (a == 0 && dansBornes(mur.a, rayon)) || (b == 0 && dansBornes(mur.b, rayon))
        || (c == 0 && dansBornes(rayon.a, mur)) || (d == 0 && dansBornes(rayon.b, mur))
        || (signesOpposes(a, b) && signesOpposes(c, d));
}

bool bloque(Segment rayon, const std::vector<Segment>& murs) {
    return std::any_of(murs.begin(), murs.end(), [rayon](Segment mur) {
        return seTouchent(rayon, mur);
    });
}

int main() {
    long long ecart;
    Point source;
    int nombreMurs;
    if (!(std::cin >> ecart >> source.x >> source.z >> nombreMurs)) {
        return 0;
    }

    std::vector<Segment> murs(nombreMurs);
    for (auto& mur : murs) {
        std::cin >> mur.a.x >> mur.a.z >> mur.b.x >> mur.b.z;
    }
    int nombrePositions;
    std::cin >> nombrePositions;
    const std::array<Point, 3> cibles{
        source, Point{source.x + ecart, source.z}, Point{source.x, source.z + ecart}};
    int precedentUn = 0, precedentTrois = 0;
    int sautUn = 0, sautTrois = 0;

    for (int i = 1; i <= nombrePositions; ++i) {
        Point auditeur;
        std::cin >> auditeur.x >> auditeur.z;
        const int b1 = bloque({auditeur, cibles[0]}, murs);
        const int b3 = b1 + bloque({auditeur, cibles[1]}, murs)
                     + bloque({auditeur, cibles[2]}, murs);
        const int v1 = 1000 - 700 * b1;
        const int c1 = 1000 - 900 * b1;
        const int v3 = 1000 - (700 * b3 + 1) / 3;
        const int c3 = 1000 - 300 * b3;
        if (i > 1) {
            sautUn = std::max(sautUn, std::abs(v1 - precedentUn));
            sautTrois = std::max(sautTrois, std::abs(v3 - precedentTrois));
        }
        precedentUn = v1;
        precedentTrois = v3;
        std::cout << i << " UN " << b1 << ' ' << v1 << ' ' << c1
                  << " TROIS " << b3 << ' ' << v3 << ' ' << c3 << '\n';
    }
    std::cout << "SAUT_MAX UN " << sautUn << " TROIS " << sautTrois << '\n';
}
