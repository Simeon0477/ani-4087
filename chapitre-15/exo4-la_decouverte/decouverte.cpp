#include <iostream>
#include <string>
#include <vector>

namespace {

struct Hote {
    std::string ip;
    std::string code;
    long long derniere = 0;      // l'instant de la derniere balise recue de cet hote
};

}  // namespace

int main() {
    long long delai = 0;         // T : le delai de retrait, en millisecondes
    int nbEvenements = 0;
    std::cin >> delai >> nbEvenements;

    std::vector<Hote> hotes;
    int arrivees = 0;
    int partis = 0;

    for (int i = 0; i < nbEvenements; ++i) {
        long long t = 0;
        std::string type;
        std::cin >> t >> type;

        // Avant tout evenement, on retire chaque hote dont l'age depasse strictement T.
        std::vector<Hote> restants;
        for (const Hote &h : hotes) {
            if (t - h.derniere > delai) {
                std::cout << t << " PARTI " << h.ip << " " << h.code << "\n";
                ++partis;
            } else {
                restants.push_back(h);
            }
        }
        hotes = restants;

        if (type == "BALISE") {
            std::string ip;
            std::string code;
            std::cin >> ip >> code;
            // Un hote se reconnait au couple adresse et code.
            bool connu = false;
            for (Hote &h : hotes) {
                if (h.ip == ip && h.code == code) {
                    h.derniere = t;
                    connu = true;
                }
            }
            if (!connu) {
                Hote nouveau;
                nouveau.ip = ip;
                nouveau.code = code;
                nouveau.derniere = t;
                hotes.push_back(nouveau);
                ++arrivees;
            }
        } else {
            if (hotes.empty()) {
                std::cout << t << " VIDE\n";
            }
            for (const Hote &h : hotes) {
                const long long age = t - h.derniere;
                std::cout << t << " HOTE " << h.ip << " " << h.code << " " << age << "\n";
            }
        }
    }

    std::cout << "ARRIVEES " << arrivees << " PARTIS " << partis << "\n";
    return 0;
}
