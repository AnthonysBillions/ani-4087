#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

struct Chaine {
    int index = 0;
    bool prise = false;
};

int main() {
    int taille, total;
    std::cin >> taille >> total;
    Chaine chaines[2];
    bool ouverte = false;
    int journal = 0, avertissements = 0, silencieux = 0;
    for (int i = 1; i <= total; ++i) {
        std::string appel;
        std::cin >> appel;
        std::string reponse = "OK";
        if (appel == "wait" || appel == "begin") {
            if (ouverte) {
                reponse = "REFUSE";
                ++journal;
            } else {
                ouverte = appel == "begin";
            }
        } else if (appel == "acquire" || appel == "release") {
            char oeil;
            std::cin >> oeil;
            auto &chaine = chaines[oeil == 'D'];
            const bool acquire = appel == "acquire";
            if (acquire == chaine.prise) {
                ++silencieux;
                reponse = "REFUSE";
            } else if (acquire) {
                chaine.prise = true;
                reponse += " " + std::to_string(chaine.index);
            } else {
                chaine.prise = false;
                chaine.index = (chaine.index + 1) % taille;
            }
        } else {
            char gauche, droite = '0';
            std::cin >> gauche;
            if (gauche != '-') {
                std::cin >> droite;
            }
            if (!ouverte) {
                reponse = "REFUSE AUCUNE";
            } else if (gauche == '1' && chaines[0].prise) {
                reponse = "REFUSE ACQUISE G";
            } else if (droite == '1' && chaines[1].prise) {
                reponse = "REFUSE ACQUISE D";
            } else if (gauche != '-' && (gauche == '0' || droite == '0')) {
                reponse += " AVERT";
                if (gauche == '0') {
                    ++avertissements;
                    reponse += " G";
                }
                if (droite == '0') {
                    ++avertissements;
                    reponse += " D";
                }
            }
            ouverte = false;
            journal += reponse.front() == 'R';
        }
        std::cout << i << ' ' << appel << ' ' << reponse << '\n';
    }
    std::cout << "JOURNAL " << journal << "\nAVERTISSEMENTS " << avertissements
              << "\nSILENCIEUX " << silencieux << '\n';
}
