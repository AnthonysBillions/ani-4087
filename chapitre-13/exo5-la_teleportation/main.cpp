#include <iostream>

int main() {
    long long limite, positionX, positionZ;
    int nombreImages;
    if (!(std::cin >> limite >> positionX >> positionZ >> nombreImages)) {
        return 0;
    }

    bool etaitTenue = false;
    bool viseeValide = false;
    long long viseeX = 0, viseeZ = 0;
    int sauts = 0;

    for (int i = 1; i <= nombreImages; ++i) {
        int gachette;
        long long ox, oy, oz, dx, dy, dz;
        std::cin >> gachette >> ox >> oy >> oz >> dx >> dy >> dz;

        if (gachette == 1) {
            viseeValide = false;
            if (dy < 0) {
                viseeX = ox + dx * oy / (-dy);
                viseeZ = oz + dz * oy / (-dy);
                viseeValide = -limite <= viseeX && viseeX <= limite
                           && -limite <= viseeZ && viseeZ <= limite;
            }
            std::cout << i << " VISE ";
            if (viseeValide) {
                std::cout << viseeX << ' ' << viseeZ << '\n';
            } else {
                std::cout << "HORS\n";
            }
        } else if (etaitTenue) {
            if (viseeValide) {
                positionX = viseeX;
                positionZ = viseeZ;
                ++sauts;
                std::cout << i << " SAUT " << positionX << ' ' << positionZ << '\n';
            } else {
                std::cout << i << " ANNULE\n";
            }
        }
        etaitTenue = gachette == 1;
    }

    std::cout << "POSITION " << positionX << ' ' << positionZ << "\nSAUTS " << sauts << '\n';
}
