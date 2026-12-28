#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

struct Point {
    long long x, z;
};

struct Mur {
    Point debut, fin;
};

long long aimanter(long long valeur, long long pas) {
    const auto reste = valeur % pas;
    const auto distance = reste < 0 ? -reste : reste;
    const auto multiple = valeur - reste;
    if (distance < pas - distance) {
        return multiple;
    }
    return reste < 0 ? multiple - pas : multiple + pas;
}

int main() {
    long long pas;
    int nombre;
    if (!(std::cin >> pas >> nombre)) {
        return 0;
    }

    std::vector<Mur> murs;
    for (int i = 1; i <= nombre; ++i) {
        std::string mode;
        Mur mur;
        std::cin >> mode >> mur.debut.x >> mur.debut.z >> mur.fin.x >> mur.fin.z;
        if (mode == "AIMANTE") {
            mur.debut = {aimanter(mur.debut.x, pas), aimanter(mur.debut.z, pas)};
            mur.fin = {aimanter(mur.fin.x, pas), aimanter(mur.fin.z, pas)};
        }
        murs.push_back(mur);
        std::cout << i << ' ' << mur.debut.x << ' ' << mur.debut.z << ' ' << mur.fin.x
                  << ' ' << mur.fin.z << '\n';
    }

    int joints = 0;
    long double maxCarre = 0;
    for (std::size_t i = 0; i < murs.size(); ++i) {
        const auto a = murs[i].fin;
        const auto b = murs[(i + 1) % murs.size()].debut;
        const auto ex = static_cast<long double>(a.x) - b.x;
        const auto ez = static_cast<long double>(a.z) - b.z;
        joints += a.x == b.x && a.z == b.z;
        maxCarre = std::max(maxCarre, ex * ex + ez * ez);
    }
    std::cout << "JOINTS " << joints << " SUR " << nombre << "\nFENTE_MAX "
              << static_cast<unsigned long long>(std::sqrt(maxCarre)) << '\n';
}
