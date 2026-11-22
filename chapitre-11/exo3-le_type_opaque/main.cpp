#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <vector>

namespace {

bool FinitPar(const std::string &nom, const std::string &suffixe) {
    return nom.size() >= suffixe.size() &&
           nom.compare(nom.size() - suffixe.size(), suffixe.size(), suffixe) == 0;
}

} // namespace

int main() {
    int nbExternes = 0;
    std::cin >> nbExternes;
    std::set<std::string> externes;
    for (int i = 0; i < nbExternes; ++i) {
        std::string nom;
        std::cin >> nom;
        externes.insert(nom);
    }

    int nbFichiers = 0;
    std::cin >> nbFichiers;
    std::vector<std::string> ordre;                         // les fichiers du projet, dans l'ordre de l'entree
    std::map<std::string, std::vector<std::string>> inclusions;
    for (int i = 0; i < nbFichiers; ++i) {
        std::string nom;
        int k = 0;
        std::cin >> nom >> k;
        std::vector<std::string> liste;
        for (int j = 0; j < k; ++j) {
            std::string inclus;
            std::cin >> inclus;
            liste.push_back(inclus);
        }
        ordre.push_back(nom);
        inclusions[nom] = liste;
    }

    int unites = 0;
    int touchees = 0;

    for (const std::string &unite : ordre) {
        if (!FinitPar(unite, ".cpp")) {
            continue;                                       // un .h n'est jamais une unite
        }
        ++unites;

        // Parcours par niveaux, dans l'ordre des inclusions, sans reprendre un nom deja vu.
        std::set<std::string> vus;
        std::map<std::string, std::string> parent;          // qui a fait rencontrer ce nom
        std::queue<std::string> file;
        vus.insert(unite);
        file.push(unite);

        std::string trouve;
        while (!file.empty() && trouve.empty()) {
            const std::string courant = file.front();
            file.pop();
            const auto it = inclusions.find(courant);
            if (it == inclusions.end()) {
                continue;
            }
            for (const std::string &inclus : it->second) {
                if (vus.count(inclus) > 0) {
                    continue;
                }
                vus.insert(inclus);
                parent[inclus] = courant;
                if (externes.count(inclus) > 0) {
                    trouve = inclus;                        // le premier en-tete externe rencontre
                    break;
                }
                if (inclusions.find(inclus) != inclusions.end()) {
                    file.push(inclus);                      // un fichier du projet : on le parcourra
                }                                           // sinon : en-tete du systeme, il ne gene pas
            }
        }

        if (trouve.empty()) {
            std::cout << unite << " NON\n";
        } else {
            std::vector<std::string> chemin;
            for (std::string n = trouve; ; n = parent[n]) {
                chemin.push_back(n);
                if (n == unite) {
                    break;
                }
            }
            std::cout << unite << " OUI ";
            for (std::size_t i = chemin.size(); i > 0; --i) {
                std::cout << chemin[i - 1];
                if (i > 1) {
                    std::cout << ">";
                }
            }
            std::cout << "\n";
            ++touchees;
        }
    }

    std::cout << "TOUCHEES " << touchees << " SUR " << unites << "\n";
    return 0;
}
