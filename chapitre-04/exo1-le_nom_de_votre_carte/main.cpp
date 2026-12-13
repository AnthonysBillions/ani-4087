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

std::vector<std::string> ordre(const std::string &systeme) {
    if (systeme == "WINDOWS") {
        return {"VULKAN", "DX12", "DX11", "OPENGL", "SOFTWARE"};
    }
    if (systeme == "MACOS") {
        return {"METAL", "OPENGL", "SOFTWARE"};
    }
    if (systeme == "IOS") {
        return {"METAL", "SOFTWARE"};
    }
    return {"VULKAN", "OPENGL", "SOFTWARE"};
}

int main() {
    const std::map<std::string, std::string> noms = {
        {"VULKAN", "Vulkan"}, {"DX12", "DirectX 12"}, {"DX11", "DirectX 11"},
        {"OPENGL", "OpenGL"}, {"METAL", "Metal"},     {"SOFTWARE", "Software"}};
    int total, ignorees = 0, logiciels = 0;
    std::cin >> total;
    std::set<std::string> differentes;
    for (int i = 0; i < total; ++i) {
        int nombre;
        std::string machine, systeme;
        std::cin >> machine >> systeme >> nombre;
        const auto priorite = ordre(systeme);
        std::set<std::string> disponibles{"SOFTWARE"};
        for (int j = 0; j < nombre; ++j) {
            std::string api;
            std::cin >> api;
            disponibles.insert(api);
            ignorees += std::find(priorite.begin(), priorite.end(), api) == priorite.end();
        }
        for (const auto &api : priorite) {
            if (disponibles.count(api) > 0) {
                std::cout << machine << ' ' << noms.at(api) << '\n';
                logiciels += api == "SOFTWARE";
                differentes.insert(api);
                break;
            }
        }
    }
    std::cout << "IGNOREES " << ignorees << "\nLOGICIEL " << logiciels << "\nDIFFERENTES "
              << differentes.size() << '\n';
}
