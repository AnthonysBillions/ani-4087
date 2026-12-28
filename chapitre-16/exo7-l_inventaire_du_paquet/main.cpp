#include <cstdint>
#include <iostream>
#include <string>

int main() {
    int fichiers;
    if (!(std::cin >> fichiers)) {
        return 0;
    }

    std::uint64_t total = 0, gain = 0;
    bool liste = false;
    for (int i = 0; i < fichiers; ++i) {
        std::string chemin, type, verdict;
        std::uint64_t octets;
        std::cin >> chemin >> octets >> type;
        total += octets;
        if (type == "TEXTURE") {
            std::uint64_t livree, employee;
            std::cin >> livree >> employee;
            if (livree > employee) {
                const auto cote = livree / employee;
                const auto rapport = cote * cote;
                if (octets > 102400) {
                    gain += octets - octets / rapport;
                }
                verdict = "REDUIRE " + std::to_string(rapport);
            } else {
                verdict = "NECESSAIRE";
            }
        } else if (type == "EXECUTABLE") {
            std::string configuration;
            std::cin >> configuration;
            verdict = configuration == "Release" ? "NECESSAIRE" : "REFAIRE_EN_RELEASE";
        } else {
            verdict = "A_JUSTIFIER";
        }
        if (octets > 102400) {
            liste = true;
            std::cout << chemin << ' ' << octets << ' ' << verdict << '\n';
        }
    }
    if (!liste) {
        std::cout << "AUCUN\n";
    }
    std::cout << "TOTAL " << total << "\nGAIN " << gain << "\nAPRES " << total - gain << '\n';
}
