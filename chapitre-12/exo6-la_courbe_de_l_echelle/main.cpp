#include <iostream>
#include <string>

namespace {

const long long kPlancher = 64;      // aucune des deux dimensions ne descend sous 64 pixels

long long AvecPlancher(long long v) {
    return (v < kPlancher) ? kPlancher : v;
}

}  // namespace

int main() {
    std::string genre;
    long long premier = 0;
    long long hauteur = 0;
    std::cin >> genre >> premier >> hauteur;

    // Un casque recommande sa taille ; le simulateur, une moitie de fenetre par oeil.
    const long long largeur = (genre == "CASQUE") ? premier : premier / 2;
    std::cout << "RECOMMANDE " << largeur << " " << hauteur << "\n";

    long long fixe = 0;        // le cout fixe d'une image, en microsecondes
    long long parMillion = 0;  // le cout d'un million de pixels par oeil
    long long budget = 0;
    std::cin >> fixe >> parMillion >> budget;
    int nbEchelles = 0;
    std::cin >> nbEchelles;

    long long meilleure = -1;      // -1 : aucune
    for (int i = 0; i < nbEchelles; ++i) {
        long long s = 0;
        std::cin >> s;
        if (s < 20) {
            s = 20;
        } else if (s > 200) {
            s = 200;
        }
        const long long w = AvecPlancher(largeur * s / 100);
        const long long h = AvecPlancher(hauteur * s / 100);
        const long long pixels = w * h;
        // La division est tronquee a la fin du calcul.
        const long long gpu = fixe + parMillion * pixels / 1000000;
        const bool tient = (gpu <= budget);
        if (tient && s > meilleure) {
            meilleure = s;
        }
        std::cout << s << " " << w << " " << h << " " << pixels << " " << gpu << " "
                  << (tient ? "OK" : "TROP") << "\n";
    }

    if (meilleure < 0) {
        std::cout << "MEILLEURE AUCUNE\n";
    } else {
        std::cout << "MEILLEURE " << meilleure << "\n";
    }
    return 0;
}
