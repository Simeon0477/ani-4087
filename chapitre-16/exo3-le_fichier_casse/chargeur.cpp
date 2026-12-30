#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::vector<std::string> Mots(const std::string &ligne) {
    std::istringstream in(ligne);
    std::vector<std::string> mots;
    std::string mot;
    while (in >> mot) {
        mots.push_back(mot);
    }
    return mots;
}

// Un entier positif : des chiffres seulement, et une valeur au moins egale a 1.
bool EntierPositif(const std::string &texte, long long &valeur) {
    if (texte.empty() || texte.size() > 17) {
        return false;
    }
    for (char c : texte) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    valeur = std::stoll(texte);
    return valeur > 0;
}

// Un nombre a virgule lisible en entier, et fini.
bool Nombre(const std::string &texte, double &valeur) {
    char *fin = nullptr;
    valeur = std::strtod(texte.c_str(), &fin);
    if (fin == texte.c_str() || *fin != '\0') {
        return false;
    }
    return std::isfinite(valeur);
}

void Refuser(const char *raison) {
    std::cout << raison << "\n";
    std::cout << "LIEU_PRECEDENT_GARDE\n";
}

void Ignorer(int k, const char *raison, int &ignores) {
    std::cout << k << " IGNOREE " << raison << "\n";
    ++ignores;
}

}  // namespace

int main() {
    std::string ligne;
    long long prochain = 0;
    if (!std::getline(std::cin, ligne)) {
        Refuser("REFUS ENTETE");
        return 0;
    }
    const std::vector<std::string> entete = Mots(ligne);
    if (entete.size() != 4 || entete[0] != "lieu" || !EntierPositif(entete[3], prochain)) {
        Refuser("REFUS ENTETE");
        return 0;
    }
    if (entete[2] != "1") {
        Refuser("REFUS VERSION");
        return 0;
    }

    std::set<long long> charges;         // seuls les elements CHARGES reservent leur identifiant
    int ignores = 0;
    int corriges = 0;
    long long plusGrand = 0;

    for (int k = 2; std::getline(std::cin, ligne); ++k) {
        const std::vector<std::string> mots = Mots(ligne);
        long long id = 0;
        double v[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        bool lisible = mots.size() == 13 && mots[0] == "element" && EntierPositif(mots[1], id);
        for (std::size_t j = 0; lisible && j < 10; ++j) {
            lisible = Nombre(mots[j + 3], v[j]);
        }
        if (!lisible) {
            Ignorer(k, "TRONQUEE", ignores);
            continue;
        }
        if (mots[2] != "cube" && mots[2] != "plan" && mots[2] != "sphere") {
            Ignorer(k, "FORME", ignores);
            continue;
        }
        if (charges.count(id) > 0) {
            Ignorer(k, "DOUBLON", ignores);
            continue;
        }
        if (v[7] <= 0.0 || v[8] <= 0.0 || v[9] <= 0.0) {
            Ignorer(k, "TAILLE", ignores);
            continue;
        }
        const double longueur = std::sqrt(v[3] * v[3] + v[4] * v[4] + v[5] * v[5] + v[6] * v[6]);
        if (longueur < 0.000001) {
            Ignorer(k, "ORIENTATION", ignores);
            continue;
        }

        charges.insert(id);
        if (id > plusGrand) {
            plusGrand = id;
        }
        if (std::fabs(longueur - 1.0) > 0.001) {
            std::cout << k << " CORRIGEE" << std::fixed << std::setprecision(4);
            for (int j = 3; j < 7; ++j) {
                std::cout << " " << v[j] / longueur;
            }
            std::cout << "\n";
            ++corriges;
        } else {
            std::cout << k << " OK\n";
        }
    }

    // Un compteur trop petit dans l'en-tete ne doit pas faire reutiliser un identifiant.
    if (plusGrand + 1 > prochain) {
        prochain = plusGrand + 1;
    }
    std::cout << "CHARGES " << charges.size() << " IGNORES " << ignores << " CORRIGES "
              << corriges << "\n";
    std::cout << "PROCHAIN " << prochain << "\n";
    return 0;
}
