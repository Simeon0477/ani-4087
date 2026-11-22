#include <iostream>
#include <string>
#include <vector>

namespace {

// Ce que le code fait d'un reglage, tous endroits confondus.
struct Reglage {
    std::string nom;
    bool ecrit = false;     // ECRIT : le code de l'application le pose
    bool env = false;       // ENV : la fonction des variables d'environnement le pose
    bool lit = false;       // LIT : un backend ou l'application s'en sert
    bool getenv = false;    // GETENV : un fichier lit lui-meme la variable, sans passer par le champ
};

std::string Classer(const Reglage &r) {
    if (r.getenv) {
        return "CACHE";             // un GETENV l'emporte sur tout
    }
    if (!r.lit) {
        return "FANTOME";           // personne ne le lit
    }
    if (!r.ecrit && !r.env) {
        return "CONSTANTE";         // DECLARE n'est pas une ecriture
    }
    return "MENU";
}

} // namespace

int main() {
    int nbLignes = 0;
    std::cin >> nbLignes;

    std::vector<Reglage> reglages;       // dans l'ordre de la premiere apparition
    for (int i = 0; i < nbLignes; ++i) {
        std::string nom;
        std::string action;
        std::cin >> nom >> action;

        std::size_t index = reglages.size();
        for (std::size_t j = 0; j < reglages.size(); ++j) {
            if (reglages[j].nom == nom) {
                index = j;
            }
        }
        if (index == reglages.size()) {
            Reglage r;
            r.nom = nom;
            reglages.push_back(r);
        }
        Reglage &r = reglages[index];
        if (action == "ECRIT") {
            r.ecrit = true;
        } else if (action == "ENV") {
            r.env = true;
        } else if (action == "LIT") {
            r.lit = true;
        } else if (action == "GETENV") {
            r.getenv = true;
        }                                // DECLARE : le champ existe, rien d'autre a retenir
    }

    int menus = 0;
    for (const Reglage &r : reglages) {
        const std::string classe = Classer(r);
        if (classe == "MENU") {
            ++menus;
        }
        std::cout << r.nom << " " << classe << "\n";
    }
    std::cout << "MENU " << menus << " SUR " << reglages.size() << "\n";
    return 0;
}
