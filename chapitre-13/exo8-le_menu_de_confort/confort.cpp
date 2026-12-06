#include <iostream>
#include <string>
#include <vector>

namespace {

struct Reglage {
    std::string cle;
    std::string defaut;
    std::string valeur;        // la valeur choisie, vide tant que rien n'est choisi
    bool choisi = false;
};

// Un entier ne s'ecrit qu'avec des chiffres ; on le lit si le texte reste court.
bool EntierEntre(const std::string &texte, long long minimum, long long maximum) {
    if (texte.empty() || texte.size() > 9) {
        return false;
    }
    for (char c : texte) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    const long long v = std::stoll(texte);
    return v >= minimum && v <= maximum;
}

bool UneDe(const std::string &valeur, const std::vector<std::string> &permises) {
    for (const std::string &p : permises) {
        if (valeur == p) {
            return true;
        }
    }
    return false;
}

bool ValeurPermise(const std::string &cle, const std::string &valeur) {
    if (cle == "deplacement") {
        return UneDe(valeur, { "teleportation", "continu" });
    }
    if (cle == "rotation") {
        return UneDe(valeur, { "crans", "continue" });
    }
    if (cle == "vignettage") {
        return UneDe(valeur, { "aucun", "leger", "modere", "fort" });
    }
    if (cle == "angle") {
        return EntierEntre(valeur, 15, 90);
    }
    return EntierEntre(valeur, 1000, 3000);          // vitesse
}

void AfficherListe(const char *nom, const std::vector<std::string> &liste, const char *aucun) {
    std::cout << nom;
    if (liste.empty()) {
        std::cout << " " << aucun;
    } else {
        for (const std::string &cle : liste) {
            std::cout << " " << cle;
        }
    }
    std::cout << "\n";
}

}  // namespace

int main() {
    // Les cinq cles connues, dans l'ordre d'affichage, avec leur defaut prudent.
    std::vector<Reglage> reglages(5);
    reglages[0].cle = "deplacement";
    reglages[0].defaut = "teleportation";
    reglages[1].cle = "rotation";
    reglages[1].defaut = "crans";
    reglages[2].cle = "angle";
    reglages[2].defaut = "30";
    reglages[3].cle = "vignettage";
    reglages[3].defaut = "modere";
    reglages[4].cle = "vitesse";
    reglages[4].defaut = "2500";

    int nbLignes = 0;
    std::cin >> nbLignes;
    std::string reste;
    std::getline(std::cin, reste);

    std::vector<std::string> refuses;
    std::vector<std::string> inconnues;
    for (int i = 0; i < nbLignes; ++i) {
        std::string ligne;
        std::getline(std::cin, ligne);
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        const std::size_t espace = ligne.find(' ');
        const std::string cle = (espace == std::string::npos) ? ligne : ligne.substr(0, espace);
        const std::string valeur =
            (espace == std::string::npos) ? std::string() : ligne.substr(espace + 1);

        Reglage *trouve = nullptr;
        for (Reglage &r : reglages) {
            if (r.cle == cle) {
                trouve = &r;
            }
        }
        if (trouve == nullptr) {
            inconnues.push_back(cle);
        } else if (ValeurPermise(cle, valeur)) {
            trouve->valeur = valeur;
            trouve->choisi = true;
        } else {
            refuses.push_back(cle);      // la cle garde son defaut
        }
    }

    for (const Reglage &r : reglages) {
        if (r.choisi) {
            std::cout << r.cle << " " << r.valeur << " CHOISI\n";
        } else {
            std::cout << r.cle << " " << r.defaut << " DEFAUT\n";
        }
    }
    // Ces deux-la ne se choisissent pas.
    std::cout << "acceleration aucune FIXE\n";
    std::cout << "vertical jamais FIXE\n";
    AfficherListe("REFUSES", refuses, "AUCUN");
    AfficherListe("INCONNUES", inconnues, "AUCUNE");
    return 0;
}
