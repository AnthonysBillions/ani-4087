#include <array>
#include <cmath>
#include <iostream>
#include <string>

struct Vecteur {
    double x, y, z;
};

struct Quaternion {
    Vecteur u;
    double w;
};

Vecteur produitVectoriel(Vecteur p, Vecteur q) {
    return {p.y * q.z - p.z * q.y, p.z * q.x - p.x * q.z, p.x * q.y - p.y * q.x};
}

std::array<long, 3> tourner(Quaternion q, Vecteur v) {
    const auto c1 = produitVectoriel(q.u, v);
    const auto c2 = produitVectoriel(q.u, c1);
    return {std::lround(1000 * (v.x + 2 * q.w * c1.x + 2 * c2.x)),
            std::lround(1000 * (v.y + 2 * q.w * c1.y + 2 * c2.y)),
            std::lround(1000 * (v.z + 2 * q.w * c1.z + 2 * c2.z))};
}

void afficher(const std::array<long, 3>& avant, const std::array<long, 3>& haut) {
    for (long x : avant) {
        std::cout << ' ' << x;
    }
    for (long x : haut) {
        std::cout << ' ' << x;
    }
}

int main() {
    std::string mode;
    int poses;
    if (!(std::cin >> mode >> poses)) {
        return 0;
    }

    constexpr double radiansParDemiDegre = 3.14159265358979323846 / 360.0;
    int erreurs = 0;
    for (int i = 1; i <= poses; ++i) {
        long long lacet, tangage;
        std::cin >> lacet >> tangage;
        const auto a = static_cast<double>(lacet % 720) * radiansParDemiDegre;
        const auto b = static_cast<double>(tangage % 720) * radiansParDemiDegre;
        const auto ca = std::cos(a), sa = std::sin(a), cb = std::cos(b), sb = std::sin(b);
        const Quaternion envoye{{ca * sb, sa * cb, -sa * sb}, ca * cb};
        const Quaternion recu = mode == "WXYZ"
            ? Quaternion{{envoye.u.y, envoye.u.z, envoye.w}, envoye.u.x}
            : envoye;
        const auto avantEnvoye = tourner(envoye, {0, 0, -1});
        const auto hautEnvoye = tourner(envoye, {0, 1, 0});
        const auto avantRecu = tourner(recu, {0, 0, -1});
        const auto hautRecu = tourner(recu, {0, 1, 0});
        const char* verdict = "JUSTE";
        if (avantEnvoye != avantRecu) {
            verdict = "FAUX";
            ++erreurs;
        } else if (hautEnvoye != hautRecu) {
            verdict = "RENVERSE";
            ++erreurs;
        }
        std::cout << i << " ENVOYE";
        afficher(avantEnvoye, hautEnvoye);
        std::cout << '\n' << i << " RECU";
        afficher(avantRecu, hautRecu);
        std::cout << ' ' << verdict << '\n';
    }
    std::cout << "ERREURS " << erreurs << " SUR " << poses << '\n';
}
