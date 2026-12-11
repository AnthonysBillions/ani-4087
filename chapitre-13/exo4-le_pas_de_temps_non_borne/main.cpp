#include <cstdlib>
#include <iostream>

struct Trajet {
    long long distance = 0;
    long long saut = 0;
    int image = 0;

    void ajouter(long long deplacement, int numero) {
        distance += deplacement;
        const long long amplitude = std::abs(deplacement);
        if (amplitude > saut) {
            saut = amplitude;
            image = numero;
        }
    }

    void afficher(const char* etiquette) const {
        std::cout << etiquette << " DISTANCE " << distance << " SAUT " << saut << " IMAGE ";
        if (saut == 0) {
            std::cout << "AUCUNE\n";
        } else {
            std::cout << image << '\n';
        }
    }
};

int main() {
    long long vitesse, borne, remplacement, precedent;
    int nombreImages;
    if (!(std::cin >> vitesse >> borne >> remplacement >> precedent >> nombreImages)) {
        return 0;
    }
    if (nombreImages == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    Trajet sansBorne, avecBorne;
    int remplaces = 0;
    for (int i = 1; i <= nombreImages; ++i) {
        long long instant;
        int manche;
        std::cin >> instant >> manche;
        const long long pas = instant - precedent;
        precedent = instant;
        const bool refuse = pas < 0 || pas > borne;
        if (refuse) {
            ++remplaces;
        }
        const long long avanceParMs = manche ? vitesse : 0;
        sansBorne.ajouter(avanceParMs * pas, i);
        avecBorne.ajouter(avanceParMs * (refuse ? remplacement : pas), i);
    }

    sansBorne.afficher("SANS_BORNE");
    avecBorne.afficher("AVEC_BORNE");
    std::cout << "REMPLACES " << remplaces << '\n';
}
