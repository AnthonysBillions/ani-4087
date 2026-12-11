#include <cmath>
#include <iostream>

int main() {
    long long vitesse;
    int zoneMorte, nombreImages;
    if (!(std::cin >> vitesse >> zoneMorte >> nombreImages)) {
        return 0;
    }
    if (nombreImages == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    constexpr double radiansParDegre = 3.14159265358979323846 / 180.0;
    const double seuil = zoneMorte / 1000.0;
    double x = 0.0, z = 0.0, distance = 0.0;
    for (int i = 1; i <= nombreImages; ++i) {
        double lacet, tangage;
        int sx, sy;
        long long duree;
        std::cin >> lacet >> tangage >> sx >> sy >> duree;
        const int normeCarree = sx * sx + sy * sy;
        const char* etat = "ZONE_MORTE";
        if (normeCarree >= zoneMorte * zoneMorte) {
            const double projection = std::cos(tangage * radiansParDegre);
            double avantX = -std::sin(lacet * radiansParDegre) * projection;
            double avantZ = -std::cos(lacet * radiansParDegre) * projection;
            const double normeAvant = std::sqrt(avantX * avantX + avantZ * avantZ);
            etat = "VERTICAL";
            if (normeAvant > 0.0001) {
                avantX /= normeAvant;
                avantZ /= normeAvant;
                const double a = std::sqrt(normeCarree) / 1000.0;
                const double partUtile = (a - seuil) / (1.0 - seuil);
                const double pas = vitesse * partUtile * duree / 1000.0;
                const double nx = sx / (1000.0 * a);
                const double ny = sy / (1000.0 * a);
                const double px = (avantX * ny - avantZ * nx) * pas;
                const double pz = (avantZ * ny + avantX * nx) * pas;
                x += px;
                z += pz;
                distance += std::sqrt(px * px + pz * pz);
                etat = "MARCHE";
            }
        }
        std::cout << i << ' ' << std::llround(x) << ' ' << std::llround(z) << ' ' << etat << '\n';
    }
    std::cout << "DISTANCE " << std::llround(distance) << '\n';
}
