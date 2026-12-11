#include <cstdlib>
#include <iostream>

int main() {
    int seuil, nombreImages;
    long long angle;
    if (!(std::cin >> seuil >> angle >> nombreImages)) {
        return 0;
    }
    if (nombreImages == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    bool arme = false;
    int crans = 0, sansArmement = 0;
    long long lacet = 0;
    for (int i = 1; i <= nombreImages; ++i) {
        int axe;
        std::cin >> axe;
        const int amplitude = std::abs(axe);
        if (amplitude > seuil) {
            ++sansArmement;
        }

        long long pivot = 0;
        if (!arme && amplitude > seuil) {
            pivot = axe > 0 ? angle : -angle;
            arme = true;
        } else if (arme && 2 * amplitude < seuil) {
            arme = false;
        }

        if (pivot != 0) {
            ++crans;
        }
        lacet = ((lacet + pivot % 360) % 360 + 360) % 360;
        std::cout << i << ' ' << pivot << ' ' << lacet << '\n';
    }
    std::cout << "CRANS " << crans << " SANS_ARMEMENT " << sansArmement << '\n';
}
