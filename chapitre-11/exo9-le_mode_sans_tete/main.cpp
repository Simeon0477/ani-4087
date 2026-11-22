#include <iostream>
#include <string>
#include <vector>

int main() {
    long long hz = 0;
    std::cin >> hz;

    std::string mode;
    std::cin >> mode;
    long long pose[5] = { 0, 0, 0, 1700, 0 };      // la pose de depart : lacet 0, tangage 0, position 0 1700 0
    if (mode == "FIXE") {
        for (long long &p : pose) {
            std::cin >> p;
        }
    }

    int nbImages = 0;
    std::cin >> nbImages;

    std::vector<long long> horlogeA(static_cast<std::size_t>(nbImages), 0);
    std::vector<long long> horlogeB(static_cast<std::size_t>(nbImages), 0);
    for (long long &v : horlogeA) {
        std::cin >> v;
    }
    for (long long &v : horlogeB) {
        std::cin >> v;
    }

    // La periode, en nanosecondes entieres, arrondie a l'entier inferieur ; 72 si hz vaut 1 ou moins.
    const long long cadence = (hz <= 1) ? 72 : hz;
    const long long periode = 1000000000LL / cadence;

    std::cout << "PERIODE " << periode << "\n";
    std::cout << "POSE " << pose[0] << " " << pose[1] << " " << pose[2] << " " << pose[3] << " " << pose[4] << "\n";

    int premierBrut = 0;        // 0 = aucune difference
    int premierRelatif = 0;

    for (int t = 1; t <= nbImages; ++t) {
        const std::size_t i = static_cast<std::size_t>(t - 1);
        const long long predA = horlogeA[i] + periode;                 // l'instant predit : horloge + periode
        const long long predB = horlogeB[i] + periode;
        const long long brut = predB - predA;
        const long long relatif = (predB - (horlogeB[0] + periode)) - (predA - (horlogeA[0] + periode));
        const long long scripte = static_cast<long long>(t) * periode; // le meme dans les deux executions

        if (brut != 0 && premierBrut == 0) {
            premierBrut = t;
        }
        if (relatif != 0 && premierRelatif == 0) {
            premierRelatif = t;
        }
        std::cout << t << " BRUT " << brut << " RELATIF " << relatif << " SCRIPTE " << scripte << "\n";
    }

    if (premierBrut == 0) {
        std::cout << "BRUT IDENTIQUE\n";
    } else {
        std::cout << "BRUT DIFFERENT " << premierBrut << "\n";
    }
    if (premierRelatif == 0) {
        std::cout << "RELATIF IDENTIQUE\n";
    } else {
        std::cout << "RELATIF DIFFERENT " << premierRelatif << "\n";
    }
    return 0;
}
