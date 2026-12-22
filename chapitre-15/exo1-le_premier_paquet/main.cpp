#include <iostream>
#include <string>

int main() {
    unsigned long long moi = 0;
    std::cin >> moi;
    int nbPaquets = 0;
    std::cin >> nbPaquets;

    int recus = 0;
    int soi = 0;
    int invalides = 0;

    for (int i = 1; i <= nbPaquets; ++i) {
        int n = 0;
        std::cin >> n;
        unsigned long long octets[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
        for (int j = 0; j < n; ++j) {
            std::string texte;
            std::cin >> texte;
            if (j < 8) {
                octets[j] = std::stoull(texte, nullptr, 16);
            }
        }

        // Un paquet valide fait exactement 8 octets.
        if (n != 8) {
            std::cout << i << " INVALIDE\n";
            ++invalides;
            continue;
        }

        // Le bit de poids fort d'abord : le premier octet de chaque groupe
        // est le plus significatif.
        unsigned long long identifiant = 0;
        unsigned long long compteur = 0;
        for (int j = 0; j < 4; ++j) {
            identifiant = identifiant * 256 + octets[j];
            compteur = compteur * 256 + octets[j + 4];
        }

        if (identifiant == moi) {
            std::cout << i << " SOI\n";
            ++soi;
        } else {
            std::cout << i << " " << identifiant << " " << compteur << "\n";
            ++recus;
        }
    }

    std::cout << "RECUS " << recus << " SOI " << soi << " INVALIDES " << invalides << "\n";
    return 0;
}
