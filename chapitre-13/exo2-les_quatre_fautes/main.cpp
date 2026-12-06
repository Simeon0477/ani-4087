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
    int nbPoses = 0;
    std::cin >> vitesse >> nbPoses;
    if (nbPoses == 0) {
        std::cout << "AUCUNE POSE\n";
        return 0;
    }

    int plonge = 0;
    int monte = 0;
    int lent = 0;
    int roule = 0;
    int garde = 0;
    const double v = static_cast<double>(vitesse);

    for (int i = 1; i <= nbPoses; ++i) {
        long long lacet = 0;
        long long tangage = 0;
        long long roulis = 0;
        std::cin >> lacet >> tangage >> roulis;

        const double fx = -std::cos(EnRadians(tangage)) * std::sin(EnRadians(lacet));
        const double fy = std::sin(EnRadians(tangage));
        const double fz = -std::cos(EnRadians(tangage)) * std::cos(EnRadians(lacet));
        const double ry = std::sin(EnRadians(roulis)) * std::cos(EnRadians(tangage));
        const double plat = std::sqrt(fx * fx + fz * fz);

        // On arrondit chaque grandeur avant de comparer.
        const long long vy = std::llround(v * fy);
        const long long h = std::llround(v * plat);
        const long long ly = std::llround(v * ry);

        std::cout << i << " " << vy << " " << h << " " << ly;
        bool aucune = true;
        if (vy < 0) {
            std::cout << " PLONGE";
            ++plonge;
            aucune = false;
        }
        if (vy > 0) {
            std::cout << " MONTE";
            ++monte;
            aucune = false;
        }
        if (h < vitesse) {
            std::cout << " LENT";
            ++lent;
            aucune = false;
        }
        if (ly != 0) {
            std::cout << " ROULE";
            ++roule;
            aucune = false;
        }
        // Le garde-fou se teste avant tout arrondi.
        if (plat <= 0.0001) {
            std::cout << " GARDE";
            ++garde;
            aucune = false;
        }
        if (aucune) {
            std::cout << " AUCUNE";
        }
        std::cout << "\n";
    }

    std::cout << "PLONGE " << plonge << " MONTE " << monte << " LENT " << lent << " ROULE " << roule
              << " GARDE " << garde << "\n";
    return 0;
}
