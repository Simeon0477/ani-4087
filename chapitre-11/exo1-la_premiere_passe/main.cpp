#include <iostream>
#include <string>
#include <vector>

namespace {

bool SigneDeNom(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

bool LettreChiffreOuSouligne(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_';
}

// Ote les espaces et les tabulations du debut.
std::string SansDebut(const std::string &s) {
    std::size_t i = 0;
    while (i < s.size() && (s[i] == ' ' || s[i] == '\t')) {
        ++i;
    }
    return s.substr(i);
}

} // namespace

int main() {
    int n = 0;
    std::cin >> n;
    std::string reste;
    std::getline(std::cin, reste);                 // fin de la ligne qui porte N

    std::vector<std::string> lignes;
    for (int i = 0; i < n; ++i) {
        std::string ligne;
        std::getline(std::cin, ligne);
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        lignes.push_back(ligne);
    }

    // L'en-tete : le bloc du haut dont les lignes commencent par //. Une ligne vide l'arrete.
    int entete = 0;
    while (entete < n) {
        const std::string t = SansDebut(lignes[static_cast<std::size_t>(entete)]);
        if (t.size() >= 2 && t[0] == '/' && t[1] == '/') {
            ++entete;
        } else {
            break;
        }
    }

    // Les variables annoncees, cherchees dans l'en-tete seulement.
    std::vector<std::string> variables;
    for (int i = 0; i < entete; ++i) {
        const std::string &l = lignes[static_cast<std::size_t>(i)];
        for (std::size_t p = 0; p + 3 <= l.size(); ++p) {
            if (l.compare(p, 3, "NK_") != 0) {
                continue;
            }
            if (p > 0 && LettreChiffreOuSouligne(l[p - 1])) {
                continue;                              // le signe d'avant ne doit pas faire partie d'un mot
            }
            std::size_t q = p + 3;
            while (q < l.size() && SigneDeNom(l[q])) {
                ++q;
            }
            if (q == p + 3 || q >= l.size() || l[q] != '=') {
                continue;                              // un nom cite, pas une variable annoncee
            }
            const std::string nom = l.substr(p, q - p);
            bool dejaVu = false;
            for (const std::string &v : variables) {
                if (v == nom) {
                    dejaVu = true;
                }
            }
            if (!dejaVu) {
                variables.push_back(nom);
            }
        }
    }

    std::cout << "ENTETE " << entete << "\n";
    std::cout << "IGNOREES " << (n - entete) << "\n";
    if (variables.empty()) {
        std::cout << "VARIABLE AUCUNE\n";
    } else {
        for (const std::string &v : variables) {
            std::cout << "VARIABLE " << v << "\n";
        }
    }
    std::cout << "PART " << (n == 0 ? 0 : 100 * entete / n) << "\n";
    return 0;
}
