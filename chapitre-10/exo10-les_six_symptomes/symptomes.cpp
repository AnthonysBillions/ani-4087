#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

int main() {
    int total, muettes = 0;
    std::cin >> total;
    for (int i = 1; i <= total; ++i) {
        std::string fin;
        int gauche, droite;
        char instant, pose, espace;
        std::cin >> fin >> gauche >> droite >> instant >> pose >> espace;
        const bool parle = fin != "TOUJOURS" || gauche == 0 || droite == 0;
        const bool fautes[] = {fin == "JAMAIS", fin == "SI_RENDU", gauche == 0,  droite == 0,
                               instant == 'N',  pose == 'F',       espace == 'L'};
        const char *labels[] = {"FIGE",    "NE_REPART_PAS", "OEIL_NOIR_G", "OEIL_NOIR_D",
                                "TREMBLE", "DE_TRAVERS",    "DECALE"};
        bool symptome = false;
        std::cout << i << " CASQUE";
        for (int j = 0; j < 7; ++j) {
            if (fautes[j]) {
                std::cout << ' ' << labels[j];
                symptome = true;
            }
        }
        if (!symptome) {
            std::cout << " AUCUN";
        }
        std::cout << '\n' << i << " SIMULATEUR " << (parle ? "DIT" : "MUET") << '\n';
        muettes += symptome && !parle;
    }
    std::cout << "MUETTES " << muettes << '\n';
}
