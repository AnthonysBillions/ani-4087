#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

struct Reglage {
    std::string modele;
    double minimum;
    double maximum;
    double chute;
};

double gain(const Reglage& reglage, long long distance) {
    const double d = static_cast<double>(distance);
    if (reglage.modele == "INVERSE") {
        if (d < reglage.minimum) {
            return 1.0;
        }
        if (d > reglage.maximum) {
            return 0.0;
        }
        return reglage.minimum / (reglage.minimum + reglage.chute * (d - reglage.minimum));
    }
    if (reglage.modele == "LINEAIRE") {
        const double largeur = reglage.maximum - reglage.minimum;
        return std::clamp(1.0 - reglage.chute * (d - reglage.minimum) / largeur, 0.0, 1.0);
    }
    if (reglage.modele == "EXPONENTIEL" && d >= reglage.minimum) {
        return std::clamp(std::pow(d / reglage.minimum, -reglage.chute), 0.0, 1.0);
    }
    return 1.0;
}

int main() {
    int nombreReglages;
    if (!(std::cin >> nombreReglages)) {
        return 0;
    }
    std::vector<Reglage> reglages(nombreReglages);
    for (auto& reglage : reglages) {
        int centiemes;
        std::cin >> reglage.modele >> reglage.minimum >> reglage.maximum >> centiemes;
        reglage.chute = centiemes / 100.0;
    }

    int nombreDistances;
    std::cin >> nombreDistances;
    std::vector<long long> distances(nombreDistances);
    for (auto& distance : distances) {
        std::cin >> distance;
    }

    std::cout << std::fixed << std::setprecision(3);
    for (int i = 0; i < nombreReglages; ++i) {
        long long minimum = 0, maximum = 0;
        for (int j = 0; j < nombreDistances; ++j) {
            const auto arrondi = std::llround(1000.0 * gain(reglages[i], distances[j]));
            if (j == 0) {
                minimum = maximum = arrondi;
            } else {
                minimum = std::min(minimum, arrondi);
                maximum = std::max(maximum, arrondi);
            }
            std::cout << i + 1 << ' ' << distances[j] << ' ' << arrondi / 1000.0 << '\n';
        }
        std::cout << i + 1 << " ECART " << (maximum - minimum) / 1000.0 << '\n';
    }
}
