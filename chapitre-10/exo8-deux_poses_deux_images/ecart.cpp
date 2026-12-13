#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

int main() {
    long long total, delai;
    std::cin >> total >> delai;
    long long positions = 0, angles = 0;
    for (long long t = 1; t <= total; ++t) {
        long long x1, z1, a1, x2, z2, a2;
        std::cin >> x1 >> z1 >> a1 >> x2 >> z2 >> a2;
        const auto p = std::llround(
            std::hypot(static_cast<long double>(x2) - x1, static_cast<long double>(z2) - z1));
        const auto a = std::abs(a2 - a1);
        positions += p;
        angles += a;
        std::cout << t << " POSITION " << p << " ANGLE " << a << '\n';
    }
    if (total == 0 || delai == 0) {
        std::cout << "AUCUNE\n";
    } else {
        std::cout << "MOYENNE POSITION " << positions / total << "\nMOYENNE ANGLE "
                  << angles / total << "\nVITESSE " << angles / total / delai << '\n';
    }
}
