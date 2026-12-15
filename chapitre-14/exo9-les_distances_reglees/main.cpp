#include <cmath>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Configuration {
    std::string modele;
    long long minimum = 0;
    long long maximum = 0;
    long long chute = 0;
};

// Ramene un gain entre 0 et 1.
double Borne(double g) {
    if (g < 0.0) {
        return 0.0;
    }
    if (g > 1.0) {
        return 1.0;
    }
    return g;
}

double Gain(const Configuration &c, long long distance) {
    // La chute, sans division entiere.
    const double c100 = static_cast<double>(c.chute) / 100.0;
    const double dist = static_cast<double>(distance);
    const double min = static_cast<double>(c.minimum);
    const double max = static_cast<double>(c.maximum);
    if (c.modele == "INVERSE") {
        if (dist < min) {
            return 1.0;
        }
        if (dist > max) {
            return 0.0;                // la coupure n'a lieu qu'au-dela de max
        }
        return min / (min + c100 * (dist - min));
    }
    if (c.modele == "LINEAIRE") {
        return Borne(1.0 - c100 * (dist - min) / (max - min));
    }
    if (c.modele == "EXPONENTIEL") {
        if (dist < min) {
            return 1.0;
        }
        return Borne(std::pow(dist / min, -c100));
    }
    return 1.0;                        // AUCUN
}

// Ecrit des milliemes entiers avec trois chiffres apres le point, par exemple 0.125.
std::string Milliemes(long long v) {
    std::string reste = std::to_string(v % 1000);
    while (reste.size() < 3) {
        reste = "0" + reste;
    }
    return std::to_string(v / 1000) + "." + reste;
}

}  // namespace

int main() {
    int nbConfigurations = 0;
    std::cin >> nbConfigurations;
    std::vector<Configuration> configurations(static_cast<std::size_t>(nbConfigurations));
    for (Configuration &c : configurations) {
        std::cin >> c.modele >> c.minimum >> c.maximum >> c.chute;
    }
    int nbDistances = 0;
    std::cin >> nbDistances;
    std::vector<long long> distances(static_cast<std::size_t>(nbDistances));
    for (long long &d : distances) {
        std::cin >> d;
    }

    for (int i = 1; i <= nbConfigurations; ++i) {
        const Configuration &c = configurations[static_cast<std::size_t>(i - 1)];
        long long plusPetit = 0;
        long long plusGrand = 0;
        bool premier = true;
        for (long long distance : distances) {
            // Chaque gain est arrondi au millieme le plus proche, puis ecrit en entiers.
            const long long gain = std::llround(Gain(c, distance) * 1000.0);
            if (premier || gain < plusPetit) {
                plusPetit = gain;
            }
            if (premier || gain > plusGrand) {
                plusGrand = gain;
            }
            premier = false;
            std::cout << i << " " << distance << " " << Milliemes(gain) << "\n";
        }
        // L'ecart se calcule sur les gains arrondis.
        std::cout << i << " ECART " << Milliemes(plusGrand - plusPetit) << "\n";
    }
    return 0;
}
