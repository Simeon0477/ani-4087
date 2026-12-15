#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace {

const double kPi = 3.14159265358979323846;

double EnRadians(double degres) {
    return degres * kPi / 180.0;
}

}  // namespace

int main() {
    long long hx = 0;
    long long hy = 0;
    long long hz = 0;
    long long sx = 0;
    long long sy = 0;
    long long sz = 0;
    std::cin >> hx >> hy >> hz >> sx >> sy >> sz;
    std::string mode;
    std::cin >> mode;
    int nbLacets = 0;
    std::cin >> nbLacets;

    // Les positions sont en centimetres, la distance en metres.
    const double vx = static_cast<double>(sx - hx) / 100.0;
    const double vy = static_cast<double>(sy - hy) / 100.0;
    const double vz = static_cast<double>(sz - hz) / 100.0;
    const double distance = std::sqrt(vx * vx + vy * vy + vz * vz);
    const bool memePlace = (sx == hx && sy == hy && sz == hz);

    std::cout << std::fixed << std::setprecision(3);
    std::vector<std::pair<long long, long long>> couples;
    long long premier = 0;
    for (int i = 0; i < nbLacets; ++i) {
        long long lacet = 0;
        std::cin >> lacet;
        if (i == 0) {
            premier = lacet;
        }
        // SUIVIE : l'auditeur prend le lacet de la ligne. FIGEE : il garde le premier.
        const long long lacetAuditeur = (mode == "SUIVIE") ? lacet : premier;
        const double angle = EnRadians(static_cast<double>(lacetAuditeur));

        double g = 1.0;
        double d = 1.0;
        if (!memePlace) {
            // La droite de la tete vaut (cos L, 0, -sin L) ; la hauteur ne compte que dans dist.
            const double c = (vx * std::cos(angle) - vz * std::sin(angle)) / distance;
            const double attenuation = (distance > 1.0) ? 1.0 / distance : 1.0;
            g = attenuation * (1.0 - c) / 2.0;
            d = attenuation * (1.0 + c) / 2.0;
        }

        const char *cote = "INCERTAIN";
        if (d > 1.3 * g) {
            cote = "DROITE";
        } else if (g > 1.3 * d) {
            cote = "GAUCHE";
        }
        std::cout << lacet << " " << g << " " << d << " " << cote << "\n";

        // Les couples se comptent sur les valeurs arrondies au millieme.
        const std::pair<long long, long long> couple(std::llround(g * 1000.0),
                                                     std::llround(d * 1000.0));
        bool dejaVu = false;
        for (const std::pair<long long, long long> &autre : couples) {
            if (autre == couple) {
                dejaVu = true;
            }
        }
        if (!dejaVu) {
            couples.push_back(couple);
        }
    }

    std::cout << "DIFFERENTES " << couples.size() << "\n";
    return 0;
}
