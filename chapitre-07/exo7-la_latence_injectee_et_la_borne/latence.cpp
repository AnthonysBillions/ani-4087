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

struct Echantillon {
    double t = 0;
    NkQuatf orientation;
    NkVec3f vitesse;
};

struct Historique {
    std::array<Echantillon, 64> donnees{};
    std::size_t suivant = 0, total = 0;

    void Ajouter(Echantillon e) {
        donnees[suivant] = e;
        suivant = (suivant + 1) % donnees.size();
        total = std::min(total + 1, donnees.size());
    }

    Echantillon Retard(double cible) const {
        std::size_t dernier = suivant;
        for (std::size_t age = 0; age < total; ++age) {
            dernier = (dernier + donnees.size() - 1) % donnees.size();
            if (donnees[dernier].t <= cible + 1e-9) {
                break;
            }
        }
        return donnees[dernier];
    }
};

NkQuatf Reelle(double t) { return Rotation(Lacet(t - 1.0, 90, 0.4)); }

void Essayer(int latence) {
    Historique historique;
    Erreurs avec, sans;
    auto derniere = Reelle(0);
    for (int i = 0; i <= 216; ++i) {
        const double t = i * Periode;
        const auto actuelle = Reelle(t);
        historique.Ajouter({t, actuelle, VitesseAngulaire(derniere, actuelle, Periode)});
        derniere = actuelle;
        if (t >= 1.0 && t <= 1.9) {
            const auto e = historique.Retard(t - latence * 0.001);
            const auto future = Reelle(t + Periode);
            const auto horizon = std::clamp(t + Periode - e.t, -0.1, 0.1);
            avec.Ajouter(Erreur(Extrapoler(e.orientation, e.vitesse, horizon), future));
            sans.Ajouter(Erreur(e.orientation, future));
        }
    }
    std::printf("latence %d ms : avec %.3f deg (max %.3f), sans %.3f deg (max %.3f)\n", latence,
                avec.Moyenne(), avec.maximum, sans.Moyenne(), sans.maximum);
}

double LacetDeg(NkQuatf q) { return (360.0 / Pi) * std::atan2(q.y, q.w); }

void Borne() {
    // Une seconde à 72 Hz dépasse les 64 places. Le runtime
    // prend donc la plus ancienne pose encore disponible.
    constexpr int age = 63;
    const int cible = static_cast<int>(std::lround(1.2 / Periode));
    const int image = cible + age;
    Historique historique;
    auto derniere = Reelle(0);
    for (int i = 0; i <= image; ++i) {
        const double t = i * Periode;
        const auto actuelle = Reelle(t);
        historique.Ajouter({t, actuelle, VitesseAngulaire(derniere, actuelle, Periode)});
        derniere = actuelle;
    }
    const auto e = historique.Retard(image * Periode - 1.0);
    const double futur = (image + 1) * Periode;
    for (bool borne : {false, true}) {
        const double horizon = borne ? std::min(0.1, futur - e.t) : futur - e.t;
        const auto prediction = Extrapoler(e.orientation, e.vitesse, horizon);
        std::printf("%s borne : echantillon a %.3f s, horizon %.3f ms, "
                    "predit %.3f deg, vrai %.3f deg\n",
                    borne ? "avec" : "sans", e.t, horizon * 1000, LacetDeg(prediction),
                    LacetDeg(Reelle(futur)));
    }
}

int main() {
    for (int latence : {0, 10, 20, 40, 80}) {
        Essayer(latence);
    }
    Borne();
}
