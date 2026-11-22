#include <iostream>
#include <string>

int main() {
    int nbMachines = 0;
    std::cin >> nbMachines;
    if (nbMachines == 0) {
        std::cout << "AUCUNE MACHINE\n";
        return 0;
    }

    for (int i = 1; i <= nbMachines; ++i) {
        std::string demande, variable, loader, direct, liaison, carte;
        std::cin >> demande >> variable >> loader >> direct >> liaison >> carte;

        int chargees = 0;
        int liberees = 0;
        bool niveauCasque = false;

        if (demande == "SIMULATEUR") {
            // Le champ demande le simulateur : aucun chemin n'est essaye.
            std::cout << i << " BACKEND SIMULATEUR DEMANDE\n";
        } else {
            bool chargee = false;           // une bibliotheque est-elle chargee a ce moment ?
            bool entree = false;            // a-t-elle son point d'entree ?
            std::string source;

            // 1. La variable d'environnement.
            if (variable == "ABSENT") {
                std::cout << i << " VARIABLE IGNOREE\n";
            } else if (variable != "-") {
                std::cout << i << " VARIABLE CHARGEE\n";
                ++chargees;
                chargee = true;
                entree = (variable == "BON");
                source = "VARIABLE";
            }

            // 2. Le loader standard, seulement si aucune bibliotheque n'est chargee.
            if (!chargee) {
                if (loader == "ABSENT") {
                    std::cout << i << " LOADER ABSENT\n";
                } else {
                    std::cout << i << " LOADER CHARGE\n";
                    ++chargees;
                    chargee = true;
                    entree = (loader == "BON");
                    source = "LOADER";
                }
            }

            // Une bibliotheque chargee sans point d'entree est liberee.
            if (chargee && !entree) {
                std::cout << i << " SANS_ENTREE\n";
                ++liberees;
                chargee = false;
            }

            // 3. La decouverte directe par le registre.
            if (!entree) {
                std::cout << i << " DIRECT " << direct << "\n";
                if (direct == "NEGO_KO" || direct == "BON") {
                    ++chargees;
                    chargee = true;
                    entree = (direct == "BON");
                    source = "DIRECT";
                }
            }

            // 4. Le backend.
            if (!entree) {
                std::cout << i << " BACKEND INDISPONIBLE\n";
                if (chargee) {
                    ++liberees;             // une bibliotheque encore chargee est liberee
                    chargee = false;
                }
            } else {
                std::cout << i << " BACKEND OPENXR " << source << "\n";
                if (liaison == "NON") {
                    std::cout << i << " LIAISON ECHOUEE\n";
                    ++liberees;             // la session est detruite, sa bibliotheque liberee
                    chargee = false;
                } else {
                    niveauCasque = true;
                }
            }
        }

        // Le niveau : on finit toujours sur un niveau, jamais sur un arret.
        if (niveauCasque) {
            std::cout << i << " NIVEAU 1 CASQUE\n";
        } else if (carte == "OUI") {
            std::cout << i << " NIVEAU 2 SIMULATEUR CARTE\n";
        } else {
            std::cout << i << " NIVEAU 3 SIMULATEUR LOGICIEL\n";
        }
        std::cout << i << " CHARGEES " << chargees << " LIBEREES " << liberees << "\n";
    }
    return 0;
}
