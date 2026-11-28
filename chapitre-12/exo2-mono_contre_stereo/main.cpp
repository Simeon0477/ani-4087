#include <iostream>
#include <string>
#include <vector>

int main() {
    int nbTaches = 0;
    std::cin >> nbTaches;

    long long mono = 0;        // une image pour un seul oeil
    long long stereo = 0;      // chaque tache V compte deux fois, chaque tache U une seule
    std::vector<std::string> doublent;

    for (int i = 0; i < nbTaches; ++i) {
        std::string nom;
        long long cout = 0;
        char point = 'U';
        std::cin >> nom >> cout >> point;
        mono += cout;
        if (point == 'V') {
            stereo += 2 * cout;
            doublent.push_back(nom);
        } else {
            stereo += cout;
        }
    }

    // La stereo naive met toute la trame dans la boucle des yeux : elle double tout.
    const long long naif = 2 * mono;

    std::cout << "MONO " << mono << "\n";
    std::cout << "STEREO " << stereo << "\n";
    if (mono == 0) {
        std::cout << "RAPPORT AUCUN\n";
    } else {
        // Le produit est fait sur 128 bits : le resultat, tronque, reste petit.
        const __int128 produit = static_cast<__int128>(stereo) * 100;
        const long long rapport = static_cast<long long>(produit / mono);
        std::cout << "RAPPORT " << rapport << "\n";
    }
    std::cout << "NAIF " << naif << "\n";
    std::cout << "ECONOMIE " << naif - stereo << "\n";
    std::cout << "DOUBLENT";
    if (doublent.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string &nom : doublent) {
            std::cout << " " << nom;
        }
    }
    std::cout << "\n";
    return 0;
}
