#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Poste {
    std::string nom;
    long long cout = 0;
};

}  // namespace

int main() {
    long long tout = 0;      // le temps de la carte, tous les postes allumes
    int nbPostes = 0;
    std::cin >> tout >> nbPostes;

    std::vector<Poste> postes;
    for (int i = 0; i < nbPostes; ++i) {
        Poste p;
        long long coupe = 0;      // le temps mesure quand on coupe ce poste seul
        std::cin >> p.nom >> coupe;
        p.cout = tout - coupe;    // negatif : couper ce poste fait perdre du temps
        postes.push_back(p);
    }

    // Du plus cher au moins cher ; a cout egal, l'ordre de l'entree est garde.
    std::stable_sort(postes.begin(), postes.end(),
                     [](const Poste &a, const Poste &b) { return a.cout > b.cout; });

    long long total = 0;
    for (std::size_t i = 0; i < postes.size(); ++i) {
        total += postes[i].cout;
        std::cout << i + 1 << " " << postes[i].nom << " " << postes[i].cout << "\n";
    }
    std::cout << "TOTAL " << total << "\n";
    std::cout << "RESTE " << tout - total << "\n";
    return 0;
}
