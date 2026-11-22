#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

bool LettreChiffreOuSouligne(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_';
}

// Le nom est-il ecrit tel quel dans le texte, entier (ni lettre, ni chiffre, ni _ de part et d'autre) ?
bool ContientNom(const std::string &texte, const std::string &nom) {
    if (nom.empty()) {
        return false;
    }
    std::size_t p = texte.find(nom);
    while (p != std::string::npos) {
        const bool avantOk = (p == 0) || !LettreChiffreOuSouligne(texte[p - 1]);
        const std::size_t apres = p + nom.size();
        const bool apresOk = (apres >= texte.size()) || !LettreChiffreOuSouligne(texte[apres]);
        if (avantOk && apresOk) {
            return true;
        }
        p = texte.find(nom, p + 1);
    }
    return false;
}

bool ContientUnDes(const std::string &texte, const std::vector<std::string> &noms) {
    for (const std::string &nom : noms) {
        if (ContientNom(texte, nom)) {
            return true;
        }
    }
    return false;
}

std::vector<std::string> LireNoms(const std::string &ligne) {
    std::istringstream in(ligne);
    std::string etiquette;
    int k = 0;
    in >> etiquette >> k;
    std::vector<std::string> noms;
    for (int i = 0; i < k; ++i) {
        std::string nom;
        in >> nom;
        noms.push_back(nom);
    }
    return noms;
}

} // namespace

int main() {
    std::string ligneC;
    std::string ligneD;
    std::getline(std::cin, ligneC);
    std::getline(std::cin, ligneD);
    const std::vector<std::string> nomsBackend = LireNoms(ligneC);       // ceux qui disent quel backend tourne
    const std::vector<std::string> nomsDefinis = LireNoms(ligneD);       // les definis de disponibilite

    int nbLignes = 0;
    std::cin >> nbLignes;
    std::string reste;
    std::getline(std::cin, reste);

    int decisions = 0;
    int fuites = 0;
    int definis = 0;

    for (int numero = 1; numero <= nbLignes; ++numero) {
        std::string ligne;
        std::getline(std::cin, ligne);
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        const std::size_t espace = ligne.find(' ');
        const std::string zone = (espace == std::string::npos) ? ligne : ligne.substr(0, espace);
        const std::string texte = (espace == std::string::npos) ? std::string() : ligne.substr(espace + 1);

        // Un commentaire ne compte jamais.
        std::size_t debut = 0;
        while (debut < texte.size() && texte[debut] == ' ') {
            ++debut;
        }
        if (texte.compare(debut, 2, "//") == 0) {
            continue;
        }

        if (ContientUnDes(texte, nomsBackend)) {
            if (zone == "INIT") {
                ++decisions;                                   // la decision, prise une fois
            } else if (zone == "BOUCLE" || zone == "SCENE") {
                std::cout << "FUITE " << numero << " " << zone << "\n";
                ++fuites;
            }                                                  // en FABRIQUE : permis
        }
        if (zone != "FABRIQUE" && ContientUnDes(texte, nomsDefinis)) {
            std::cout << "DEFINI " << numero << " " << zone << "\n";
            ++definis;
        }
    }

    std::cout << "DECISIONS " << decisions << "\n";
    std::cout << "FUITES " << fuites << "\n";
    std::cout << "DEFINIS " << definis << "\n";
    std::cout << (fuites == 0 && definis == 0 ? "ABSTRACTION TENUE" : "ABSTRACTION FUIT") << "\n";
    return 0;
}
