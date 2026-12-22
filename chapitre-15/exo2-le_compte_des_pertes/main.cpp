#include <algorithm>
#include <iostream>
#include <set>
#include <vector>

int main() {
    long long intervalle = 0;
    long long borne = 0;
    std::cin >> intervalle >> borne;
    int n = 0;
    std::cin >> n;

    std::set<long long> differents;
    for (int i = 0; i < n; ++i) {
        long long numero = 0;
        std::cin >> numero;
        differents.insert(numero);
    }

    const long long recus = static_cast<long long>(differents.size());
    const long long doublons = n - recus;
    long long attendus = 0;
    long long perdus = 0;
    long long rafale = 0;
    long long taux100 = 0;      // le taux en centiemes de pour cent

    if (n > 0) {
        attendus = *differents.rbegin() - *differents.begin() + 1;
        perdus = attendus - recus;
        // Le taux en entiers, arrondi au centieme, une moitie vers le haut.
        taux100 = (perdus * 20000 + attendus) / (2 * attendus);
        // La plus longue suite de numeros absents : le plus grand ecart entre deux recus voisins.
        long long precedent = *differents.begin();
        for (long long numero : differents) {
            rafale = std::max(rafale, numero - precedent - 1);
            precedent = numero;
        }
    }
    const long long silence = (n > 0) ? (rafale + 1) * intervalle : 0;

    std::string reste = std::to_string(taux100 % 100);
    if (reste.size() < 2) {
        reste = "0" + reste;
    }
    std::cout << "RECUS " << recus << "\n";
    std::cout << "DOUBLONS " << doublons << "\n";
    std::cout << "ATTENDUS " << attendus << "\n";
    std::cout << "PERDUS " << perdus << "\n";
    std::cout << "TAUX " << taux100 / 100 << "." << reste << "\n";
    std::cout << "RAFALE " << rafale << "\n";
    std::cout << "SILENCE " << silence << "\n";
    std::cout << "VERDICT " << (silence > borne ? "FIGE" : "FLUIDE") << "\n";
    return 0;
}
