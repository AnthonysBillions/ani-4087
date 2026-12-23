#include <algorithm>
#include <cmath>
#include <iostream>

bool dehors(long long position, long long largeur) {
    return position > largeur || position < -largeur;
}

int main() {
    long long borne, delai, largeur, t1, x1, t2, x2;
    int images;
    if (!(std::cin >> borne >> delai >> largeur >> t1 >> x1 >> t2 >> x2 >> images)) {
        return 0;
    }

    const auto vitesse = (static_cast<long double>(x2) - x1) /
                         (static_cast<long double>(t2) - t1);
    int sansDehors = 0, avecDehors = 0;
    for (int i = 0; i < images; ++i) {
        long long u;
        std::cin >> u;
        const auto silence = u - t2;
        const auto sans = std::llround(x2 + vitesse * silence);
        const bool sortSans = dehors(sans, largeur);
        sansDehors += sortSans;
        std::cout << u << " SANS " << sans << ' ' << (sortSans ? "DEHORS" : "DEDANS")
                  << " AVEC ";
        if (silence > delai) {
            std::cout << "ABSENT\n";
        } else {
            const auto avec = std::llround(x2 + vitesse * std::min(silence, borne));
            const bool sortAvec = dehors(avec, largeur);
            avecDehors += sortAvec;
            std::cout << avec << ' ' << (sortAvec ? "DEHORS" : "DEDANS") << '\n';
        }
    }
    std::cout << "DEHORS SANS " << sansDehors << " AVEC " << avecDehors << '\n';
}
