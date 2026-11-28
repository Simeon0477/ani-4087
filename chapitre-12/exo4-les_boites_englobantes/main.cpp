#include <iostream>
#include <vector>

namespace {

struct Camera {
    long long x = 0;
    long long z = 0;
    int k = 0;      // direction, en quarts de tour : 0 regarde vers -z
};

// Retranche la camera, puis tourne le coin de k quarts de tour : la camera regarde alors vers -z.
void Ramener(long long x, long long z, const Camera &camera, long long &rx, long long &rz) {
    const long long dx = x - camera.x;
    const long long dz = z - camera.z;
    switch (camera.k % 4) {
        case 0: rx = dx;  rz = dz;  break;
        case 1: rx = dz;  rz = -dx; break;
        case 2: rx = -dx; rz = -dz; break;
        default: rx = -dz; rz = dx; break;
    }
}

// Un objet est elimine si ses quatre coins sont dehors d'un meme bord du champ.
bool Elimine(long long xMin, long long xMax, long long zMin, long long zMax,
             const Camera &camera, long long fond) {
    const long long coins[4][2] = {
        { xMin, zMin }, { xMax, zMin }, { xMax, zMax }, { xMin, zMax }
    };
    bool dehorsDroit = true;
    bool dehorsGauche = true;
    bool dehorsFond = true;
    for (const auto &coin : coins) {
        long long x = 0;
        long long z = 0;
        Ramener(coin[0], coin[1], camera, x, z);
        dehorsDroit = dehorsDroit && (x + z > 0);
        dehorsGauche = dehorsGauche && (z - x > 0);
        dehorsFond = dehorsFond && (z < -fond);     // un coin pose sur un bord est dedans
    }
    return dehorsDroit || dehorsGauche || dehorsFond;
}

struct Objet {
    long long x = 0;
    long long z = 0;
    long long hx = 0;
    long long hz = 0;
};

}  // namespace

int main() {
    long long fond = 0;
    int nbVues = 0;
    std::cin >> fond >> nbVues;

    std::vector<Camera> vues(static_cast<std::size_t>(nbVues));
    for (Camera &v : vues) {
        std::cin >> v.x >> v.z >> v.k;
    }
    int nbObjets = 0;
    std::cin >> nbObjets;
    std::vector<Objet> objets(static_cast<std::size_t>(nbObjets));
    for (Objet &o : objets) {
        std::cin >> o.x >> o.z >> o.hx >> o.hz;
    }

    if (nbVues == 0) {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }

    for (int j = 1; j <= nbVues; ++j) {
        const Camera &camera = vues[static_cast<std::size_t>(j - 1)];
        int elimines[2] = { 0, 0 };      // 0 : boites justes, 1 : boites oubliees
        int dessines[2] = { 0, 0 };
        for (const Objet &o : objets) {
            // La boite juste est dans l'espace du monde ; l'oubliee est restee a l'origine.
            const bool juste =
                Elimine(o.x - o.hx, o.x + o.hx, o.z - o.hz, o.z + o.hz, camera, fond);
            const bool oubli = Elimine(-o.hx, o.hx, -o.hz, o.hz, camera, fond);
            (juste ? elimines[0] : dessines[0])++;
            (oubli ? elimines[1] : dessines[1])++;
        }
        std::cout << "VUE " << j << " JUSTE ELIMINES " << elimines[0] << " DESSINES "
                  << dessines[0] << "\n";
        std::cout << "VUE " << j << " OUBLI ELIMINES " << elimines[1] << " DESSINES "
                  << dessines[1] << "\n";
    }
    return 0;
}
