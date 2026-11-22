#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace {

// Lit un nombre : saute les espaces du debut, un signe + ou - facultatif, puis les chiffres.
// S'arrete au premier autre signe. Sans aucun chiffre, chiffres vaut faux et le nombre vaut 0.
long long LireNombre(const std::string &s, std::size_t &pos, bool &chiffres) {
    while (pos < s.size() && (s[pos] == ' ' || s[pos] == '\t')) {
        ++pos;
    }
    bool negatif = false;
    if (pos < s.size() && (s[pos] == '+' || s[pos] == '-')) {
        negatif = (s[pos] == '-');
        ++pos;
    }
    long long v = 0;
    chiffres = false;
    const long long borne = (std::numeric_limits<long long>::max() - 9) / 10;
    while (pos < s.size() && s[pos] >= '0' && s[pos] <= '9') {
        chiffres = true;
        if (v < borne) {
            v = v * 10 + (s[pos] - '0');
        }
        ++pos;
    }
    return negatif ? -v : v;
}

// Un interrupteur : NON si le premier signe est 0, ou si la valeur vaut exactement false.
bool Interrupteur(const std::string &valeur) {
    if (valeur[0] == '0' || valeur == "false") {
        return false;
    }
    return true;                       // False, no, off allument l'interrupteur
}

} // namespace

int main() {
    std::string ligne;

    // Ligne 1 : BACKEND HZ DEMI PROFONDEUR LISTE LATENCE.
    std::getline(std::cin, ligne);
    std::istringstream premiere(ligne);
    std::string backend;
    std::string demiTexte;
    std::string profondeurTexte;
    std::string listeTexte;
    long long hz = 0;
    long long latence = 0;
    premiere >> backend >> hz >> demiTexte >> profondeurTexte >> listeTexte >> latence;
    bool demi = (demiTexte == "OUI");
    bool profondeur = (profondeurTexte == "OUI");
    bool liste = (listeTexte == "OUI");

    // Ligne 2 : le chemin du loader, ou - (il peut contenir des espaces).
    std::string loader;
    std::getline(std::cin, loader);
    if (!loader.empty() && loader.back() == '\r') {
        loader.pop_back();
    }

    // Ligne 3 : LIBRE, ou FIXE lacet tangage x y z.
    std::getline(std::cin, ligne);
    std::istringstream troisieme(ligne);
    std::string modePose;
    troisieme >> modePose;
    bool fixe = (modePose == "FIXE");
    long long pose[5] = { 0, 0, 0, 0, 0 };
    if (fixe) {
        for (long long &p : pose) {
            troisieme >> p;
        }
    }

    std::getline(std::cin, ligne);
    const int nbVariables = std::stoi(ligne);

    int appliquees = 0;
    int ignorees = 0;

    for (int i = 0; i < nbVariables; ++i) {
        std::getline(std::cin, ligne);
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        const std::size_t egal = ligne.find('=');
        const std::string nom = (egal == std::string::npos) ? ligne : ligne.substr(0, egal);
        const std::string valeur = (egal == std::string::npos) ? std::string() : ligne.substr(egal + 1);

        bool applique = false;
        if (!valeur.empty()) {                                  // une valeur vide est ignoree
            if (nom == "NK_XR_BACKEND") {
                if (valeur == "openxr") {                      // toute autre valeur est ignoree
                    backend = "OPENXR";
                    applique = true;
                }
            } else if (nom == "NK_XR_HZ" || nom == "NK_XR_SIM_LATENCY_MS") {
                std::size_t pos = 0;
                bool chiffres = false;
                const long long v = LireNombre(valeur, pos, chiffres);   // sans chiffre : 0, applique quand meme
                if (nom == "NK_XR_HZ") {
                    hz = v;
                } else {
                    latence = v;
                }
                applique = true;
            } else if (nom == "NK_XR_HALF_RATE") {
                demi = Interrupteur(valeur);
                applique = true;
            } else if (nom == "NK_XR_DEPTH_LAYER") {
                profondeur = Interrupteur(valeur);
                applique = true;
            } else if (nom == "NK_XR_LIST_EXT") {
                liste = Interrupteur(valeur);
                applique = true;
            } else if (nom == "NK_XR_OPENXR_LOADER") {
                loader = valeur;
                applique = true;
            } else if (nom == "NK_XR_SIM_POSE") {
                long long nombres[5] = { 0, 0, 0, 0, 0 };
                int lus = 0;
                std::size_t pos = 0;
                while (lus < 5 && pos < valeur.size()) {
                    bool chiffres = false;
                    const long long v = LireNombre(valeur, pos, chiffres);
                    if (!chiffres) {
                        break;                                  // sans chiffre : on arrete
                    }
                    nombres[lus++] = v;
                    while (pos < valeur.size() && (valeur[pos] == ',' || valeur[pos] == ' ')) {
                        ++pos;                                  // on saute les virgules et les espaces
                    }
                }
                if (lus == 5) {
                    fixe = true;
                    for (int k = 0; k < 5; ++k) {
                        pose[k] = nombres[k];
                    }
                    applique = true;
                }
            }
        }
        if (applique) {
            ++appliquees;
        } else {
            ++ignorees;
        }
    }

    std::cout << "BACKEND " << backend << "\n";
    std::cout << "HZ " << hz << "\n";
    std::cout << "DEMI " << (demi ? "OUI" : "NON") << "\n";
    std::cout << "PROFONDEUR " << (profondeur ? "OUI" : "NON") << "\n";
    std::cout << "LISTE " << (liste ? "OUI" : "NON") << "\n";
    std::cout << "LOADER " << loader << "\n";
    std::cout << "LATENCE " << latence << "\n";
    if (fixe) {
        std::cout << "POSE FIXE " << pose[0] << " " << pose[1] << " " << pose[2] << " " << pose[3]
                  << " " << pose[4] << "\n";
    } else {
        std::cout << "POSE LIBRE\n";
    }
    std::cout << "APPLIQUEES " << appliquees << "\n";
    std::cout << "IGNOREES " << ignorees << "\n";
    return 0;
}
