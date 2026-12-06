#include <cmath>
#include <iostream>

namespace {

const double kPi = 3.14159265358979323846;

double EnRadians(long long degres) {
    return static_cast<double>(degres) * kPi / 180.0;
}

}  // namespace

int main() {
    long long vitesse = 0;
    long long zoneMorte = 0;
    std::cin >> vitesse >> zoneMorte;
    int nbImages = 0;
    std::cin >> nbImages;
    if (nbImages == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    // Le decalage du monde, en double : on n'arrondit qu'a l'affichage.
    double decalageX = 0.0;
    double decalageZ = 0.0;
    double distance = 0.0;

    for (int i = 1; i <= nbImages; ++i) {
        long long lacet = 0;
        long long tangage = 0;
        long long sx = 0;
        long long sy = 0;
        long long dt = 0;
        std::cin >> lacet >> tangage >> sx >> sy >> dt;

        const char *etat = "MARCHE";
        // La zone morte se compare en carres, en entiers, sans racine.
        const long long carre = sx * sx + sy * sy;
        if (carre < zoneMorte * zoneMorte) {
            etat = "ZONE_MORTE";
        } else {
            // L'avant du regard, aplati : on laisse de cote sa composante verticale.
            double fx = -std::sin(EnRadians(lacet)) * std::cos(EnRadians(tangage));
            double fz = -std::cos(EnRadians(lacet)) * std::cos(EnRadians(tangage));
            const double longueur = std::sqrt(fx * fx + fz * fz);
            if (longueur <= 0.0001) {
                etat = "VERTICAL";
            } else {
                // On renormalise, puis la droite se calcule dans le plan du sol.
                fx = fx / longueur;
                fz = fz / longueur;
                const double rx = -fz;
                const double rz = fx;

                const double a = std::sqrt(static_cast<double>(carre)) / 1000.0;
                const double m = static_cast<double>(zoneMorte) / 1000.0;
                const double utile = (a - m) / (1.0 - m);
                const double v = static_cast<double>(vitesse);
                const double pas = v * utile * static_cast<double>(dt) / 1000.0;
                const double nx = static_cast<double>(sx) / (1000.0 * a);
                const double ny = static_cast<double>(sy) / (1000.0 * a);

                const double px = (fx * ny + rx * nx) * pas;
                const double pz = (fz * ny + rz * nx) * pas;
                decalageX += px;
                decalageZ += pz;
                distance += std::sqrt(px * px + pz * pz);
            }
        }
        std::cout << i << " " << std::llround(decalageX) << " " << std::llround(decalageZ) << " "
                  << etat << "\n";
    }

    std::cout << "DISTANCE " << std::llround(distance) << "\n";
    return 0;
}
