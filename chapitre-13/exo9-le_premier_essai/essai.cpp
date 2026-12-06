#include <iostream>
#include <string>
#include <vector>

namespace {

struct Evenement {
    long long instant = 0;
    std::string type;
    std::string genre;
};

struct Segment {
    long long debut = 0;
    long long fin = 0;
    std::string genre;
    std::string risque;
};

std::string Risque(const std::string &genre) {
    if (genre == "CONSTANTE") {
        return "FAIBLE";
    }
    if (genre == "ACCELERE" || genre == "VERTICAL") {
        return "FORT";
    }
    if (genre == "ROTATION" || genre == "SUBI") {
        return "TRES_FORT";
    }
    return "NUL";                  // TETE et MARCHE
}

}  // namespace

int main() {
    long long duree = 0;
    int nbEvenements = 0;
    std::cin >> duree >> nbEvenements;

    std::vector<Evenement> evenements;
    for (int i = 0; i < nbEvenements; ++i) {
        Evenement e;
        std::cin >> e.instant >> e.type >> e.genre;
        evenements.push_back(e);
    }

    // Un mouvement commence un segment, qui dure jusqu'au mouvement suivant ou jusqu'a T.
    std::vector<std::size_t> mouvements;
    for (std::size_t i = 0; i < evenements.size(); ++i) {
        if (evenements[i].type == "MOUVEMENT") {
            mouvements.push_back(i);
        }
    }
    std::vector<Segment> segments;
    for (std::size_t k = 0; k < mouvements.size(); ++k) {
        Segment s;
        s.debut = evenements[mouvements[k]].instant;
        s.fin = (k + 1 < mouvements.size()) ? evenements[mouvements[k + 1]].instant : duree;
        s.genre = evenements[mouvements[k]].genre;
        s.risque = Risque(s.genre);
        segments.push_back(s);
    }

    if (segments.empty()) {
        std::cout << "SEGMENT AUCUN\n";
    }
    for (const Segment &s : segments) {
        std::cout << "SEGMENT " << s.debut << " " << s.fin << " " << s.genre << " " << s.risque
                  << "\n";
    }

    // Le premier signe note par l'observateur : c'est lui qui fixe le moment d'arret.
    bool signeTrouve = false;
    long long instantSigne = 0;
    std::string genreSigne;
    for (const Evenement &e : evenements) {
        if (e.type == "SIGNE" && !signeTrouve) {
            signeTrouve = true;
            instantSigne = e.instant;
            genreSigne = e.genre;
        }
    }
    if (signeTrouve) {
        std::cout << "PREMIER_SIGNE " << instantSigne << " " << genreSigne << "\n";
    } else {
        std::cout << "PREMIER_SIGNE AUCUN\n";
    }
    const long long arret = signeTrouve ? instantSigne : duree;
    std::cout << "ARRET " << arret << "\n";

    // Le conflit : les secondes passees en segment FORT ou TRES_FORT avant l'arret.
    long long conflit = 0;
    for (const Segment &s : segments) {
        if (s.risque == "FORT" || s.risque == "TRES_FORT") {
            const long long fin = (s.fin < arret) ? s.fin : arret;
            if (fin > s.debut) {
                conflit += fin - s.debut;
            }
        }
    }
    std::cout << "CONFLIT " << conflit << "\n";
    std::cout << "DE_TROP " << duree - arret << "\n";
    return 0;
}
