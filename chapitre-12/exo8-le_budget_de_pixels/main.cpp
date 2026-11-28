#include <iostream>
#include <string>
#include <vector>

int main() {
    int nbConfigurations = 0;
    std::cin >> nbConfigurations;
    if (nbConfigurations == 0) {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    std::vector<std::string> noms;
    std::vector<long long> debits;
    for (int i = 0; i < nbConfigurations; ++i) {
        std::string nom;
        long long w = 0;
        long long h = 0;
        long long images = 0;      // une image par oeil a chaque rafraichissement
        long long frequence = 0;
        std::cin >> nom >> w >> h >> images >> frequence;
        noms.push_back(nom);
        debits.push_back(w * h * images * frequence);      // pixels par seconde, sur 64 bits
    }

    for (std::size_t i = 0; i < noms.size(); ++i) {
        std::cout << noms[i] << " DEBIT " << debits[i] << "\n";
    }
    std::size_t gourmand = 0;
    for (std::size_t i = 0; i < noms.size(); ++i) {
        // Le rapport est compare au debit de la PREMIERE configuration, tronque.
        const __int128 produit = static_cast<__int128>(debits[i]) * 100;
        std::cout << "RAPPORT " << noms[i] << " " << static_cast<long long>(produit / debits[0])
                  << "\n";
        if (debits[i] > debits[gourmand]) {
            gourmand = i;         // a egalite, on garde la premiere rencontree
        }
    }
    std::cout << "PLUS_GOURMAND " << noms[gourmand] << "\n";
    return 0;
}
