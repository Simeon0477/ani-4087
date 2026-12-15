#include <iostream>

namespace {

// Le decalage local (a, b) tourne de k quarts de tour : (a, b), (b, -a), (-a, -b), (-b, a).
const long long kRotation[4][2][2] = {
    { { 1, 0 }, { 0, 1 } },
    { { 0, 1 }, { -1, 0 } },
    { { -1, 0 }, { 0, -1 } },
    { { 0, -1 }, { 1, 0 } }
};
const long long kAvant[4][2] = { { 0, -1 }, { -1, 0 }, { 0, 1 }, { 1, 0 } };
const long long kDroite[4][2] = { { 1, 0 }, { 0, -1 }, { -1, 0 }, { 0, 1 } };

struct Point {
    long long x = 0;
    long long z = 0;
};

// Ramene un lacet entre 0 et 3 par le reste positif de sa division par 4.
int Quart(long long k) {
    return static_cast<int>(((k % 4) + 4) % 4);
}

Point Tourner(const Point &decalage, int k) {
    Point r;
    r.x = kRotation[k][0][0] * decalage.x + kRotation[k][0][1] * decalage.z;
    r.z = kRotation[k][1][0] * decalage.x + kRotation[k][1][1] * decalage.z;
    return r;
}

long long Absolu(long long v) {
    return (v < 0) ? -v : v;
}

// Le panneau est VU si F > 0 et si |G| <= F, ou F est devant la tete et G sur sa droite.
bool Vu(const Point &tete, int k, const Point &panneau) {
    const long long vx = panneau.x - tete.x;
    const long long vz = panneau.z - tete.z;
    const long long f = vx * kAvant[k][0] + vz * kAvant[k][1];
    const long long g = vx * kDroite[k][0] + vz * kDroite[k][1];
    return f > 0 && Absolu(g) <= f;
}

void Afficher(int image, const char *nom, const Point &p, bool vu, int &compteur) {
    std::cout << image << " " << nom << " " << p.x << " " << p.z << " " << (vu ? "VU" : "HORS")
              << "\n";
    if (vu) {
        ++compteur;
    }
}

}  // namespace

int main() {
    Point monde;
    Point corps;
    Point decalageTete;
    Point decalageMain;
    std::cin >> monde.x >> monde.z >> corps.x >> corps.z;
    std::cin >> decalageTete.x >> decalageTete.z >> decalageMain.x >> decalageMain.z;
    int nbImages = 0;
    std::cin >> nbImages;

    int vusMonde = 0;
    int vusCorps = 0;
    int vusMain = 0;
    int vusTete = 0;

    for (int t = 1; t <= nbImages; ++t) {
        Point tete;
        Point main;
        long long lacetTete = 0;
        long long lacetMain = 0;
        std::cin >> tete.x >> tete.z >> lacetTete >> main.x >> main.z >> lacetMain;
        const int kTete = Quart(lacetTete);
        const int kMain = Quart(lacetMain);

        // Au monde : le panneau ne bouge pas.
        const Point auMonde = monde;
        // Au corps : il suit la position de la tete, jamais son lacet.
        Point auCorps;
        auCorps.x = tete.x + corps.x;
        auCorps.z = tete.z + corps.z;
        // A la main : la position de la main plus son decalage, tourne du lacet de la main.
        const Point rotationMain = Tourner(decalageMain, kMain);
        Point aLaMain;
        aLaMain.x = main.x + rotationMain.x;
        aLaMain.z = main.z + rotationMain.z;
        // A la tete : la position de la tete plus son decalage, tourne du lacet de la tete.
        const Point rotationTete = Tourner(decalageTete, kTete);
        Point aLaTete;
        aLaTete.x = tete.x + rotationTete.x;
        aLaTete.z = tete.z + rotationTete.z;

        Afficher(t, "MONDE", auMonde, Vu(tete, kTete, auMonde), vusMonde);
        Afficher(t, "CORPS", auCorps, Vu(tete, kTete, auCorps), vusCorps);
        Afficher(t, "MAIN", aLaMain, Vu(tete, kTete, aLaMain), vusMain);
        Afficher(t, "TETE", aLaTete, Vu(tete, kTete, aLaTete), vusTete);
    }

    std::cout << "VU MONDE " << vusMonde << " CORPS " << vusCorps << " MAIN " << vusMain << " TETE "
              << vusTete << "\n";
    return 0;
}
