#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    int largeur, champ, nombre;
    if (!(std::cin >> largeur >> champ >> nombre)) {
        return 0;
    }

    constexpr double radiansParDegre = 3.14159265358979323846 / 180.0;
    const double densite = static_cast<double>(largeur) / champ;
    const double demiAngleMinimal = 10.0 / densite * radiansParDegre;
    int lisibles = 0;
    std::cout << std::fixed << std::setprecision(1);

    for (int i = 0; i < nombre; ++i) {
        long long hauteur, distance;
        std::cin >> hauteur >> distance;
        const double angle = 2.0 * std::atan(hauteur / (2.0 * distance)) / radiansParDegre;
        const double pixels = angle * densite;
        const char* verdict = "ILLISIBLE";
        if (pixels >= 20.0) {
            verdict = "LISIBLE";
            ++lisibles;
        } else if (pixels >= 12.0) {
            verdict = "PENIBLE";
        }
        const auto minimale = static_cast<long long>(
            std::ceil(2.0 * distance * std::tan(demiAngleMinimal)));
        std::cout << hauteur << ' ' << distance << ' ' << pixels << ' ' << verdict
                  << ' ' << minimale << '\n';
    }

    std::cout << "LISIBLES " << lisibles << " SUR " << nombre << '\n';
}
