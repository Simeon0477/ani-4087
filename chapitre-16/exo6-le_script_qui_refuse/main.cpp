#include <cctype>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Appareil {
    std::string serie;
    std::string etat;
    std::string abi;
};

struct Scenario {
    std::string configuration;
    std::string depot;
    std::string cle;
    std::string journal;
    std::vector<Appareil> appareils;
    std::string mode;
    int codes[4] = { 0, 0, 0, 0 };
};

// Tout le scenario est lu avant d'etre juge, meme s'il s'arrete tot.
Scenario Lire() {
    Scenario s;
    int d = 0;
    std::cin >> s.configuration >> s.depot >> s.cle >> s.journal >> d;
    for (int i = 0; i < d; ++i) {
        Appareil a;
        std::cin >> a.serie >> a.etat >> a.abi;
        s.appareils.push_back(a);
    }
    std::cin >> s.mode;
    if (s.mode == "POUR_DE_VRAI") {
        for (int &code : s.codes) {
            std::cin >> code;
        }
    }
    return s;
}

// Remplace \ par /, passe en minuscules et retire les / de la fin.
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

void Dire(int s, const std::string &texte) {
    std::cout << s << " " << texte << "\n";
}

void Jouer(int s, const Scenario &sc) {
    if (sc.configuration != "Release") {
        Dire(s, "ARRET CONFIGURATION");
        return;
    }
    Dire(s, "OK CONFIGURATION");

    if (sc.cle == "AUCUNE") {
        Dire(s, "ARRET CLE_ABSENTE");
        return;
    }
    const std::string prefixe = Normaliser(sc.depot) + "/";
    if (Normaliser(sc.cle).compare(0, prefixe.size(), prefixe) == 0) {
        Dire(s, "ARRET CLE_DANS_LE_DEPOT");
        return;
    }
    Dire(s, "OK CLE");
    Dire(s, sc.journal == "OUI" ? "OK JOURNAL" : "REMARQUE JOURNAL");

    std::vector<Appareil> prets;
    bool nonAutorise = false;
    bool horsLigne = false;
    for (const Appareil &a : sc.appareils) {
        if (a.etat == "device") {
            prets.push_back(a);
        } else if (a.etat == "unauthorized") {
            nonAutorise = true;
        } else if (a.etat == "offline") {
            horsLigne = true;
        }
    }
    if (prets.empty()) {
        if (nonAutorise) {
            Dire(s, "ARRET NON_AUTORISE");
        } else if (horsLigne) {
            Dire(s, "ARRET HORS_LIGNE");
        } else {
            Dire(s, "ARRET AUCUN_APPAREIL");
        }
        return;
    }
    Dire(s, "OK APPAREILS " + std::to_string(prets.size()));

    for (const Appareil &a : prets) {
        if (a.abi != prets.front().abi) {
            Dire(s, "ARRET ABI_MELANGEES");
            return;
        }
    }
    Dire(s, "OK ABI " + prets.front().abi);
    Dire(s, "TOUT_PASSE");

    if (sc.mode != "POUR_DE_VRAI") {
        Dire(s, "RIEN_FAIT");
        return;
    }
    const char *etapes[4] = { "CONSTRUIRE", "EMPAQUETER", "SIGNER", "INSTALLER" };
    for (int i = 0; i < 4; ++i) {
        if (sc.codes[i] != 0) {
            Dire(s, std::string("ECHEC ") + etapes[i]);
            return;
        }
        Dire(s, std::string("FAIT ") + etapes[i]);
    }
    Dire(s, "LIVRE");
}

}  // namespace

int main() {
    int nbScenarios = 0;
    std::cin >> nbScenarios;
    if (nbScenarios == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }
    for (int s = 1; s <= nbScenarios; ++s) {
        const Scenario sc = Lire();
        Jouer(s, sc);
    }
    return 0;
}
