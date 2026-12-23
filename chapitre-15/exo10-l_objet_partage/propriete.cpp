#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Message {
    long long arrivee = 0;
    int id = 0;
    std::string action;
};

bool ArriveAvant(const Message &a, const Message &b) {
    return a.arrivee < b.arrivee;
}

}  // namespace

int main() {
    int nbMessages = 0;
    std::cin >> nbMessages;

    std::vector<Message> messages;
    for (int i = 0; i < nbMessages; ++i) {
        long long envoi = 0;
        long long latence = 0;
        Message m;
        std::cin >> envoi >> m.id >> m.action >> latence;
        m.arrivee = envoi + latence;       // chaque message arrive chez l'hote a t + lat
        messages.push_back(m);
    }

    // L'hote traite par arrivee croissante ; a egalite, il garde l'ordre de l'entree.
    std::stable_sort(messages.begin(), messages.end(), ArriveAvant);

    int proprietaire = 0;                  // 0 : l'objet est libre
    int accordes = 0;
    int refuses = 0;
    int ignores = 0;
    for (const Message &m : messages) {
        const char *resultat = "";
        if (m.action == "PRENDRE") {
            if (proprietaire == 0) {
                proprietaire = m.id;
                resultat = "ACCORDE";
                ++accordes;
            } else {
                resultat = "REFUSE";
                ++refuses;
            }
        } else {
            if (proprietaire == m.id) {
                proprietaire = 0;
                resultat = "RENDU";
            } else {
                resultat = "IGNORE";
                ++ignores;
            }
        }
        std::cout << m.arrivee << " " << m.id << " " << m.action << " " << resultat << "\n";
    }

    std::cout << "ACCORDES " << accordes << " REFUSES " << refuses << " IGNORES " << ignores
              << "\n";
    std::cout << "PROPRIETAIRE " << proprietaire << "\n";
    return 0;
}
