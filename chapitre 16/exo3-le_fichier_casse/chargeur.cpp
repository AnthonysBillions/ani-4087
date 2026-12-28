#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

std::vector<std::string> mots(const std::string& ligne) {
    std::istringstream flux(ligne);
    std::vector<std::string> resultat;
    for (std::string mot; flux >> mot;) {
        resultat.push_back(mot);
    }
    return resultat;
}

bool lireIdentifiant(const std::string& mot, std::uint64_t& id) {
    const char* debut = mot.data();
    const char* fin = debut + mot.size();
    if (debut != fin && *debut == '+') {
        ++debut;
    }
    const auto r = std::from_chars(debut, fin, id);
    return r.ec == std::errc{} && r.ptr == fin && id > 0;
}

bool lireNombres(const std::vector<std::string>& champs, double (&valeurs)[10]) {
    for (int i = 0; i < 10; ++i) {
        const auto& mot = champs[i + 3];
        char* fin;
        valeurs[i] = std::strtod(mot.c_str(), &fin);
        if (fin == mot.c_str() || *fin != '\0' || !std::isfinite(valeurs[i])) {
            return false;
        }
    }
    return true;
}

int main() {
    std::string ligne;
    std::getline(std::cin, ligne);
    const auto entete = mots(ligne);
    std::uint64_t prochain;
    if (entete.size() != 4 || entete[0] != "lieu" || !lireIdentifiant(entete[3], prochain)) {
        std::cout << "REFUS ENTETE\nLIEU_PRECEDENT_GARDE\n";
        return 0;
    }
    if (entete[2] != "1") {
        std::cout << "REFUS VERSION\nLIEU_PRECEDENT_GARDE\n";
        return 0;
    }

    std::set<std::uint64_t> charges;
    std::size_t numero = 1, ignores = 0, corriges = 0;
    while (std::getline(std::cin, ligne)) {
        ++numero;
        const auto champs = mots(ligne);
        std::uint64_t id;
        double valeurs[10];
        const char* raison = nullptr;
        double norme = 0;
        double echelle = 0, normeReduite = 0;
        if (champs.size() != 13 || champs[0] != "element" ||
            !lireIdentifiant(champs[1], id) || !lireNombres(champs, valeurs)) {
            raison = "TRONQUEE";
        } else if (champs[2] != "cube" && champs[2] != "plan" && champs[2] != "sphere") {
            raison = "FORME";
        } else if (charges.count(id) != 0) {
            raison = "DOUBLON";
        } else if (valeurs[7] <= 0 || valeurs[8] <= 0 || valeurs[9] <= 0) {
            raison = "TAILLE";
        } else {
            echelle = std::max({std::abs(valeurs[3]), std::abs(valeurs[4]),
                                std::abs(valeurs[5]), std::abs(valeurs[6])});
            if (echelle > 0) {
                normeReduite = std::hypot(std::hypot(valeurs[3] / echelle, valeurs[4] / echelle),
                                         std::hypot(valeurs[5] / echelle, valeurs[6] / echelle));
                norme = echelle * normeReduite;
            }
            if (norme < 0.000001) {
                raison = "ORIENTATION";
            }
        }

        if (raison) {
            ++ignores;
            std::cout << numero << " IGNOREE " << raison << '\n';
            continue;
        }
        charges.insert(id);
        prochain = std::max(prochain, id + 1);
        if (norme < 0.999 || norme > 1.001) {
            ++corriges;
            std::cout << numero << " CORRIGEE" << std::fixed << std::setprecision(4);
            for (int i = 3; i <= 6; ++i) {
                std::cout << ' ' << (valeurs[i] / echelle) / normeReduite;
            }
            std::cout << '\n';
        } else {
            std::cout << numero << " OK\n";
        }
    }
    std::cout << "CHARGES " << charges.size() << " IGNORES " << ignores
              << " CORRIGES " << corriges << "\nPROCHAIN " << prochain << '\n';
}
