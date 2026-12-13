#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <set>
#include <string>
#include <vector>

int main() {
    const std::string simples[] = {
        "RENDER2D",  "RENDER3D", "TEXT",       "UI",        "SHADOW",     "POST_PROCESS", "VFX",
        "ANIMATION", "OVERLAY",  "SIMULATION", "OFFSCREEN", "RAYTRACING", "GPU_CULLING"};
    std::map<std::string, std::uint32_t> bits{{"NONE", 0},
                                              {"2D_ESSENTIALS", 5},
                                              {"3D_BASE", 50},
                                              {"DEBUG", 768},
                                              {"ALL", UINT32_MAX}};
    for (int i = 0; i < 13; ++i) {
        bits[simples[i]] = 1u << i;
    }
    int total;
    std::cin >> total;
    std::uint32_t valeur = total == 0 ? UINT32_MAX : 0u;
    for (int i = 0; i < total; ++i) {
        std::string nom;
        std::cin >> nom;
        const auto bit = bits.find(nom);
        if (bit != bits.end()) {
            valeur |= bit->second;
        } else {
            std::cout << "INCONNU " << nom << '\n';
        }
    }
    std::cout << "VALEUR " << valeur << "\nHEXA 0x" << std::uppercase << std::hex
              << std::setw(8) << std::setfill('0') << valeur << std::dec << '\n';
    const std::pair<std::string, std::string> dependances[] = {
        {"TEXT", "RENDER2D"},   {"UI", "RENDER2D"},      {"UI", "TEXT"},
        {"SHADOW", "RENDER3D"}, {"OVERLAY", "RENDER2D"}, {"OVERLAY", "TEXT"}};
    for (const auto &[source, requise] : dependances) {
        if ((valeur & bits.at(source)) != 0 && (valeur & bits.at(requise)) == 0) {
            std::cout << "MANQUE " << source << ' ' << requise << '\n';
        }
    }
    int allumes = 0;
    for (const auto &nom : simples) {
        allumes += (valeur & bits.at(nom)) != 0;
    }
    std::cout << "ALLUMES " << allumes << "\nETEINTS " << 13 - allumes << '\n';
}
