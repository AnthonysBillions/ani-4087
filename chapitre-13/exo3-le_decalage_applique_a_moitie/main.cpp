#include <iostream>
#include <string>
#include <vector>

int main() {
    int nombrePas;
    if (!(std::cin >> nombrePas)) {
        return 0;
    }

    long long ox = 0, oz = 0;
    for (int i = 0; i < nombrePas; ++i) {
        long long dx, dz;
        std::cin >> dx >> dz;
        ox += dx;
        oz += dz;
    }

    long long cameraX, cameraY, cameraZ;
    int nombreObjets;
    std::cin >> cameraX >> cameraY >> cameraZ >> nombreObjets;
    cameraX += ox;
    cameraZ += oz;
    std::cout << "DECALAGE " << ox << ' ' << oz << '\n';
    if (nombreObjets == 0) {
        std::cout << "AUCUN OBJET\n";
        return 0;
    }

    std::vector<std::string> decroches;
    for (int i = 0; i < nombreObjets; ++i) {
        std::string nom;
        char type;
        long long x, y, z;
        std::cin >> nom >> type >> x >> y >> z;
        const long long moitieX = x - cameraX;
        const long long relatifY = y - cameraY;
        const long long moitieZ = z - cameraZ;
        const long long justeX = (type == 'S' ? x + ox : x) - cameraX;
        const long long justeZ = (type == 'S' ? z + oz : z) - cameraZ;
        std::cout << nom << " JUSTE " << justeX << ' ' << relatifY << ' ' << justeZ
                  << " MOITIE " << moitieX << ' ' << relatifY << ' ' << moitieZ << '\n';
        if (justeX != moitieX || justeZ != moitieZ) {
            decroches.push_back(nom);
        }
    }
    std::cout << "DECROCHES";
    if (decroches.empty()) {
        std::cout << " AUCUN";
    }
    for (const auto& nom : decroches) {
        std::cout << ' ' << nom;
    }
    std::cout << '\n';
}
