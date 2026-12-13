#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
    int total, appuis = 0, saisies = 0, refuses = 0;
    std::cin >> total;
    bool precedent = false, courant = false, change = false, actif = false;
    for (int t = 1; t <= total; ++t) {
        int p, syncs, focus;
        std::cin >> p >> syncs >> focus;
        appuis += p != 0 && !precedent;
        precedent = p != 0;
        if (focus == 0) {
            refuses += syncs;
        } else {
            for (int i = 0; i < syncs; ++i) {
                change = precedent != courant;
                courant = precedent;
                actif = true;
            }
        }
        saisies += courant && change;
        std::cout << t << ' ' << courant << ' ' << change << ' ' << actif << ' '
                  << (courant && change ? "SAISIT" : "-") << '\n';
    }
    std::cout << "APPUIS REELS " << appuis << "\nSAISIES " << saisies << "\nSYNC REFUSEES "
              << refuses << '\n';
}
