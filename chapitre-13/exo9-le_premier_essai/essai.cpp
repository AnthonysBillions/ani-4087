#include <algorithm>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

struct Evenement {
    long long instant;
    std::string genre;
};

enum class Risque { Nul, Faible, Fort, TresFort };

Risque risque(const std::string& genre) {
    if (genre == "TETE" || genre == "MARCHE") {
        return Risque::Nul;
    }
    if (genre == "CONSTANTE") {
        return Risque::Faible;
    }
    if (genre == "ACCELERE" || genre == "VERTICAL") {
        return Risque::Fort;
    }
    return Risque::TresFort;
}

int main() {
    long long duree;
    int nombre;
    if (!(std::cin >> duree >> nombre)) {
        return 0;
    }

    std::vector<Evenement> mouvements;
    std::optional<Evenement> premierSigne;
    for (int i = 0; i < nombre; ++i) {
        Evenement evenement;
        std::string type;
        std::cin >> evenement.instant >> type >> evenement.genre;
        if (type == "MOUVEMENT") {
            mouvements.push_back(evenement);
        } else if (!premierSigne) {
            premierSigne = evenement;
        }
    }

    constexpr const char* etiquettes[] = {"NUL", "FAIBLE", "FORT", "TRES_FORT"};
    const long long arret = premierSigne ? premierSigne->instant : duree;
    long long conflit = 0;
    if (mouvements.empty()) {
        std::cout << "SEGMENT AUCUN\n";
    }
    for (std::size_t i = 0; i < mouvements.size(); ++i) {
        const auto& mouvement = mouvements[i];
        const long long fin = i + 1 < mouvements.size() ? mouvements[i + 1].instant : duree;
        const auto niveau = risque(mouvement.genre);
        std::cout << "SEGMENT " << mouvement.instant << ' ' << fin << ' ' << mouvement.genre
                  << ' ' << etiquettes[static_cast<int>(niveau)] << '\n';
        if (niveau == Risque::Fort || niveau == Risque::TresFort) {
            conflit += std::max(0LL, std::min(fin, arret) - mouvement.instant);
        }
    }

    std::cout << "PREMIER_SIGNE ";
    if (premierSigne) {
        std::cout << premierSigne->instant << ' ' << premierSigne->genre << '\n';
    } else {
        std::cout << "AUCUN\n";
    }
    std::cout << "ARRET " << arret << "\nCONFLIT " << conflit
              << "\nDE_TROP " << duree - arret << '\n';
}
