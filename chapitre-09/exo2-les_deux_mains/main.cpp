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

struct Lien {
    bool gauche;
    std::string commande;
};

int main() {
    const std::map<std::string, Lien> liens = {{"SELECT", {false, "SOURIS_G"}},
                                               {"GRAB", {false, "SOURIS_D"}},
                                               {"MENU", {true, "TAB"}},
                                               {"MOVE", {true, "FLECHES"}},
                                               {"AIM_POSE", {false, "AUCUNE"}},
                                               {"GRIP_POSE", {false, "AUCUNE"}},
                                               {"HAPTIC", {false, "AUCUNE"}},
                                               {"SELECT_LEFT", {true, "SOURIS_M"}},
                                               {"GRAB_LEFT", {true, "MAJ_G"}},
                                               {"AIM_POSE_LEFT", {true, "AUCUNE"}},
                                               {"GRIP_POSE_LEFT", {true, "AUCUNE"}},
                                               {"HAPTIC_LEFT", {true, "AUCUNE"}},
                                               {"MOVE_RIGHT", {false, "IJKL"}}};
    int n, total, gauche = 0, tete = 0;
    std::cin >> n >> total;
    std::vector<Lien> actions;
    for (int i = 0; i < n; ++i) {
        std::string nom, usage;
        std::cin >> nom >> usage;
        const auto &lien = liens.at(usage);
        actions.push_back(lien);
        gauche += lien.gauche;
        std::cout << nom << ' ' << (lien.gauche ? "GAUCHE" : "DROITE") << ' ' << lien.commande
                  << '\n';
    }
    for (int t = 1; t <= total; ++t) {
        int k;
        std::cin >> k;
        const auto saisies = commandes(k);
        const auto tient = [&](const std::string &touche) {
            return saisies.count(touche) != 0;
        };
        tete +=
            tient("Z") || tient("Q") || tient("S") || tient("D") || tient("W") || tient("A");
        std::cout << t;
        for (const auto &lien : actions) {
            const auto &c = lien.commande;
            std::cout << ' ';
            if (c == "AUCUNE") {
                std::cout << '-';
            } else if (c == "FLECHES") {
                std::cout << tient("F_DROITE") - tient("F_GAUCHE") << ','
                          << tient("F_HAUT") - tient("F_BAS");
            } else if (c == "IJKL") {
                std::cout << tient("L") - tient("J") << ',' << tient("I") - tient("K");
            } else {
                std::cout << tient(c);
            }
        }
        std::cout << '\n';
    }
    std::cout << "DROITE " << n - gauche << "\nGAUCHE " << gauche << "\nTETE " << tete << '\n';
}
