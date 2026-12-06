#include <iostream>

namespace {

long long Absolu(long long v) {
    return (v < 0) ? -v : v;
}

}  // namespace

int main() {
    long long vitesse = 0;
    long long borne = 0;
    long long remplacement = 0;
    std::cin >> vitesse >> borne >> remplacement;
    long long depart = 0;
    int nbImages = 0;
    std::cin >> depart >> nbImages;
    if (nbImages == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    long long precedent = depart;      // le premier pas se calcule depuis t0
    long long distanceSans = 0;
    long long distanceAvec = 0;
    long long sautSans = 0;
    long long sautAvec = 0;
    int imageSans = 0;
    int imageAvec = 0;
    int remplaces = 0;

    for (int i = 1; i <= nbImages; ++i) {
        long long instant = 0;
        long long pousse = 0;
        std::cin >> instant >> pousse;
        const long long pas = instant - precedent;
        precedent = instant;

        // Avec la borne, un pas negatif ou plus grand que B est remplace par D.
        long long pasBorne = pas;
        if (pas < 0 || pas > borne) {
            pasBorne = remplacement;
            ++remplaces;
        }

        // Une vitesse en mm/s fois des ms donne des micrometres.
        const long long deplacementSans = vitesse * pas * pousse;
        const long long deplacementAvec = vitesse * pasBorne * pousse;
        distanceSans += deplacementSans;
        distanceAvec += deplacementAvec;

        // Le plus grand saut se compare en valeur absolue ; la premiere image l'emporte.
        if (Absolu(deplacementSans) > sautSans) {
            sautSans = Absolu(deplacementSans);
            imageSans = i;
        }
        if (Absolu(deplacementAvec) > sautAvec) {
            sautAvec = Absolu(deplacementAvec);
            imageAvec = i;
        }
    }

    std::cout << "SANS_BORNE DISTANCE " << distanceSans << " SAUT " << sautSans << " IMAGE ";
    if (imageSans == 0) {
        std::cout << "AUCUNE\n";
    } else {
        std::cout << imageSans << "\n";
    }
    std::cout << "AVEC_BORNE DISTANCE " << distanceAvec << " SAUT " << sautAvec << " IMAGE ";
    if (imageAvec == 0) {
        std::cout << "AUCUNE\n";
    } else {
        std::cout << imageAvec << "\n";
    }
    std::cout << "REMPLACES " << remplaces << "\n";
    return 0;
}
