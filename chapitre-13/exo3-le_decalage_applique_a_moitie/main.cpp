#include <iostream>
#include <string>
#include <vector>

namespace {

struct Objet {
    std::string nom;
    char type = 'D';
    long long x = 0;
    long long y = 0;
    long long z = 0;
};

}  // namespace

int main() {
    int nbPas = 0;
    std::cin >> nbPas;
    long long decalageX = 0;
    long long decalageZ = 0;
    for (int i = 0; i < nbPas; ++i) {
        long long dx = 0;
        long long dz = 0;
        std::cin >> dx >> dz;
        decalageX += dx;
        decalageZ += dz;
    }
    std::cout << "DECALAGE " << decalageX << " " << decalageZ << "\n";

    long long teteX = 0;
    long long teteY = 0;
    long long teteZ = 0;
    std::cin >> teteX >> teteY >> teteZ;
    int nbObjets = 0;
    std::cin >> nbObjets;
    if (nbObjets == 0) {
        std::cout << "AUCUN OBJET\n";
        return 0;
    }

    // La camera est decalee dans les deux versions ; la hauteur ne recoit jamais de decalage.
    const long long cameraX = teteX + decalageX;
    const long long cameraY = teteY;
    const long long cameraZ = teteZ + decalageZ;

    std::vector<std::string> decroches;
    for (int i = 0; i < nbObjets; ++i) {
        Objet o;
        std::cin >> o.nom >> o.type >> o.x >> o.y >> o.z;

        // Version juste : ce qui est suivi (S) suit le decalage ; le decor (D) ne bouge jamais.
        const long long justeX = (o.type == 'S') ? o.x + decalageX : o.x;
        const long long justeZ = (o.type == 'S') ? o.z + decalageZ : o.z;
        // Version a moitie : l'objet reste ou le monde etait.
        const long long moitieX = o.x;
        const long long moitieZ = o.z;

        std::cout << o.nom << " JUSTE " << justeX - cameraX << " " << o.y - cameraY << " "
                  << justeZ - cameraZ << " MOITIE " << moitieX - cameraX << " " << o.y - cameraY
                  << " " << moitieZ - cameraZ << "\n";
        if (justeX != moitieX || justeZ != moitieZ) {
            decroches.push_back(o.nom);
        }
    }

    std::cout << "DECROCHES";
    if (decroches.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string &nom : decroches) {
            std::cout << " " << nom;
        }
    }
    std::cout << "\n";
    return 0;
}
