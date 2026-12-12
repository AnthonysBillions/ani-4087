#include <iostream>

long long pas(long long ecart) {
    if (ecart == -1 || ecart == 1) {
        return ecart;
    }
    return ecart / 2;
}

void afficherLecture(const char* ancrage, long long essai) {
    std::cout << ancrage;
    if (essai >= 0) {
        std::cout << " LU " << essai << '\n';
    } else {
        std::cout << " JAMAIS\n";
    }
}

int main() {
    long long angle, tolerance, nombre;
    if (!(std::cin >> angle >> tolerance >> nombre)) {
        return 0;
    }

    long long lacetMonde = 0, lacetTete = 0;
    long long premierMonde = -1, premierTete = -1;
    const bool teteLisible = -tolerance <= angle && angle <= tolerance;
    if (teteLisible) {
        premierTete = 0;
    }
    for (long long t = 0; t <= nombre; ++t) {
        if (t != 0) {
            lacetMonde += pas(angle - lacetMonde);
            lacetTete += pas(angle);
        }
        const long long ecartMonde = angle - lacetMonde;
        if (premierMonde == -1 && -tolerance <= ecartMonde && ecartMonde <= tolerance) {
            premierMonde = t;
        }
        std::cout << t << ' ' << lacetMonde << ' ' << ecartMonde << ' '
                  << lacetTete << ' ' << angle << '\n';
    }
    afficherLecture("MONDE", premierMonde);
    afficherLecture("TETE", premierTete);
}
