#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    int nombrePersonnes, nombreConfigurations;
    if (!(std::cin >> nombrePersonnes >> nombreConfigurations)) {
        return 0;
    }
    if (nombrePersonnes == 0) {
        std::cout << "AUCUNE PERSONNE\n";
        return 0;
    }

    std::vector<std::string> configurations(nombreConfigurations);
    std::unordered_map<std::string, int> indices;
    for (int i = 0; i < nombreConfigurations; ++i) {
        std::cin >> configurations[i];
        indices.emplace(configurations[i], i);
    }

    std::vector<long long> sommesConfigurations(nombreConfigurations);
    std::vector<long long> sommesPassages(nombreConfigurations);
    std::vector<int> reference;
    bool identiques = true;
    bool premierPartout = nombreConfigurations >= 1;
    bool secondPartout = nombreConfigurations >= 2;
    for (int i = 0; i < nombrePersonnes; ++i) {
        std::string personne;
        std::cin >> personne;
        std::vector<int> notes(nombreConfigurations);
        for (int j = 0; j < nombreConfigurations; ++j) {
            std::string configuration;
            int note;
            std::cin >> configuration >> note;
            const int index = indices.at(configuration);
            notes[index] = note;
            sommesConfigurations[index] += note;
            sommesPassages[j] += note;
        }

        std::vector<int> classement(nombreConfigurations);
        std::iota(classement.begin(), classement.end(), 0);
        std::stable_sort(classement.begin(), classement.end(),
            [&](int a, int b) { return notes[a] > notes[b]; });

        std::cout << personne;
        for (int index : classement) {
            std::cout << ' ' << configurations[index];
        }
        std::cout << '\n';

        if (i == 0) {
            reference = classement;
        } else {
            identiques = identiques && classement == reference;
            premierPartout = premierPartout && classement[0] == reference[0];
            secondPartout = secondPartout && classement[1] == reference[1];
        }
    }

    std::cout << "IDENTIQUES " << (identiques ? "OUI" : "NON") << '\n';
    for (int i = 0; i < nombreConfigurations; ++i) {
        std::cout << "MOYENNE " << configurations[i] << ' '
                  << sommesConfigurations[i] * 10 / nombrePersonnes << '\n';
    }
    for (int i = 0; i < nombreConfigurations; ++i) {
        std::cout << "PASSAGE " << i + 1 << ' ' << sommesPassages[i] * 10 / nombrePersonnes << '\n';
    }
    std::cout << "PREMIER_PARTOUT "
              << (premierPartout ? configurations[reference[0]] : "AUCUNE") << '\n';
    std::cout << "SECOND_PARTOUT "
              << (secondPartout ? configurations[reference[1]] : "AUCUNE") << '\n';
}
