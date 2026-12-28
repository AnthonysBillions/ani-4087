#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Identifiants {
    int stable, reutilise;
};

struct Commande {
    Identifiants ids;
    std::string nom;
};

int main() {
    int operations;
    if (!(std::cin >> operations)) {
        return 0;
    }

    std::map<std::string, Identifiants> presents;
    std::map<int, std::string> stables, reutilises;
    std::set<int> libres;
    std::vector<Commande> commandes;
    int prochain = 1, prochainReutilise = 1, erreurs = 0;

    for (int i = 0; i < operations; ++i) {
        std::string action;
        std::cin >> action;
        if (action == "RETROUVE") {
            int g;
            std::cin >> g;
            const auto& commande = commandes[g - 1];
            const auto stable = stables.find(commande.ids.stable);
            const auto reutilise = reutilises.find(commande.ids.reutilise);
            std::cout << g << " STABLE " << (stable == stables.end() ? "ABSENT" : stable->second)
                      << " REUTILISE "
                      << (reutilise == reutilises.end() ? "ABSENT" : reutilise->second) << '\n';
            if (reutilise != reutilises.end() && reutilise->second != commande.nom) {
                ++erreurs;
            }
            continue;
        }

        std::string nom;
        std::cin >> nom;
        if (action == "AJOUT") {
            int reutilise;
            if (libres.empty()) {
                reutilise = prochainReutilise++;
            } else {
                reutilise = *libres.begin();
                libres.erase(libres.begin());
            }
            const Identifiants ids{prochain++, reutilise};
            presents.emplace(nom, ids);
            stables.emplace(ids.stable, nom);
            reutilises.emplace(ids.reutilise, nom);
        } else if (action == "SUPPR") {
            const auto ids = presents.at(nom);
            presents.erase(nom);
            stables.erase(ids.stable);
            reutilises.erase(ids.reutilise);
            libres.insert(ids.reutilise);
        } else {
            commandes.push_back({presents.at(nom), nom});
        }
    }

    if (stables.empty()) {
        std::cout << "AUCUN\n";
    }
    for (const auto& [id, nom] : stables) {
        std::cout << id << ' ' << nom << '\n';
    }
    std::cout << "PROCHAIN " << prochain << "\nERREURS " << erreurs << '\n';
}
