#include <iostream>
#include <string>

namespace {

void RetirerRetourChariot(std::string &s) {
    if (!s.empty() && s.back() == '\r') {
        s.pop_back();
    }
}

} // namespace

int main() {
    int nbMachines = 0;
    std::cin >> nbMachines;
    std::string reste;
    std::getline(std::cin, reste);

    for (int i = 1; i <= nbMachines; ++i) {
        std::string registre;                    // la valeur lue dans le registre : le chemin du manifeste
        std::getline(std::cin, registre);
        RetirerRetourChariot(registre);

        std::string ligneL;
        std::getline(std::cin, ligneL);
        const int nbLignes = std::stoi(ligneL);

        std::string manifeste;
        for (int j = 0; j < nbLignes; ++j) {
            std::string ligne;
            std::getline(std::cin, ligne);
            RetirerRetourChariot(ligne);
            manifeste += ligne + "\n";           // chaque ligne est suivie d'un saut de ligne
        }

        if (registre == "-") {
            std::cout << i << " REGISTRE AUCUN\n";
            continue;
        }
        std::cout << i << " MANIFESTE " << registre << "\n";

        if (nbLignes == -1) {
            std::cout << i << " ECHEC ILLISIBLE\n";
            continue;
        }

        // Le scan de texte : on cherche la cle avec ses guillemets, pas un vrai lecteur JSON.
        const std::string cle = "\"library_path\"";
        const std::size_t posCle = manifeste.find(cle);
        if (posCle == std::string::npos) {
            std::cout << i << " ECHEC CLE\n";
            continue;
        }
        const std::size_t posDeuxPoints = manifeste.find(':', posCle + cle.size());
        if (posDeuxPoints == std::string::npos) {
            std::cout << i << " ECHEC DEUX_POINTS\n";
            continue;
        }
        const std::size_t ouvrant = manifeste.find('"', posDeuxPoints + 1);
        const std::size_t fermant = (ouvrant == std::string::npos) ? std::string::npos
                                                                   : manifeste.find('"', ouvrant + 1);
        if (ouvrant == std::string::npos || fermant == std::string::npos) {
            std::cout << i << " ECHEC GUILLEMET\n";
            continue;
        }

        // La valeur : on saute un antislash quand le signe suivant est aussi un antislash.
        const std::string brut = manifeste.substr(ouvrant + 1, fermant - ouvrant - 1);
        std::string valeur;
        for (std::size_t k = 0; k < brut.size(); ++k) {
            if (brut[k] == '\\' && k + 1 < brut.size() && brut[k + 1] == '\\') {
                continue;
            }
            valeur += brut[k];
        }
        if (valeur.empty()) {
            std::cout << i << " ECHEC VIDE\n";
            continue;
        }
        std::cout << i << " VALEUR " << valeur << "\n";

        const bool absolu = (valeur.size() >= 2 && valeur[1] == ':') || valeur[0] == '\\' || valeur[0] == '/';
        if (absolu) {
            std::cout << i << " ABSOLU\n";
            std::cout << i << " CHARGE " << valeur << "\n";
        } else {
            const std::size_t dernier = registre.find_last_of("\\/");
            const std::string dossier = registre.substr(0, dernier + 1);   // jusqu'au dernier separateur, compris
            std::cout << i << " RELATIF\n";
            std::cout << i << " CHARGE " << dossier << valeur << "\n";
        }
    }
    return 0;
}
