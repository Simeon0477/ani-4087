#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Note {
    std::size_t configuration = 0;
    long long valeur = 0;
};

bool MieuxNotee(const Note &a, const Note &b) {
    return a.valeur > b.valeur;
}

std::size_t IndexDe(const std::vector<std::string> &noms, const std::string &nom) {
    for (std::size_t i = 0; i < noms.size(); ++i) {
        if (noms[i] == nom) {
            return i;
        }
    }
    return 0;
}

// Une configuration qui est a ce rang chez tout le monde, ou AUCUNE.
void AfficherPartout(const char *etiquette, const std::vector<std::string> &noms,
                     const std::vector<std::vector<std::size_t>> &classements, std::size_t rang,
                     const char *aucune) {
    std::cout << etiquette << " ";
    if (noms.size() <= rang) {
        std::cout << aucune << "\n";
        return;
    }
    const std::size_t candidate = classements[0][rang];
    bool partout = true;
    for (const std::vector<std::size_t> &c : classements) {
        if (c[rang] != candidate) {
            partout = false;
        }
    }
    std::cout << (partout ? noms[candidate].c_str() : aucune) << "\n";
}

}  // namespace

int main() {
    int nbPersonnes = 0;
    int nbConfigurations = 0;
    std::cin >> nbPersonnes >> nbConfigurations;
    if (nbPersonnes == 0) {
        std::cout << "AUCUNE PERSONNE\n";
        return 0;
    }

    const std::size_t c = static_cast<std::size_t>(nbConfigurations);
    std::vector<std::string> noms(c);
    for (std::string &nom : noms) {
        std::cin >> nom;
    }

    std::vector<std::vector<std::size_t>> classements;
    std::vector<long long> sommeConfiguration(c, 0);
    std::vector<long long> sommePassage(c, 0);

    for (int p = 0; p < nbPersonnes; ++p) {
        std::string personne;
        std::cin >> personne;
        std::vector<Note> notes(c);
        for (std::size_t rang = 0; rang < c; ++rang) {
            std::string nom;
            long long valeur = 0;
            std::cin >> nom >> valeur;
            const std::size_t index = IndexDe(noms, nom);
            notes[index].configuration = index;
            notes[index].valeur = valeur;
            sommeConfiguration[index] += valeur;
            sommePassage[rang] += valeur;
        }
        // De la mieux notee a la moins bien notee ; a note egale, l'ordre de la ligne des noms.
        std::stable_sort(notes.begin(), notes.end(), MieuxNotee);
        std::vector<std::size_t> classement;
        std::cout << personne;
        for (const Note &n : notes) {
            classement.push_back(n.configuration);
            std::cout << " " << noms[n.configuration];
        }
        std::cout << "\n";
        classements.push_back(classement);
    }

    bool identiques = true;
    for (const std::vector<std::size_t> &classement : classements) {
        if (classement != classements[0]) {
            identiques = false;
        }
    }
    std::cout << "IDENTIQUES " << (identiques ? "OUI" : "NON") << "\n";

    // Les moyennes sont en dixiemes : la somme fois 10, divisee par P, tronquee.
    for (std::size_t i = 0; i < c; ++i) {
        const long long moyenne = sommeConfiguration[i] * 10 / nbPersonnes;
        std::cout << "MOYENNE " << noms[i] << " " << moyenne << "\n";
    }
    for (std::size_t k = 0; k < c; ++k) {
        const long long moyenne = sommePassage[k] * 10 / nbPersonnes;
        std::cout << "PASSAGE " << k + 1 << " " << moyenne << "\n";
    }

    AfficherPartout("PREMIER_PARTOUT", noms, classements, 0, "AUCUNE");
    AfficherPartout("SECOND_PARTOUT", noms, classements, 1, "AUCUNE");
    return 0;
}
