#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace {

// Un lieu : les elements presents, par identifiant et par nom.
struct Lieu {
    std::map<long long, std::string> parId;
    std::map<std::string, long long> parNom;

    void Ajouter(const std::string &nom, long long id) {
        parId[id] = nom;
        parNom[nom] = id;
    }

    long long Retirer(const std::string &nom) {
        const long long id = parNom[nom];
        parId.erase(id);
        parNom.erase(nom);
        return id;
    }

    std::string Chercher(long long id) const {
        const auto it = parId.find(id);
        if (it == parId.end()) {
            return "ABSENT";
        }
        return it->second;
    }
};

struct Commande {
    long long idStable = 0;
    long long idReutilise = 0;
    std::string nom;
};

}  // namespace

int main() {
    int n = 0;
    std::cin >> n;

    Lieu stable;
    Lieu reutilise;
    long long compteur = 1;             // le compteur du lieu STABLE ne descend jamais
    std::set<long long> libres;         // les numeros liberes du lieu REUTILISE
    long long suivantNeuf = 1;
    std::vector<Commande> commandes;
    int erreurs = 0;

    for (int i = 0; i < n; ++i) {
        std::string operation;
        std::cin >> operation;
        if (operation == "AJOUT") {
            std::string nom;
            std::cin >> nom;
            stable.Ajouter(nom, compteur);
            ++compteur;
            // Le plus petit entier positif qu'aucun element present ne porte.
            long long id = suivantNeuf;
            if (!libres.empty()) {
                id = *libres.begin();
                libres.erase(libres.begin());
            } else {
                ++suivantNeuf;
            }
            reutilise.Ajouter(nom, id);
        } else if (operation == "SUPPR") {
            std::string nom;
            std::cin >> nom;
            stable.Retirer(nom);
            libres.insert(reutilise.Retirer(nom));
        } else if (operation == "GARDE") {
            Commande c;
            std::cin >> c.nom;
            c.idStable = stable.parNom[c.nom];
            c.idReutilise = reutilise.parNom[c.nom];
            commandes.push_back(c);
        } else if (operation == "RETROUVE") {
            std::size_t g = 0;
            std::cin >> g;
            const Commande &c = commandes[g - 1];
            const std::string x = stable.Chercher(c.idStable);
            const std::string y = reutilise.Chercher(c.idReutilise);
            std::cout << g << " STABLE " << x << " REUTILISE " << y << "\n";
            if (y != "ABSENT" && y != c.nom) {
                ++erreurs;              // ABSENT n'est pas une erreur
            }
        }
    }

    if (stable.parId.empty()) {
        std::cout << "AUCUN\n";
    }
    for (const auto &element : stable.parId) {
        std::cout << element.first << " " << element.second << "\n";
    }
    std::cout << "PROCHAIN " << compteur << "\n";
    std::cout << "ERREURS " << erreurs << "\n";
    return 0;
}
