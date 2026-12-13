#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

constexpr double Pi = 3.14159265358979323846;
constexpr double Periode = 1.0 / 72.0;

double Lacet(double t, double amplitude, double duree) {
    const double fraction = std::clamp(t / duree, 0.0, 1.0);
    return amplitude * 0.5 * (1.0 - std::cos(Pi * fraction));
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

void Comparer(const char *nom, int amplitude, int ms, bool arret = false) {
    const double duree = ms * 0.001;
    const auto pose = [&](double t) {
        return arret ? amplitude * std::clamp(t / duree, 0.0, 1.0) : Lacet(t, amplitude, duree);
    };
    Erreurs vitesse, acceleration;
    for (int i = 0; (i + 1) * Periode <= duree + 0.2; ++i) {
        const double t = i * Periode;
        const double recente = pose(t), precedente = pose(t - Periode);
        const double ancienne = pose(t - 2 * Periode), reelle = pose(t + Periode);
        const double v = (recente - precedente) / Periode;
        const double a = (recente - 2 * precedente + ancienne) / (Periode * Periode);
        const double lineaire = recente + v * Periode;
        vitesse.Ajouter(std::abs(reelle - lineaire));
        acceleration.Ajouter(std::abs(reelle - (lineaire + a * Periode * Periode / 2.0)));
    }
    std::printf("%s (%d deg en %d ms) : vitesse %.4f deg (max %.4f), "
                "acceleration %.4f deg (max %.4f)\n",
                nom, amplitude, ms, vitesse.Moyenne(), vitesse.maximum, acceleration.Moyenne(),
                acceleration.maximum);
}

int main() {
    Comparer("rapide", 90, 400);
    Comparer("lent", 45, 1200);
    Comparer("demi-tour", 180, 220);
    Comparer("arret", 70, 420, true);
}
