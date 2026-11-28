#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    long long budget = 0;      // le budget d'une image, en microsecondes
    long long largeur = 1;     // la largeur d'une classe d'histogramme
    int n = 0;
    std::cin >> budget >> largeur >> n;
    if (n == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }
    if (largeur <= 0) {
        largeur = 1;           // garde-fou : une classe a toujours une largeur
    }

    std::vector<long long> temps(static_cast<std::size_t>(n));
    long long somme = 0;
    for (long long &t : temps) {
        std::cin >> t;
        somme += t;
    }

    std::vector<long long> tries = temps;
    std::sort(tries.begin(), tries.end());
    const long long maximum = tries.back();

    std::cout << "MOYENNE " << somme / n << "\n";
    std::cout << "MEDIANE " << tries[static_cast<std::size_t>((n - 1) / 2)] << "\n";
    std::cout << "MAX " << maximum << "\n";

    // Une image egale au budget n'est pas hors budget : seule une image plus longue l'est.
    long long horsBudget = 0;
    for (long long t : temps) {
        if (t > budget) {
            ++horsBudget;
        }
    }
    std::cout << "HORS_BUDGET " << horsBudget << "\n";
    std::cout << "POUR_MILLE " << horsBudget * 1000 / n << "\n";

    // L'histogramme : de la classe du plus petit temps a celle du maximum, vides comprises.
    const long long debut = tries.front() / largeur * largeur;
    std::vector<long long> compteurs(static_cast<std::size_t>((maximum - debut) / largeur + 1), 0);
    for (long long t : temps) {
        ++compteurs[static_cast<std::size_t>((t - debut) / largeur)];
    }
    for (std::size_t c = 0; c < compteurs.size(); ++c) {
        std::cout << "HISTO " << debut + static_cast<long long>(c) * largeur << " "
                  << compteurs[c] << "\n";
    }

    // La plus longue suite d'images hors budget consecutives ; a egalite, la premiere.
    int meilleure = 0;
    int meilleurDebut = 0;
    int courante = 0;
    for (int i = 0; i < n; ++i) {
        if (temps[static_cast<std::size_t>(i)] > budget) {
            ++courante;
            if (courante > meilleure) {
                meilleure = courante;
                meilleurDebut = i - courante + 2;      // numero de la premiere image, depuis 1
            }
        } else {
            courante = 0;
        }
    }
    if (meilleure == 0) {
        std::cout << "SERIE 0\n";
    } else {
        std::cout << "SERIE " << meilleure << " DEBUT " << meilleurDebut << "\n";
    }
    return 0;
}
