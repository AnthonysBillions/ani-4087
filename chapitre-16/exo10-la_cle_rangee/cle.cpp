#include <cctype>
#include <iostream>
#include <set>
#include <string>
#include <utility>

std::string normaliser(std::string chemin) {
    for (char& c : chemin) {
        c = c == '\\' ? '/' : static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    while (!chemin.empty() && chemin.back() == '/') {
        chemin.pop_back();
    }
    return chemin;
}

std::string dossier(const std::string& chemin) {
    const auto pos = chemin.rfind('/');
    return pos == std::string::npos ? "" : chemin.substr(0, pos);
}

int main() {
    std::string machine, depot;
    int copies;
    if (!(std::cin >> machine >> depot >> copies)) {
        return 0;
    }

    const auto prefixeDepot = normaliser(depot) + '/';
    std::set<std::pair<std::string, std::string>> endroits;
    bool copieAilleurs = false, copieDansDepot = false;
    for (int i = 1; i <= copies; ++i) {
        std::string hote, chemin;
        std::cin >> hote >> chemin;
        chemin = normaliser(chemin);
        const bool ici = hote == machine;
        const bool dansDepot = ici && chemin.rfind(prefixeDepot, 0) == 0;
        copieAilleurs |= !ici;
        copieDansDepot |= dansDepot;
        endroits.emplace(hote, dossier(chemin));
        std::cout << i << ' ' << (ici ? "ICI" : "AILLEURS") << ' '
                  << (dansDepot ? "DANS_LE_DEPOT" : "HORS_DU_DEPOT") << '\n';
    }

    std::string hoteMotDePasse, cheminMotDePasse;
    std::cin >> hoteMotDePasse >> cheminMotDePasse;
    const bool aCote = endroits.count({hoteMotDePasse, dossier(normaliser(cheminMotDePasse))}) > 0;
    const bool manque = endroits.size() < 3;
    std::cout << "ENDROITS " << endroits.size() << '\n';
    if (manque) {
        std::cout << "MANQUE_ENDROITS\n";
    }
    if (!copieAilleurs) {
        std::cout << "AUCUNE_COPIE_AILLEURS\n";
    }
    if (aCote) {
        std::cout << "MOT_DE_PASSE_A_COTE\n";
    }
    const bool valide = !manque && copieAilleurs && !aCote && !copieDansDepot;
    std::cout << (valide ? "FICHE_VALIDE\n" : "FICHE_A_REPRENDRE\n");
}
