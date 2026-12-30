#include <cctype>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

std::string Normaliser(const std::string &chemin) {
    std::string r;
    for (char c : chemin) {
        if (c == '\\') {
            r += '/';
        } else {
            r += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
    }
    while (!r.empty() && r.back() == '/') {
        r.pop_back();
    }
    return r;
}

// Ce qui precede le dernier / .
std::string Dossier(const std::string &chemin) {
    const std::size_t p = chemin.find_last_of('/');
    if (p == std::string::npos) {
        return "";
    }
    return chemin.substr(0, p);
}

std::vector<std::string> Mots(const std::string &ligne) {
    std::istringstream in(ligne);
    std::vector<std::string> mots;
    std::string mot;
    while (in >> mot) {
        mots.push_back(mot);
    }
    return mots;
}

// Le chemin : tout ce qui suit le premier mot de la ligne, espaces compris.
std::pair<std::string, std::string> MachineChemin() {
    std::string ligne;
    std::getline(std::cin, ligne);
    if (!ligne.empty() && ligne.back() == '\r') {
        ligne.pop_back();
    }
    const std::size_t espace = ligne.find(' ');
    const std::string machine = ligne.substr(0, espace);
    const std::string chemin =
        (espace == std::string::npos) ? std::string() : ligne.substr(espace + 1);
    return std::make_pair(machine, Normaliser(chemin));
}

}  // namespace

int main() {
    std::string premiere;
    std::getline(std::cin, premiere);
    const std::vector<std::string> mots = Mots(premiere);
    if (mots.size() < 3) {
        return 1;
    }
    const std::string travail = mots.front();
    const int k = std::stoi(mots.back());
    std::string brut = mots[1];
    for (std::size_t i = 2; i + 1 < mots.size(); ++i) {
        brut += " " + mots[i];
    }
    const std::string prefixe = Normaliser(brut) + "/";

    std::set<std::pair<std::string, std::string>> endroits;
    bool dansLeDepot = false;
    bool toutesIci = true;
    for (int i = 1; i <= k; ++i) {
        const std::pair<std::string, std::string> copie = MachineChemin();
        const bool ici = (copie.first == travail);
        const bool dedans = ici && copie.second.compare(0, prefixe.size(), prefixe) == 0;
        if (!ici) {
            toutesIci = false;
        }
        if (dedans) {
            dansLeDepot = true;
        }
        endroits.insert(std::make_pair(copie.first, Dossier(copie.second)));
        std::cout << i << " " << (ici ? "ICI" : "AILLEURS") << " "
                  << (dedans ? "DANS_LE_DEPOT" : "HORS_DU_DEPOT") << "\n";
    }
    const std::pair<std::string, std::string> motDePasse = MachineChemin();
    const std::pair<std::string, std::string> endroitMdp(motDePasse.first,
                                                         Dossier(motDePasse.second));

    std::cout << "ENDROITS " << endroits.size() << "\n";
    bool probleme = dansLeDepot;
    if (endroits.size() < 3) {
        std::cout << "MANQUE_ENDROITS\n";
        probleme = true;
    }
    if (toutesIci) {
        std::cout << "AUCUNE_COPIE_AILLEURS\n";
        probleme = true;
    }
    if (endroits.count(endroitMdp) > 0) {
        std::cout << "MOT_DE_PASSE_A_COTE\n";
        probleme = true;
    }
    std::cout << (probleme ? "FICHE_A_REPRENDRE" : "FICHE_VALIDE") << "\n";
    return 0;
}
