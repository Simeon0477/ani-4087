#include <algorithm>
#include <iostream>
#include <vector>

namespace {

// La mediane : la valeur a la place (N - 1) / 2 de la colonne triee, en comptant depuis 0.
long long Mediane(std::vector<long long> colonne) {
    std::sort(colonne.begin(), colonne.end());
    return colonne[(colonne.size() - 1) / 2];
}

}  // namespace

int main() {
    int nbImages = 0;
    std::cin >> nbImages;
    if (nbImages == 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    const char *noms[5] = { "GPU", "CPU", "ORDRES", "ELIMINES", "LOTS" };
    std::vector<long long> colonnes[5];
    for (int i = 0; i < nbImages; ++i) {
        for (std::vector<long long> &colonne : colonnes) {
            long long valeur = 0;
            std::cin >> valeur;
            colonne.push_back(valeur);
        }
    }

    long long medianes[5] = { 0, 0, 0, 0, 0 };
    for (int c = 0; c < 5; ++c) {
        // Chaque compteur se traite a part : on trie sa colonne seule.
        medianes[c] = Mediane(colonnes[c]);
        const long long maximum = *std::max_element(colonnes[c].begin(), colonnes[c].end());
        std::cout << noms[c] << " MEDIANE " << medianes[c] << " MAX " << maximum << "\n";
    }

    // On compare les medianes des deux temps, pas leurs maximums.
    if (medianes[0] > medianes[1]) {
        std::cout << "LIMITE CARTE\n";
    } else if (medianes[0] < medianes[1]) {
        std::cout << "LIMITE PROCESSEUR\n";
    } else {
        std::cout << "LIMITE EGALITE\n";
    }
    return 0;
}
