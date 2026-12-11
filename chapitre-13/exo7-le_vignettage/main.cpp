#include <algorithm>
#include <iostream>

int main() {
    long long vitesseMax, fermetureMax, fermetureParImage, ouvertureParImage, cadence;
    int nombreImages;
    if (!(std::cin >> vitesseMax >> fermetureMax >> fermetureParImage >> ouvertureParImage
                  >> cadence >> nombreImages)) {
        return 0;
    }

    long long fermeture = 0, maximum = 0;
    int imagesAssombries = 0;
    for (int i = 1; i <= nombreImages; ++i) {
        long long vitesse;
        std::cin >> vitesse;
        const long long cible = fermetureMax * std::min(vitesse, vitesseMax) / vitesseMax;
        if (cible > fermeture) {
            fermeture += std::min(fermetureParImage, cible - fermeture);
        } else {
            fermeture -= std::min(ouvertureParImage, fermeture - cible);
        }

        maximum = std::max(maximum, fermeture);
        if (fermeture > 0) {
            ++imagesAssombries;
        }
        std::cout << i << ' ' << cible << ' ' << fermeture << '\n';
    }

    const long long imagesFermeture =
        fermetureMax / fermetureParImage + (fermetureMax % fermetureParImage != 0);
    const long long imagesOuverture =
        fermetureMax / ouvertureParImage + (fermetureMax % ouvertureParImage != 0);
    std::cout << "FERMETURE " << imagesFermeture << " IMAGES "
              << imagesFermeture * 1000 / cadence << " MS\n";
    std::cout << "OUVERTURE " << imagesOuverture << " IMAGES "
              << imagesOuverture * 1000 / cadence << " MS\n";
    std::cout << "MAX " << maximum << " IMAGES_ASSOMBRIES " << imagesAssombries << '\n';
}
