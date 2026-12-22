#include <iostream>
#include <string>
#include <vector>

namespace {

struct Type {
    const char *nom;
    long long taille;
    long long alignement;
};

const Type kTypes[] = {
    { "U8", 1, 1 },
    { "BOOL", 1, 1 },
    { "U16", 2, 2 },
    { "U32", 4, 4 },
    { "F32", 4, 4 },
    { "F64", 8, 8 },
    { "VEC3", 12, 4 },
    { "QUAT", 16, 4 },
    { "POSE", 28, 4 }
};

const Type &Chercher(const std::string &nom) {
    for (const Type &t : kTypes) {
        if (nom == t.nom) {
            return t;
        }
    }
    return kTypes[0];
}

}  // namespace

int main() {
    int nbChamps = 0;
    std::cin >> nbChamps;

    long long fin = 0;              // la fin du champ precedent
    long long brut = 0;             // la somme des tailles, sans remplissage
    long long plusGrandAlignement = 1;
    for (int i = 1; i <= nbChamps; ++i) {
        std::string nom;
        std::cin >> nom;
        const Type &type = Chercher(nom);
        // Le champ commence au premier multiple de son alignement qui suit le precedent.
        const long long debut = (fin + type.alignement - 1) / type.alignement * type.alignement;
        std::cout << i << " " << nom << " " << debut << "\n";
        fin = debut + type.taille;
        brut += type.taille;
        if (type.alignement > plusGrandAlignement) {
            plusGrandAlignement = type.alignement;
        }
    }

    // La taille de la structure : la fin du dernier champ, arrondie au plus grand alignement.
    long long structure = 0;
    if (nbChamps > 0) {
        structure = (fin + plusGrandAlignement - 1) / plusGrandAlignement * plusGrandAlignement;
    }
    std::cout << "BRUT " << brut << "\n";
    std::cout << "STRUCTURE " << structure << "\n";
    std::cout << "DATAGRAMME " << structure + 28 << "\n";

    int nbLignes = 0;
    std::cin >> nbLignes;
    for (int i = 0; i < nbLignes; ++i) {
        long long personnes = 0;
        long long cadence = 0;
        std::cin >> personnes >> cadence;
        const long long octets = structure * personnes * cadence;
        // Les kilo-octets valent 1024 octets, arrondis au dixieme, une moitie vers le haut.
        const long long dixiemes = (octets * 10 + 512) / 1024;
        std::cout << personnes << " " << cadence << " " << octets << " " << dixiemes / 10 << "."
                  << dixiemes % 10 << "\n";
    }
    return 0;
}
