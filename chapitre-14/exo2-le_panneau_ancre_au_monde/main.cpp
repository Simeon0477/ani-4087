#include <cmath>
#include <iomanip>
#include <iostream>

namespace {

const double kPi = 3.14159265358979323846;

double EnRadians(double degres) {
    return degres * kPi / 180.0;
}

double EnDegres(double radians) {
    return radians * 180.0 / kPi;
}

}  // namespace

int main() {
    long long pixels = 0;
    long long champ = 0;
    std::cin >> pixels >> champ;
    const double densite = static_cast<double>(pixels) / static_cast<double>(champ);

    long long px = 0;
    long long pz = 0;
    long long nx = 0;
    long long nz = 0;
    long long hauteur = 0;
    std::cin >> px >> pz >> nx >> nz >> hauteur;
    int nbPositions = 0;
    std::cin >> nbPositions;

    int lisibles = 0;
    double plusGrande = 0.0;          // la plus grande distance retenue, lisible ou non
    bool retenue = false;
    std::cout << std::fixed << std::setprecision(1);

    for (int i = 1; i <= nbPositions; ++i) {
        long long x = 0;
        long long z = 0;
        std::cin >> x >> z;
        const long long vx = x - px;
        const long long vz = z - pz;

        // Derriere le panneau, ou dans son plan : un produit scalaire negatif ou nul.
        if (vx * nx + vz * nz <= 0) {
            std::cout << i << " DOS\n";
            continue;
        }

        // On compare les carres, en entiers, pour la limite de 500 mm.
        const long long carre = vx * vx + vz * vz;
        const double d = std::sqrt(static_cast<double>(carre));
        if (carre < 250000) {
            std::cout << i << " " << std::llround(d) << " TROP_PRES\n";
            continue;
        }

        retenue = true;
        if (d > plusGrande) {
            plusGrande = d;
        }
        const double angle = EnDegres(2.0 * std::atan(static_cast<double>(hauteur) / (2.0 * d)));
        const double p = angle * densite;
        const char *verdict = "LISIBLE";
        if (p < 12.0) {
            verdict = "ILLISIBLE";
        } else if (p < 20.0) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }
        std::cout << i << " " << std::llround(d) << " " << p << " " << verdict << "\n";
    }

    std::cout << "LISIBLE " << lisibles << " SUR " << nbPositions << "\n";
    if (!retenue) {
        std::cout << "HAUTEUR_MIN AUCUNE\n";
    } else {
        const double angleMinimal = 20.0 / densite;
        const double minimale = 2.0 * plusGrande * std::tan(EnRadians(angleMinimal) / 2.0);
        std::cout << "HAUTEUR_MIN " << static_cast<long long>(std::ceil(minimale)) << "\n";
    }
    return 0;
}
