#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <string>

struct Type {
    std::uint64_t taille;
    std::uint64_t alignement;
};

std::uint64_t aligner(std::uint64_t offset, std::uint64_t alignement) {
    return offset + (alignement - offset % alignement) % alignement;
}

int main() {
    const std::map<std::string, Type> types = {
        {"U8", {1, 1}},   {"BOOL", {1, 1}}, {"U16", {2, 2}}, {"U32", {4, 4}},
        {"F32", {4, 4}},  {"F64", {8, 8}},  {"VEC3", {12, 4}},
        {"QUAT", {16, 4}}, {"POSE", {28, 4}}
    };
    int champs;
    if (!(std::cin >> champs)) {
        return 0;
    }

    std::uint64_t offset = 0, brut = 0, alignementMax = 1;
    for (int i = 1; i <= champs; ++i) {
        std::string nom;
        std::cin >> nom;
        const auto type = types.at(nom);
        offset = aligner(offset, type.alignement);
        std::cout << i << ' ' << nom << ' ' << offset << '\n';
        offset += type.taille;
        brut += type.taille;
        alignementMax = std::max(alignementMax, type.alignement);
    }
    const auto taille = aligner(offset, alignementMax);
    std::cout << "BRUT " << brut << "\nSTRUCTURE " << taille
              << "\nDATAGRAMME " << taille + 28 << '\n';

    int lignes;
    std::cin >> lignes;
    for (int i = 0; i < lignes; ++i) {
        std::uint64_t personnes, cadence;
        std::cin >> personnes >> cadence;
        const auto octets = taille * personnes * cadence;
        const auto dixiemes = octets / 1024 * 10 + (octets % 1024 * 10 + 512) / 1024;
        std::cout << personnes << ' ' << cadence << ' ' << octets << ' '
                  << dixiemes / 10 << '.' << dixiemes % 10 << '\n';
    }
}
