#include "NKMath/NKMath.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nkentseu::math;
constexpr double Pi = 3.14159265358979323846;
constexpr double Periode = 1.0 / 72.0;

NkQuatf Orientation(double degres) {
    const auto rotation = NkMat4f::RotationY(NkAngle(static_cast<float>(degres))) *
                          NkMat4f::RotationX(NkAngle(0.f));
    return NkQuatf(rotation).Normalized();
}

int main(int argc, char **argv) {
    const char *tour = std::getenv("MASALLE_TOUR");
    const double degresSec = tour == nullptr ? 20.0 : std::strtod(tour, nullptr);
    if (degresSec <= 0) {
        return 1;
    }
    const bool court = argc == 2 && std::strcmp(argv[1], "--chemin-court") == 0;
    auto avant = Orientation(0);
    for (int i = 1; i * Periode * degresSec <= 360.0; ++i) {
        const double lacet = i * Periode * degresSec;
        const NkQuatf apres = Orientation(lacet);
        NkQuatf delta = (apres * avant.Conjugate()).Normalized();
        const float signe = delta.w;
        if (court && delta.w < 0.f) {
            delta = NkQuatf(-delta.x, -delta.y, -delta.z, -delta.w);
        }
        const NkVec3f vecteur{delta.x, delta.y, delta.z};
        const double norme = vecteur.Len();
        // Angle() replie les deux hémisphères en R3D 1.1.0. Ici il faut
        // observer l'angle non replié du quaternion avant la correction.
        const double angle = 2.0 * std::atan2(norme, delta.w);
        const auto vitesse =
            norme > 1e-7 ? vecteur * static_cast<float>(angle * 180.0 / (norme * Periode * Pi))
                         : NkVec3f{};
        std::printf("image %d : lacet = %.3f deg, vitesse = (%.3f, %.3f, %.3f) deg/s, "
                    "delta.w = %.6f\n",
                    i, lacet, vitesse.x, vitesse.y, vitesse.z, signe);
        avant = apres;
    }
}
