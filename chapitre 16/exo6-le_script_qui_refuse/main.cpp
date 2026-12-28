#include <cctype>
#include <iostream>
#include <set>
#include <string>

std::string normaliser(std::string chemin) {
    for (char& c : chemin) {
        c = c == '\\' ? '/' : static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    while (!chemin.empty() && chemin.back() == '/') {
        chemin.pop_back();
    }
    return chemin;
}

int main() {
    int scenarios;
    if (!(std::cin >> scenarios)) {
        return 0;
    }
    if (scenarios == 0) {
        std::cout << "AUCUN\n";
    }
    for (int s = 1; s <= scenarios; ++s) {
        std::string config, depot, cle, journal;
        int appareils;
        std::cin >> config >> depot >> cle >> journal >> appareils;
        int prets = 0;
        bool nonAutorise = false, horsLigne = false;
        std::set<std::string> abis;
        for (int i = 0; i < appareils; ++i) {
            std::string serie, etat, abi;
            std::cin >> serie >> etat >> abi;
            if (etat == "device") {
                ++prets;
                abis.insert(abi);
            }
            nonAutorise |= etat == "unauthorized";
            horsLigne |= etat == "offline";
        }
        std::string mode;
        std::cin >> mode;
        int codes[4] = {};
        if (mode == "POUR_DE_VRAI") {
            for (auto& code : codes) {
                std::cin >> code;
            }
        }
        const auto afficher = [s](const std::string& texte) {
            std::cout << s << ' ' << texte << '\n';
        };
        if (config != "Release") {
            afficher("ARRET CONFIGURATION");
            continue;
        }
        afficher("OK CONFIGURATION");
        if (cle == "AUCUNE") {
            afficher("ARRET CLE_ABSENTE");
            continue;
        }
        if (normaliser(cle).rfind(normaliser(depot) + '/', 0) == 0) {
            afficher("ARRET CLE_DANS_LE_DEPOT");
            continue;
        }
        afficher("OK CLE");
        afficher(journal == "OUI" ? "OK JOURNAL" : "REMARQUE JOURNAL");
        if (prets == 0) {
            if (nonAutorise) {
                afficher("ARRET NON_AUTORISE");
            } else {
                afficher(horsLigne ? "ARRET HORS_LIGNE" : "ARRET AUCUN_APPAREIL");
            }
            continue;
        }
        afficher("OK APPAREILS " + std::to_string(prets));
        if (abis.size() > 1) {
            afficher("ARRET ABI_MELANGEES");
            continue;
        }
        afficher("OK ABI " + *abis.begin());
        afficher("TOUT_PASSE");
        if (mode == "VERIFIER") {
            afficher("RIEN_FAIT");
            continue;
        }

        const std::string etapes[] = {"CONSTRUIRE", "EMPAQUETER", "SIGNER", "INSTALLER"};
        int i = 0;
        for (; i < 4; ++i) {
            if (codes[i] != 0) {
                afficher("ECHEC " + etapes[i]);
                break;
            }
            afficher("FAIT " + etapes[i]);
        }
        if (i == 4) {
            afficher("LIVRE");
        }
    }
}
