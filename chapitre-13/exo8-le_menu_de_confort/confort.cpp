#include <algorithm>
#include <array>
#include <iostream>
#include <string>
#include <vector>

struct Reglage {
    std::string cle;
    std::string valeur;
    bool choisi = false;
};

bool entierDansLesBornes(const std::string& texte, int minimum, int maximum) {
    if (texte.empty()) {
        return false;
    }
    int nombre = 0;
    for (char chiffre : texte) {
        if (chiffre < '0' || chiffre > '9') {
            return false;
        }
        nombre = 10 * nombre + chiffre - '0';
        if (nombre > maximum) {
            return false;
        }
    }
    return nombre >= minimum;
}

bool accepte(const std::string& cle, const std::string& valeur) {
    if (cle == "deplacement") {
        return valeur == "teleportation" || valeur == "continu";
    }
    if (cle == "rotation") {
        return valeur == "crans" || valeur == "continue";
    }
    if (cle == "angle") {
        return entierDansLesBornes(valeur, 15, 90);
    }
    if (cle == "vitesse") {
        return entierDansLesBornes(valeur, 1000, 3000);
    }
    return valeur == "aucun" || valeur == "leger" || valeur == "modere" || valeur == "fort";
}

void afficherListe(const char* etiquette, const std::vector<std::string>& liste, const char* vide) {
    std::cout << etiquette;
    if (liste.empty()) {
        std::cout << ' ' << vide;
    }
    for (const auto& cle : liste) {
        std::cout << ' ' << cle;
    }
    std::cout << '\n';
}

int main() {
    int nombre;
    if (!(std::cin >> nombre)) {
        return 0;
    }
    std::array<Reglage, 5> reglages{{{"deplacement", "teleportation"}, {"rotation", "crans"},
        {"angle", "30"}, {"vignettage", "modere"}, {"vitesse", "2500"}}};
    std::vector<std::string> refuses, inconnues;

    for (int i = 0; i < nombre; ++i) {
        std::string cle, valeur;
        std::cin >> cle >> valeur;
        const auto reglage = std::find_if(reglages.begin(), reglages.end(),
            [&](const Reglage& candidat) { return candidat.cle == cle; });
        if (reglage == reglages.end()) {
            inconnues.push_back(cle);
        } else if (accepte(cle, valeur)) {
            reglage->valeur = valeur;
            reglage->choisi = true;
        } else {
            refuses.push_back(cle);
        }
    }

    for (const auto& reglage : reglages) {
        std::cout << reglage.cle << ' ' << reglage.valeur
                  << (reglage.choisi ? " CHOISI\n" : " DEFAUT\n");
    }
    std::cout << "acceleration aucune FIXE\nvertical jamais FIXE\n";
    afficherListe("REFUSES", refuses, "AUCUN");
    afficherListe("INCONNUES", inconnues, "AUCUNE");
}
