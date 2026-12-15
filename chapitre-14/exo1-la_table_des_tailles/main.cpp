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
    // La densite du casque, en pixels par degre, sans arrondi : L / C n'est pas entier.
    const double densite = static_cast<double>(pixels) / static_cast<double>(champ);

    int nbLettres = 0;
    std::cin >> nbLettres;
    int lisibles = 0;
    std::cout << std::fixed << std::setprecision(1);

    for (int i = 0; i < nbLettres; ++i) {
        long long hauteur = 0;
        long long distance = 0;
        std::cin >> hauteur >> distance;
        const double h = static_cast<double>(hauteur);
        const double d = static_cast<double>(distance);

        // L'angle couvert par la lettre, converti en degres avant de multiplier par la densite.
        const double angle = EnDegres(2.0 * std::atan(h / (2.0 * d)));
        const double p = angle * densite;

        // Le verdict se juge sur la valeur non arrondie.
        const char *verdict = "LISIBLE";
        if (p < 12.0) {
            verdict = "ILLISIBLE";
        } else if (p < 20.0) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }

        // La hauteur minimale couvre exactement 20 pixels ; on l'arrondit vers le haut.
        const double angleMinimal = 20.0 / densite;
        const double minimale = 2.0 * d * std::tan(EnRadians(angleMinimal) / 2.0);
        const long long m = static_cast<long long>(std::ceil(minimale));

        std::cout << hauteur << " " << distance << " " << p << " " << verdict << " " << m << "\n";
    }

    std::cout << "LISIBLES " << lisibles << " SUR " << nbLettres << "\n";
    return 0;
}
