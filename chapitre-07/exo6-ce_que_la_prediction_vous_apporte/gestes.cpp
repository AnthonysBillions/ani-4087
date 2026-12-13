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

double Lacet(double t, double amplitude, double duree) {
    const double fraction = std::clamp(t / duree, 0.0, 1.0);
    return amplitude * 0.5 * (1.0 - std::cos(Pi * fraction));
}

NkQuatf Rotation(double degres) {
    return NkQuatf::RotateY(NkAngle(static_cast<float>(degres))).Normalized();
}

NkVec3f VitesseAngulaire(NkQuatf avant, NkQuatf apres, double dt) {
    if (dt <= 0) {
        return {};
    }
    NkQuatf delta = (apres * avant.Conjugate()).Normalized();
    if (delta.w < 0.f) {
        delta = NkQuatf(-delta.x, -delta.y, -delta.z, -delta.w);
    }
    const NkVec3f vecteur{delta.x, delta.y, delta.z};
    const float norme = vecteur.Len();
    if (norme <= 1e-7f) {
        return {};
    }
    const double angle = 2.0 * std::atan2(norme, delta.w);
    return vecteur * static_cast<float>(angle / (norme * dt));
}

NkQuatf Extrapoler(NkQuatf orientation, NkVec3f vitesse, double dt) {
    const float norme = vitesse.Len();
    if (norme <= 1e-6f) {
        return orientation;
    }
    const NkQuatf rotation(NkAngle::FromRad(static_cast<float>(norme * dt)), vitesse / norme);
    return (rotation * orientation).Normalized();
}

double Erreur(NkQuatf estime, NkQuatf reel) {
    const NkQuatf d = (reel * estime.Conjugate()).Normalized();
    const NkVec3f vecteur{d.x, d.y, d.z};
    return (360.0 / Pi) * std::atan2(vecteur.Len(), std::abs(d.w));
}

struct Erreurs {
    double somme = 0, maximum = 0;
    int total = 0;

    void Ajouter(double erreur) {
        somme += erreur;
        maximum = std::max(maximum, erreur);
        ++total;
    }

    double Moyenne() const { return total == 0 ? 0 : somme / total; }
};

void Comparer(const char *nom, int amplitude, int ms) {
    const double duree = ms * 0.001;
    Erreurs avec, sans;
    NkQuatf precedente = Rotation(0);
    for (int i = 0; i * Periode < duree; ++i) {
        const double t = i * Periode;
        const auto pose = Rotation(Lacet(t, amplitude, duree));
        const auto suivante = Rotation(Lacet(t + Periode, amplitude, duree));
        const auto vitesse = VitesseAngulaire(precedente, pose, Periode);
        avec.Ajouter(Erreur(Extrapoler(pose, vitesse, Periode), suivante));
        sans.Ajouter(Erreur(pose, suivante));
        precedente = pose;
    }
    std::printf("%s (%d deg en %d ms) : avec %.4f deg, sans %.4f deg, rapport %.3f\n", nom,
                amplitude, ms, avec.Moyenne(), sans.Moyenne(), sans.Moyenne() / avec.Moyenne());
}

int main() {
    Comparer("rapide", 90, 400);
    Comparer("lent", 45, 1200);
    Comparer("demi-tour", 180, 220);
}
