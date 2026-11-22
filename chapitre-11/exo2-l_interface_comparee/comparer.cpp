#include <iostream>
#include <set>
#include <string>
#include <vector>

namespace {

// Lit une liste : son nombre de noms, puis les noms (separes par des espaces ou des sauts de ligne).
std::vector<std::string> LireListe() {
    int n = 0;
    std::cin >> n;
    std::vector<std::string> noms;
    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::cin >> nom;
        noms.push_back(nom);
    }
    return noms;
}

} // namespace

int main() {
    const std::vector<std::string> a = LireListe();   // le backend du vrai casque
    const std::vector<std::string> b = LireListe();   // le simulateur

    const std::set<std::string> ensembleA(a.begin(), a.end());
    const std::set<std::string> ensembleB(b.begin(), b.end());

    int communs = 0;
    for (const std::string &nom : ensembleA) {
        if (ensembleB.count(nom) > 0) {
            ++communs;
        }
    }
    std::cout << "DEUX " << communs << "\n";

    int seulA = 0;
    std::set<std::string> dejaA;
    for (const std::string &nom : a) {
        if (ensembleB.count(nom) == 0 && dejaA.insert(nom).second) {
            std::cout << "SEUL_A " << nom << "\n";
            ++seulA;
        }
    }
    int seulB = 0;
    std::set<std::string> dejaB;
    for (const std::string &nom : b) {
        if (ensembleA.count(nom) == 0 && dejaB.insert(nom).second) {
            std::cout << "SEUL_B " << nom << "\n";
            ++seulB;
        }
    }

    // d : noms presents dans une seule liste ; u : noms differents des deux listes reunies.
    const int differentes = seulA + seulB;
    const int reunis = static_cast<int>(ensembleA.size() + ensembleB.size()) - communs;
    std::cout << "DIFFERENTES " << differentes << " SUR " << reunis << "\n";
    return 0;
}
