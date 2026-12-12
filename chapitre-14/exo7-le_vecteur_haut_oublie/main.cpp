#include <iostream>

struct Vecteur {
    long long x;
    long long y;
    long long z;
};

bool estNul(Vecteur v) {
    return v.x == 0 && v.y == 0 && v.z == 0;
}

long long produitScalaire(Vecteur a, Vecteur b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vecteur produitVectoriel(Vecteur a, Vecteur b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

const char* direction(long long produit, const char* positif, const char* negatif,
                      const char* nul) {
    if (produit > 0) {
        return positif;
    }
    if (produit < 0) {
        return negatif;
    }
    return nul;
}

int main() {
    int nombre;
    if (!(std::cin >> nombre)) {
        return 0;
    }

    int incomplets = 0;
    for (int i = 1; i <= nombre; ++i) {
        Vecteur avant, haut, source;
        std::cin >> avant.x >> avant.y >> avant.z >> haut.x >> haut.y >> haut.z
                 >> source.x >> source.y >> source.z;
        const Vecteur droite = produitVectoriel(avant, haut);
        const bool sansDroite = estNul(droite);
        const bool sansHaut = estNul(haut);
        if (sansDroite || sansHaut) {
            ++incomplets;
        }

        const char* cote = sansDroite ? "SANS_DROITE" :
            direction(produitScalaire(source, droite), "DROITE", "GAUCHE", "MILIEU");
        const char* niveau = sansHaut ? "INCONNU" :
            direction(produitScalaire(source, haut), "DESSUS", "DESSOUS", "NIVEAU");
        const char* profondeur =
            direction(produitScalaire(source, avant), "DEVANT", "DERRIERE", "TRAVERS");
        std::cout << i << ' ' << cote << ' ' << niveau << ' ' << profondeur << '\n';
    }
    std::cout << "INCOMPLETS " << incomplets << " SUR " << nombre << '\n';
}
