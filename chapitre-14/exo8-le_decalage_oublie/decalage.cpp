#include <cmath>
#include <iostream>

namespace {

const long long kDroite[4][2] = { { 1, 0 }, { 0, -1 }, { -1, 0 }, { 0, 1 } };

long long Absolu(long long v) {
    return (v < 0) ? -v : v;
}

// La racine carree entiere, arrondie vers le bas.
long long RacineEntiere(long long n) {
    long long r = static_cast<long long>(std::sqrt(static_cast<double>(n)));
    while (r * r > n) {
        --r;
    }
    while ((r + 1) * (r + 1) <= n) {
        ++r;
    }
    return r;
}

struct Ecoute {
    long long distance = 0;
    const char *cote = "AXE";
};

// Ce qu'entend un auditeur pose en (ax, az), avec le lacet k de la tete.
Ecoute Ecouter(long long ax, long long az, long long sx, long long sz, int k) {
    const long long vx = sx - ax;
    const long long vz = sz - az;
    Ecoute e;
    e.distance = RacineEntiere(vx * vx + vz * vz);
    const long long r = vx * kDroite[k][0] + vz * kDroite[k][1];
    if (r > 0) {
        e.cote = "DROITE";
    } else if (r < 0) {
        e.cote = "GAUCHE";
    }
    return e;
}

}  // namespace

int main() {
    long long sx = 0;
    long long sz = 0;
    std::cin >> sx >> sz;
    int nbImages = 0;
    std::cin >> nbImages;

    // Le decalage de monde : on ne bouge pas la camera, on ajoute un decalage au monde.
    long long decalageX = 0;
    long long decalageZ = 0;
    long long ecartMax = 0;

    for (int t = 1; t <= nbImages; ++t) {
        long long hx = 0;
        long long hz = 0;
        long long lacet = 0;
        long long mx = 0;
        long long mz = 0;
        std::cin >> hx >> hz >> lacet >> mx >> mz;
        const int k = static_cast<int>(((lacet % 4) + 4) % 4);

        // Le deplacement s'ajoute au decalage avant tout autre calcul.
        decalageX += mx;
        decalageZ += mz;

        // AVEC : l'auditeur recoit la position de la tete plus le decalage.
        const long long avecX = hx + decalageX;
        const long long avecZ = hz + decalageZ;
        const Ecoute avec = Ecouter(avecX, avecZ, sx, sz, k);
        // SANS : l'oubli, l'auditeur reste a la position de la tete seule.
        const Ecoute sans = Ecouter(hx, hz, sx, sz, k);

        const long long ecart = Absolu(avec.distance - sans.distance);
        if (ecart > ecartMax) {
            ecartMax = ecart;
        }
        std::cout << t << " AVEC " << avec.distance << " " << avec.cote << " SANS "
                  << sans.distance << " " << sans.cote << "\n";
    }

    std::cout << "ECART_MAX " << ecartMax << "\n";
    return 0;
}
