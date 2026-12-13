#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

std::set<std::string> commandes(int n) {
    std::set<std::string> saisies;
    for (int i = 0; i < n; ++i) {
        std::string mot;
        std::cin >> mot;
        saisies.insert(mot);
    }
    return saisies;
}

int main() {
    int n;
    std::cin >> n;
    std::vector<std::pair<std::string, std::string>> actions(n);
    for (auto &[nom, usage] : actions) {
        std::cin >> nom >> usage;
    }
    std::vector<std::vector<std::string>> resultats[2];
    for (int table = 0; table < 2; ++table) {
        std::map<std::string, std::string> liens;
        int taille, total;
        std::cin >> taille;
        for (int i = 0; i < taille; ++i) {
            std::string usage, bouton;
            std::cin >> usage >> bouton;
            liens.emplace(usage, bouton);
        }
        std::cout << "TABLE " << table + 1 << '\n';
        for (const auto &[nom, usage] : actions) {
            if (liens.count(usage) == 0) {
                std::cout << "INACTIVE " << nom << '\n';
            }
        }
        std::cin >> total;
        std::vector<bool> precedentes(n);
        for (int t = 1; t <= total; ++t) {
            int k;
            std::cin >> k;
            const auto saisies = commandes(k);
            std::vector<std::string> appuyees;
            std::cout << t;
            for (int i = 0; i < n; ++i) {
                const auto &[nom, usage] = actions[i];
                const auto lien = liens.find(usage);
                const bool appui = lien != liens.end() && saisies.count(lien->second) != 0;
                if (appui && !precedentes[i]) {
                    appuyees.push_back(nom);
                    std::cout << ' ' << nom;
                }
                precedentes[i] = appui;
            }
            if (appuyees.empty()) {
                std::cout << " -";
            }
            std::cout << '\n';
            resultats[table].push_back(appuyees);
        }
    }
    std::cout << "IDENTIQUES " << (resultats[0] == resultats[1] ? "OUI" : "NON") << '\n';
}
