#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
    const std::map<std::string, int> usages = {{"SELECT", 0},
                                               {"GRAB", 1},
                                               {"MENU", 2},
                                               {"MOVE", 3},
                                               {"AIM_POSE", 4},
                                               {"GRIP_POSE", 5},
                                               {"HAPTIC", 6},
                                               {"SELECT_LEFT", 7},
                                               {"GRAB_LEFT", 8},
                                               {"AIM_POSE_LEFT", 9},
                                               {"GRIP_POSE_LEFT", 10},
                                               {"HAPTIC_LEFT", 11},
                                               {"MOVE_RIGHT", 12}};
    std::vector<std::string> noms;
    std::set<std::string> distincts;
    bool attache = false;
    std::size_t attaches = 0;
    int total;
    std::cin >> total;
    for (int i = 0; i < total; ++i) {
        std::string ordre;
        std::cin >> ordre;
        if (ordre == "cree") {
            std::string nom, type, usage;
            std::cin >> nom >> type >> usage;
            noms.push_back(nom);
            distincts.insert(nom);
            std::cout << "ACTION " << noms.size() << ' ' << nom << ' ' << type << ' '
                      << usages.at(usage) << '\n';
        } else if (ordre == "attache") {
            if (attache) {
                std::cout << "ATTACHE REFUSE\n";
            } else {
                attaches = noms.size();
                attache = true;
                std::cout << "ATTACHE " << attaches << '\n';
            }
        } else {
            unsigned long long h;
            std::cin >> h;
            std::string resultat = "INVALIDE";
            if (h > 0 && h <= noms.size()) {
                resultat = h > attaches ? "INCONNUE" : noms[h - 1];
            }
            std::cout << "LIT " << h << ' ' << resultat << '\n';
        }
    }
    std::cout << "ACTIONS " << noms.size() << "\nATTACHEES " << attaches << "\nNOMS EN DOUBLE "
              << noms.size() - distincts.size() << '\n';
}
