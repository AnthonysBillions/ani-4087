#include <iostream>

int main() {
    long long cx, cy, zp, largeur, hauteur, px, py;
    int nombre;
    if (!(std::cin >> cx >> cy >> zp >> largeur >> hauteur >> px >> py >> nombre)) {
        return 0;
    }

    const double gauche = cx - largeur / 2.0;
    const double haut = cy + hauteur / 2.0;
    int touches = 0;
    for (int i = 1; i <= nombre; ++i) {
        long long ox, oy, oz, dx, dy, dz;
        std::cin >> ox >> oy >> oz >> dx >> dy >> dz;
        std::cout << i << ' ';
        if (oz <= zp) {
            std::cout << "DOS\n";
            continue;
        }
        if (dz == 0) {
            std::cout << "PARALLELE\n";
            continue;
        }
        if (dz > 0) {
            std::cout << "OPPOSE\n";
            continue;
        }

        const double t = (static_cast<double>(zp) - oz) / dz;
        const double x = ox + t * dx;
        const double y = oy + t * dy;
        const double u = (x - gauche) / largeur;
        const double v = (haut - y) / hauteur;
        if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
            std::cout << "HORS\n";
        } else {
            const auto colonne = static_cast<long long>(u * px);
            const auto ligne = static_cast<long long>(v * py);
            std::cout << "PIXEL " << colonne << ' ' << ligne << '\n';
            ++touches;
        }
    }
    std::cout << "TOUCHES " << touches << " SUR " << nombre << '\n';
}
