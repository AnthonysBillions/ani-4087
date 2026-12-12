#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    int largeur, champ, nombre;
    long long px, pz, nx, nz, hauteur;
    if (!(std::cin >> largeur >> champ >> px >> pz >> nx >> nz >> hauteur >> nombre)) {
        return 0;
    }

    constexpr double radiansParDegre = 3.14159265358979323846 / 180.0;
    const double densite = static_cast<double>(largeur) / champ;
    double distanceMax = 0.0;
    int lisibles = 0;
    std::cout << std::fixed << std::setprecision(1);

    for (int i = 1; i <= nombre; ++i) {
        long long x, z;
        std::cin >> x >> z;
        const long long vx = x - px;
        const long long vz = z - pz;
        if (vx * nx + vz * nz <= 0) {
            std::cout << i << " DOS\n";
            continue;
        }
        const double distance = std::hypot(static_cast<double>(vx), static_cast<double>(vz));
        const bool proche = -500 < vx && vx < 500 && -500 < vz && vz < 500
                            && vx * vx + vz * vz < 250000;
        if (proche) {
            std::cout << i << ' ' << std::llround(distance) << " TROP_PRES\n";
            continue;
        }

        distanceMax = std::max(distanceMax, distance);
        const double angle = 2.0 * std::atan(hauteur / (2.0 * distance)) / radiansParDegre;
        const double pixels = angle * densite;
        const char* verdict = "ILLISIBLE";
        if (pixels >= 20.0) {
            verdict = "LISIBLE";
            ++lisibles;
        } else if (pixels >= 12.0) {
            verdict = "PENIBLE";
        }
        std::cout << i << ' ' << std::llround(distance) << ' ' << pixels << ' ' << verdict << '\n';
    }

    std::cout << "LISIBLE " << lisibles << " SUR " << nombre << '\n';
    if (distanceMax == 0.0) {
        std::cout << "HAUTEUR_MIN AUCUNE\n";
    } else {
        const double demiAngleMinimal = 10.0 / densite * radiansParDegre;
        const auto minimale = static_cast<long long>(
            std::ceil(2.0 * distanceMax * std::tan(demiAngleMinimal)));
        std::cout << "HAUTEUR_MIN " << minimale << '\n';
    }
}
