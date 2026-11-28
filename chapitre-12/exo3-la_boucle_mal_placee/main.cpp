#include <iostream>
#include <string>

int main() {
    long long vitesse = 0;     // millimetres par seconde, peut etre negative
    long long pas = 0;         // millisecondes
    long long nbImages = 0;
    std::cin >> vitesse >> pas >> nbImages;
    int nbBoucles = 0;
    std::cin >> nbBoucles;

    // Une vitesse en mm/s fois des ms donne des micrometres : toutes les positions en sont.
    const long long attendue = nbImages * vitesse * pas;
    std::cout << "ATTENDUE " << attendue << "\n";

    int fausses = 0;
    for (int i = 1; i <= nbBoucles; ++i) {
        long long yeux = 1;
        std::string place;
        long long diviseur = 1;
        std::cin >> yeux >> place >> diviseur;

        // DEHORS : une mise a jour par image. DEDANS : une par oeil.
        const long long maj = (place == "DEDANS") ? yeux : 1;
        // La division se fait a la fin, sur le produit entier, tronquee vers zero.
        const long long position = nbImages * maj * vitesse * pas / diviseur;

        const char *verdict = "JUSTE";
        if (maj > diviseur) {
            verdict = "TROP_VITE";
        } else if (maj < diviseur) {
            verdict = "TROP_LENT";
        }
        if (maj != diviseur) {
            ++fausses;
        }
        std::cout << i << " MAJ " << maj << " POSITION " << position << " " << verdict << "\n";
    }
    std::cout << "FAUSSES " << fausses << "\n";
    return 0;
}
