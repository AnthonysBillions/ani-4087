#include <iostream>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <vector>

int main() {
    const std::regex couleurs(R"((\x1B\[|\^\[\[)[0-9;]*m)");
    const std::regex numeroSerie(R"([A-Za-z0-9._-]+(:[0-9]+)?)");
    const std::regex alphanumerique("[A-Za-z0-9]");
    int appareils = 0, prets = 0;
    bool entete = false, nonAutorise = false, horsLigne = false;
    std::string premier, premiereAbi;
    std::set<std::string> abis;
    for (std::string ligne; std::getline(std::cin, ligne);) {
        std::istringstream flux(std::regex_replace(ligne, couleurs, ""));
        std::vector<std::string> champs;
        for (std::string mot; flux >> mot;) {
            champs.push_back(mot);
        }
        if (!entete) {
            entete = !champs.empty() && champs[0] == "SERIAL";
            continue;
        }
        if (champs.size() < 4 || !std::regex_match(champs[0], numeroSerie) ||
            !std::regex_search(champs[0], alphanumerique)) {
            continue;
        }
        const auto& serie = champs[0];
        const auto& etat = champs[1];
        const auto& abi = champs.back();
        std::cout << ++appareils << ' ' << serie << ' ' << etat << '\n';
        if (etat == "device") {
            if (prets == 0) {
                premier = serie;
                premiereAbi = abi;
            }
            ++prets;
            abis.insert(abi);
        }
        nonAutorise |= etat == "unauthorized";
        horsLigne |= etat == "offline";
    }

    std::cout << "APPAREILS " << appareils << " PRETS " << prets << '\n';
    if (prets == 0) {
        if (nonAutorise) {
            std::cout << "NON_AUTORISE\n";
        } else {
            std::cout << (horsLigne ? "HORS_LIGNE\n" : "AUCUN\n");
        }
    } else if (abis.size() > 1) {
        std::cout << "ABI_MELANGEES\n";
    } else {
        std::cout << "CIBLE " << premier << ' ' << premiereAbi << '\n';
    }
}
