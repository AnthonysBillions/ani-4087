#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

struct Session {
    bool ouverte = false;
    int debuts = 0, fins = 0, refus = 0, images = 0;

    bool Wait() {
        refus += ouverte;
        return !ouverte;
    }

    bool Begin() {
        if (ouverte) {
            ++refus;
            return false;
        }
        ++debuts;
        ouverte = true;
        return true;
    }

    void End() {
        if (ouverte) {
            ++fins;
            ouverte = false;
        } else {
            ++refus;
        }
    }
};

struct GardeTrame {
    Session &session;
    bool actif;

    GardeTrame(Session& s, bool commencee) : session(s), actif(commencee) {}
    GardeTrame(const GardeTrame&) = delete;
    GardeTrame& operator=(const GardeTrame&) = delete;

    ~GardeTrame() {
        if (actif) {
            session.End();
        }
    }
};

void boucle(const std::string &chemins, Session &session, bool avec) {
    for (char signe : chemins) {
        const bool wait = session.Wait();
        const bool begin = session.Begin();
        const GardeTrame garde{session, avec && begin};
        if (!wait && (signe == 'N' || signe == 'C')) {
            signe = 'V';
        }
        if (signe == 'C') {
            continue;
        }
        if (signe == 'R') {
            return;
        }
        session.images += signe == 'N';
        if (!avec) {
            session.End();
        }
    }
}

int main() {
    int total;
    std::cin >> total;
    std::string chemins;
    if (total > 0) {
        std::cin >> chemins;
    }
    for (bool avec : {false, true}) {
        Session session;
        boucle(chemins, session, avec);
        std::cout << (avec ? "AVEC" : "SANS") << " DEBUTS " << session.debuts << " FINS "
                  << session.fins << " REFUS " << session.refus << " IMAGES " << session.images
                  << " OUVERTE " << (session.ouverte ? "OUI" : "NON") << '\n';
    }
}
