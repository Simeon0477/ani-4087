#include <algorithm>
#include <cmath>
#include <iostream>

namespace {

const char *Etat(long long x, long long demiLargeur) {
    const long long absolu = (x < 0) ? -x : x;
    return (absolu > demiLargeur) ? "DEHORS" : "DEDANS";
}

}  // namespace

int main() {
    long long borne = 0;           // B : la borne d'extrapolation, en millisecondes
    long long delai = 0;           // D : le delai de disparition, en millisecondes
    long long demiLargeur = 0;     // W : la demi-largeur de la salle, en millimetres
    std::cin >> borne >> delai >> demiLargeur;
    long long t1 = 0;
    long long x1 = 0;
    long long t2 = 0;
    long long x2 = 0;
    std::cin >> t1 >> x1 >> t2 >> x2;
    int nbInstants = 0;
    std::cin >> nbInstants;

    // La vitesse en millimetres par milliseconde, en nombre a virgule : 1,2 n'est pas entier.
    const double vitesse = static_cast<double>(x2 - x1) / static_cast<double>(t2 - t1);

    int dehorsSans = 0;
    int dehorsAvec = 0;
    for (int i = 0; i < nbInstants; ++i) {
        long long u = 0;
        std::cin >> u;
        const long long silence = u - t2;

        // Sans borne, la position glisse avec tout le silence.
        const long long sans = std::llround(static_cast<double>(x2) + vitesse * silence);
        const char *etatSans = Etat(sans, demiLargeur);
        if (etatSans[3] == 'O') {
            ++dehorsSans;
        }
        std::cout << u << " SANS " << sans << " " << etatSans << " AVEC ";

        if (silence > delai) {
            std::cout << "ABSENT\n";       // apres le delai, on ne dessine plus rien
        } else {
            // Avec la borne, le silence est borne avant de multiplier par la vitesse.
            const long long borne2 = std::min(silence, borne);
            const long long avec = std::llround(static_cast<double>(x2) + vitesse * borne2);
            const char *etatAvec = Etat(avec, demiLargeur);
            if (etatAvec[3] == 'O') {
                ++dehorsAvec;
            }
            std::cout << avec << " " << etatAvec << "\n";
        }
    }

    std::cout << "DEHORS SANS " << dehorsSans << " AVEC " << dehorsAvec << "\n";
    return 0;
}
