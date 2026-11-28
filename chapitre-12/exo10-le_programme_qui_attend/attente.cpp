#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace {

// La mediane : la valeur a la place (n - 1) / 2 de la colonne triee, en comptant depuis 0.
long long Mediane(std::vector<long long> colonne) {
    if (colonne.empty()) {
        return 0;
    }
    std::sort(colonne.begin(), colonne.end());
    return colonne[(colonne.size() - 1) / 2];
}

}  // namespace

int main() {
    long long budget = 0;      // le budget d'une image, en microsecondes
    int nbSeries = 0;
    std::cin >> budget >> nbSeries;
    if (nbSeries == 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (int s = 0; s < nbSeries; ++s) {
        std::string nom;
        int n = 0;
        std::cin >> nom >> n;
        std::vector<long long> carte;
        std::vector<long long> processeur;
        std::vector<long long> intervalle;
        for (int i = 0; i < n; ++i) {
            long long g = 0;
            long long c = 0;
            long long inter = 0;
            std::cin >> g >> c >> inter;
            carte.push_back(g);
            processeur.push_back(c);
            intervalle.push_back(inter);
        }
        const long long g = Mediane(carte);
        const long long c = Mediane(processeur);
        const long long inter = Mediane(intervalle);
        const long long cadence = (inter > 0) ? 1000000 / inter : 0;

        // Un temps est grand quand deux fois sa mediane depasse le budget.
        const bool carteGrande = (2 * g > budget);
        const bool processeurGrand = (2 * c > budget);
        const char *verdict = "DANS_LE_BUDGET";
        if (carteGrande && processeurGrand) {
            verdict = "LES_DEUX";
        } else if (carteGrande) {
            verdict = "CARTE";
        } else if (processeurGrand) {
            verdict = "PROCESSEUR";
        } else if (inter > budget) {
            verdict = "ATTENTE";       // deux temps faibles et une cadence basse : il attend
        }
        std::cout << nom << " GPU " << g << " CPU " << c << " INTERVALLE " << inter
                  << " CADENCE " << cadence << " " << verdict << "\n";
    }
    return 0;
}
