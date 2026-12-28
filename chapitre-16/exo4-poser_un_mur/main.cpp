#include <iostream>
#include <string>
#include <vector>

struct Point {
    long long x, z;
};

struct Mur {
    int id;
    Point debut, fin;
};

int main() {
    int images;
    if (!(std::cin >> images)) {
        return 0;
    }

    std::vector<Mur> faites, defaites;
    bool tenu = false;
    Point debut{}, courant{};
    int prochain = 1;
    for (int t = 1; t <= images; ++t) {
        std::string commande;
        std::cin >> commande;
        const char* phase = "REFUSE";
        if (commande == "ANNULER") {
            if (!faites.empty()) {
                defaites.push_back(faites.back());
                faites.pop_back();
                phase = "ANNULE";
            }
        } else if (commande == "REFAIRE") {
            if (!defaites.empty()) {
                faites.push_back(defaites.back());
                defaites.pop_back();
                phase = "REFAIT";
            }
        } else {
            Point vise;
            std::cin >> vise.x >> vise.z;
            const bool appui = commande == "1";
            if (appui) {
                courant = vise;
                phase = "APERCU";
                if (!tenu) {
                    debut = vise;
                    phase = "DEBUT";
                }
            } else if (tenu) {
                const auto dx = static_cast<long double>(courant.x) - debut.x;
                const auto dz = static_cast<long double>(courant.z) - debut.z;
                if (dx * dx + dz * dz < 100) {
                    phase = "TROP_COURT";
                } else {
                    faites.push_back({prochain++, debut, courant});
                    defaites.clear();
                    phase = "POSE";
                }
            } else {
                phase = "VISEE";
            }
            tenu = appui;
        }
        std::cout << t << ' ' << phase << ' ' << faites.size() << ' ' << faites.size()
                  << ' ' << defaites.size() << '\n';
    }

    if (faites.empty()) {
        std::cout << "AUCUN\n";
    }
    for (const auto& mur : faites) {
        std::cout << "MUR " << mur.id << ' ' << mur.debut.x << ' ' << mur.debut.z
                  << ' ' << mur.fin.x << ' ' << mur.fin.z << '\n';
    }
}
