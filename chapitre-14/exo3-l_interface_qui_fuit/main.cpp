#include <iostream>

namespace {

long long Absolu(long long v) {
    return (v < 0) ? -v : v;
}

// Le pas d'un essai : la moitie de l'ecart, tronquee vers zero.
// Il n'est jamais nul si l'ecart ne l'est pas.
long long Pas(long long ecart) {
    long long pas = ecart / 2;
    if (pas == 0 && ecart != 0) {
        pas = (ecart > 0) ? 1 : -1;
    }
    return pas;
}

void AfficherLecture(const char *nom, long long essai) {
    if (essai < 0) {
        std::cout << nom << " JAMAIS\n";
    } else {
        std::cout << nom << " LU " << essai << "\n";
    }
}

}  // namespace

int main() {
    long long depart = 0;       // l'ecart de depart du compteur, en degres
    long long tolerance = 0;
    long long nbEssais = 0;
    std::cin >> depart >> tolerance >> nbEssais;

    long long lacetMonde = 0;
    long long lacetTete = 0;
    long long ecartMonde = depart;       // ancre au monde : A - lacet
    long long ecartTete = depart;        // ancre a la tete : toujours A
    long long luMonde = -1;
    long long luTete = -1;

    for (long long t = 0; t <= nbEssais; ++t) {
        if (t > 0) {
            // A chaque essai, le visiteur tourne la tete d'un pas tire de l'ecart qu'il voit.
            lacetMonde += Pas(ecartMonde);
            lacetTete += Pas(ecartTete);
            ecartMonde = depart - lacetMonde;
            ecartTete = depart;
        }
        // La lecture compte au premier essai qui passe, l'essai 0 compris.
        if (luMonde < 0 && Absolu(ecartMonde) <= tolerance) {
            luMonde = t;
        }
        if (luTete < 0 && Absolu(ecartTete) <= tolerance) {
            luTete = t;
        }
        std::cout << t << " " << lacetMonde << " " << ecartMonde << " " << lacetTete << " "
                  << ecartTete << "\n";
    }

    AfficherLecture("MONDE", luMonde);
    AfficherLecture("TETE", luTete);
    return 0;
}
