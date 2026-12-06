#include <iostream>

namespace {

long long Absolu(long long v) {
    return (v < 0) ? -v : v;
}

}  // namespace

int main() {
    long long seuil = 0;
    long long cran = 0;
    std::cin >> seuil >> cran;
    int nbImages = 0;
    std::cin >> nbImages;
    if (nbImages == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    bool arme = false;          // au depart, le manche n'est pas arme
    long long cumul = 0;
    int crans = 0;
    int sansArmement = 0;

    for (int i = 1; i <= nbImages; ++i) {
        long long axe = 0;
        std::cin >> axe;

        long long pivot = 0;
        if (!arme && Absolu(axe) > seuil) {
            pivot = (axe > 0) ? cran : -cran;
            arme = true;
        } else if (arme && 2 * Absolu(axe) < seuil) {
            arme = false;       // il faut relacher sous la moitie du seuil pour recommencer
        }

        if (Absolu(axe) > seuil) {
            ++sansArmement;     // les crans qu'aurait donnes un programme sans armement
        }
        if (pivot != 0) {
            ++crans;
        }
        cumul += pivot;
        // En C++, % d'un nombre negatif est negatif : on ajoute 360 avant de reprendre le reste.
        const long long lacet = ((cumul % 360) + 360) % 360;
        std::cout << i << " " << pivot << " " << lacet << "\n";
    }

    std::cout << "CRANS " << crans << " SANS_ARMEMENT " << sansArmement << "\n";
    return 0;
}
