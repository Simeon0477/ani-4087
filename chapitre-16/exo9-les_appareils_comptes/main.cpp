#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

// Si une sequence de couleur commence en i, renvoie sa longueur ; sinon 0.
// Elle s'ecrit ^[[ (ou avec le caractere d'echappement), des chiffres et ; , puis m.
std::size_t LongueurCouleur(const std::string &l, std::size_t i) {
    std::size_t j = 0;
    if (l.compare(i, 3, "^[[") == 0) {
        j = i + 3;
    } else if (l.compare(i, 2, "\x1b[") == 0) {
        j = i + 2;
    } else {
        return 0;
    }
    while (j < l.size() && (std::isdigit(static_cast<unsigned char>(l[j])) || l[j] == ';')) {
        ++j;
    }
    if (j < l.size() && l[j] == 'm') {
        return j + 1 - i;
    }
    return 0;
}

std::string SansCouleurs(const std::string &ligne) {
    std::string r;
    std::size_t i = 0;
    while (i < ligne.size()) {
        const std::size_t longueur = LongueurCouleur(ligne, i);
        if (longueur > 0) {
            i += longueur;
        } else {
            r += ligne[i];
            ++i;
        }
    }
    return r;
}

// Lettres, chiffres, . _ - , puis eventuellement : et un port ; au moins une lettre ou un chiffre.
bool EstSerie(const std::string &s) {
    const std::size_t deuxPoints = s.find(':');
    const std::string nom = s.substr(0, deuxPoints);
    bool alphanumerique = false;
    for (char c : nom) {
        if (std::isalnum(static_cast<unsigned char>(c))) {
            alphanumerique = true;
        } else if (c != '.' && c != '_' && c != '-') {
            return false;
        }
    }
    if (deuxPoints != std::string::npos) {
        const std::string port = s.substr(deuxPoints + 1);
        if (port.empty()) {
            return false;
        }
        for (char c : port) {
            if (!std::isdigit(static_cast<unsigned char>(c))) {
                return false;
            }
        }
    }
    return alphanumerique;
}

struct Appareil {
    std::string serie;
    std::string etat;
    std::string abi;
};

}  // namespace

int main() {
    std::string ligne;
    bool apresEntete = false;
    std::vector<Appareil> appareils;

    while (std::getline(std::cin, ligne)) {
        std::istringstream in(SansCouleurs(ligne));
        std::vector<std::string> champs;
        std::string champ;
        while (in >> champ) {
            champs.push_back(champ);
        }
        if (!apresEntete) {
            apresEntete = !champs.empty() && champs[0] == "SERIAL";
            continue;
        }
        if (champs.size() >= 4 && EstSerie(champs[0])) {
            Appareil a;
            a.serie = champs[0];
            a.etat = champs[1];
            a.abi = champs.back();
            appareils.push_back(a);
        }
    }

    std::vector<Appareil> prets;
    bool nonAutorise = false;
    bool horsLigne = false;
    for (std::size_t i = 0; i < appareils.size(); ++i) {
        const Appareil &a = appareils[i];
        std::cout << i + 1 << " " << a.serie << " " << a.etat << "\n";
        if (a.etat == "device") {
            prets.push_back(a);
        } else if (a.etat == "unauthorized") {
            nonAutorise = true;
        } else if (a.etat == "offline") {
            horsLigne = true;
        }
    }
    std::cout << "APPAREILS " << appareils.size() << " PRETS " << prets.size() << "\n";

    if (prets.empty()) {
        if (nonAutorise) {
            std::cout << "NON_AUTORISE\n";
        } else if (horsLigne) {
            std::cout << "HORS_LIGNE\n";
        } else {
            std::cout << "AUCUN\n";
        }
        return 0;
    }
    bool melangees = false;
    for (const Appareil &a : prets) {
        if (a.abi != prets.front().abi) {
            melangees = true;
        }
    }
    if (melangees) {
        std::cout << "ABI_MELANGEES\n";
    } else {
        std::cout << "CIBLE " << prets.front().serie << " " << prets.front().abi << "\n";
    }
    return 0;
}
