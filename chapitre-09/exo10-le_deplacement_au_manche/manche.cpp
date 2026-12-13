#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

std::set<std::string> commandes(int n) {
    std::set<std::string> saisies;
    for (int i = 0; i < n; ++i) {
        std::string mot;
        std::cin >> mot;
        saisies.insert(mot);
    }
    return saisies;
}

int main() {
    int total, diagonales = 0;
    long long v, xMonde = 0, zMonde = 0;
    std::cin >> v >> total;
    const int avantX[] = {0, -1, 0, 1}, avantZ[] = {-1, 0, 1, 0};
    const int droiteX[] = {1, 0, -1, 0}, droiteZ[] = {0, -1, 0, 1};
    for (int t = 1; t <= total; ++t) {
        int k, n;
        std::cin >> k >> n;
        const auto saisies = commandes(n);
        const auto tient = [&](const std::string &nom) { return saisies.count(nom) != 0; };
        const int x = tient("F_DROITE") - tient("F_GAUCHE");
        const int y = tient("F_HAUT") - tient("F_BAS");
        xMonde += v * (y * avantX[k] + x * droiteX[k]);
        zMonde += v * (y * avantZ[k] + x * droiteZ[k]);
        diagonales += x != 0 && y != 0;
        std::cout << t << ' ' << x << ',' << y << ' ' << xMonde << ' ' << zMonde << '\n';
    }
    std::cout << "DECALAGE " << xMonde << ' ' << zMonde << "\nDIAGONALES " << diagonales
              << '\n';
}
