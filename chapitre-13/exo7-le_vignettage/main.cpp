#include <iostream>

namespace {

// Le nombre d'images pour parcourir toute la fermeture a un pas donne, arrondi au superieur.
long long ImagesPour(long long fermeture, long long pas) {
    return (fermeture + pas - 1) / pas;
}

}  // namespace

int main() {
    long long vmax = 0;
    long long fermetureMax = 0;
    long long gain = 0;
    long long perte = 0;
    long long hz = 0;
    int nbImages = 0;
    std::cin >> vmax >> fermetureMax >> gain >> perte >> hz >> nbImages;

    long long fermeture = 0;      // la fermeture courante, en milliemes du champ masque
    long long maximum = 0;
    int assombries = 0;

    for (int i = 1; i <= nbImages; ++i) {
        long long vitesse = 0;
        std::cin >> vitesse;
        if (vitesse > vmax) {
            vitesse = vmax;
        }
        const long long cible = fermetureMax * vitesse / vmax;

        // La fermeture ne saute jamais d'un coup a la cible : elle gagne ou perd un pas par image.
        if (cible > fermeture) {
            fermeture = fermeture + gain;
            if (fermeture > cible) {
                fermeture = cible;
            }
        } else if (cible < fermeture) {
            fermeture = fermeture - perte;
            if (fermeture < cible) {
                fermeture = cible;
            }
        }

        if (fermeture > maximum) {
            maximum = fermeture;
        }
        if (fermeture > 0) {
            ++assombries;
        }
        std::cout << i << " " << cible << " " << fermeture << "\n";
    }

    const long long imagesFermeture = ImagesPour(fermetureMax, gain);
    const long long imagesOuverture = ImagesPour(fermetureMax, perte);
    std::cout << "FERMETURE " << imagesFermeture << " IMAGES " << imagesFermeture * 1000 / hz
              << " MS\n";
    std::cout << "OUVERTURE " << imagesOuverture << " IMAGES " << imagesOuverture * 1000 / hz
              << " MS\n";
    std::cout << "MAX " << maximum << " IMAGES_ASSOMBRIES " << assombries << "\n";
    return 0;
}
