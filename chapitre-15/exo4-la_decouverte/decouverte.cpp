#include <algorithm>
#include <iostream>
#include <list>
#include <string>

struct Hote {
    std::string adresse;
    std::string code;
    long long derniere;
};

int main() {
    long long delai;
    int evenements;
    if (!(std::cin >> delai >> evenements)) {
        return 0;
    }

    std::list<Hote> hotes;
    int arrivees = 0, partis = 0;
    for (int i = 0; i < evenements; ++i) {
        long long t;
        std::string action;
        std::cin >> t >> action;
        for (auto hote = hotes.begin(); hote != hotes.end();) {
            if (t - hote->derniere > delai) {
                std::cout << t << " PARTI " << hote->adresse << ' ' << hote->code << '\n';
                hote = hotes.erase(hote);
                ++partis;
            } else {
                ++hote;
            }
        }
        if (action == "BALISE") {
            std::string adresse, code;
            std::cin >> adresse >> code;
            auto trouve = std::find_if(hotes.begin(), hotes.end(), [&](const Hote& hote) {
                return hote.adresse == adresse && hote.code == code;
            });
            if (trouve == hotes.end()) {
                hotes.push_back({adresse, code, t});
                ++arrivees;
            } else {
                trouve->derniere = t;
            }
        } else if (hotes.empty()) {
            std::cout << t << " VIDE\n";
        } else {
            for (const auto& hote : hotes) {
                std::cout << t << " HOTE " << hote.adresse << ' ' << hote.code << ' '
                          << t - hote.derniere << '\n';
            }
        }
    }
    std::cout << "ARRIVEES " << arrivees << " PARTIS " << partis << '\n';
}
