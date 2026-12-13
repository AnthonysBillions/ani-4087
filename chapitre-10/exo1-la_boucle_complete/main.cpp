#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

struct Trame {
    bool attendue = false;
    bool ouverte = false;
    bool vues = false;
    bool termine = false;
    bool emprunts[2] = {};

    std::string appliquer(const std::string &appel) {
        if (termine) {
            return "APRES_END";
        }
        if (appel == "WAIT") {
            if (ouverte) {
                return "WAIT_APRES_BEGIN";
            }
            attendue = true;
        } else if (appel == "BEGIN") {
            if (!attendue) {
                return "BEGIN_SANS_WAIT";
            }
            if (ouverte) {
                return "DOUBLE_BEGIN";
            }
            ouverte = true;
        } else if (appel == "VUES") {
            if (!attendue) {
                return "VUES_SANS_WAIT";
            }
            vues = true;
        } else if (appel == "END") {
            if (!ouverte) {
                return "END_SANS_BEGIN";
            }
            if (emprunts[0] || emprunts[1]) {
                return "END_IMAGE_PRISE";
            }
            termine = true;
        } else {
            bool &prise = emprunts[appel.back() == 'D'];
            if (appel.front() == 'P') {
                if (!ouverte) {
                    return "PREND_SANS_BEGIN";
                }
                if (!vues) {
                    return "PREND_SANS_VUES";
                }
                if (prise) {
                    return "DOUBLE_PREND";
                }
                prise = true;
            } else {
                if (!prise) {
                    return "LACHE_SANS_PREND";
                }
                prise = false;
            }
        }
        return {};
    }
};

int main() {
    int total;
    std::cin >> total;
    int justes = 0;
    for (int t = 1; t <= total; ++t) {
        Trame trame;
        int appels;
        std::cin >> appels;
        int place = appels + 1;
        std::string faute;
        for (int i = 1; i <= appels; ++i) {
            std::string appel;
            std::cin >> appel;
            if (faute.empty()) {
                faute = trame.appliquer(appel);
                if (!faute.empty()) {
                    place = i;
                }
            }
        }
        if (faute.empty() && !trame.termine) {
            faute = "SANS_END";
        }
        if (faute.empty()) {
            ++justes;
            std::cout << t << " OK\n";
        } else {
            std::cout << t << " FAUTE " << place << ' ' << faute << '\n';
        }
    }
    std::cout << "JUSTES " << justes << "\nFAUTIVES " << total - justes << '\n';
}
