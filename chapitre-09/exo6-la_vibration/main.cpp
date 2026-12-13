#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
    int total, bonnes = 0, longues = 0, muettes = 0;
    long long temps = 0;
    std::cin >> total;
    for (int i = 1; i <= total; ++i) {
        long long a, d, f;
        std::cin >> a >> d >> f;
        a = std::clamp(a, 0LL, 100LL);
        const char *verdict = "BREVE";
        if (a == 0) {
            verdict = "MUETTE";
            ++muettes;
        } else if (d >= 50 && d <= 200) {
            verdict = "BONNE";
            ++bonnes;
        } else if (d > 200) {
            verdict = "LONGUE";
            ++longues;
        }
        temps += std::max(0LL, d);
        std::cout << i << ' ' << a << ' ' << (d > 0 ? std::to_string(d) : "MIN") << ' '
                  << (f > 0 ? std::to_string(f) : "DEFAUT") << ' ' << verdict << '\n';
    }
    std::cout << "BONNES " << bonnes << "\nLONGUES " << longues << "\nMUETTES " << muettes
              << "\nTEMPS " << temps << '\n';
}
