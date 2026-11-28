#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    long long yeux = 1;
    long long maxInstances = 1;
    long long cout = 0;       // temps de processeur d'un ordre, en microsecondes
    std::cin >> yeux >> maxInstances >> cout;
    int nbObjets = 0;
    std::cin >> nbObjets;

    // Les groupes : meme maillage ET meme materiau, dans l'ordre du premier objet.
    std::vector<std::pair<std::string, std::string>> cles;
    std::vector<long long> effectifs;
    for (int i = 0; i < nbObjets; ++i) {
        std::string maillage;
        std::string materiau;
        std::cin >> maillage >> materiau;
        std::size_t index = cles.size();
        for (std::size_t j = 0; j < cles.size(); ++j) {
            if (cles[j].first == maillage && cles[j].second == materiau) {
                index = j;
            }
        }
        if (index == cles.size()) {
            cles.push_back(std::make_pair(maillage, materiau));
            effectifs.push_back(0);
        }
        ++effectifs[index];
    }

    // Un par un : un ordre par objet et par oeil.
    const long long ordresUnParUn = yeux * nbObjets;

    // Instancies : des paquets d'au plus M instances, k = n / M arrondi a l'entier superieur.
    long long paquets = 0;
    if (cles.empty()) {
        std::cout << "AUCUN GROUPE\n";
    }
    for (std::size_t j = 0; j < cles.size(); ++j) {
        const long long k = (effectifs[j] + maxInstances - 1) / maxInstances;
        paquets += k;
        std::cout << "GROUPE " << cles[j].first << " " << cles[j].second << " " << effectifs[j]
                  << " ORDRES " << k << "\n";
    }
    const long long ordresInstancie = yeux * paquets;

    const long long cpuUnParUn = ordresUnParUn * cout;
    const long long cpuInstancie = ordresInstancie * cout;
    std::cout << "UN_PAR_UN " << ordresUnParUn << " CPU " << cpuUnParUn << "\n";
    std::cout << "INSTANCIE " << ordresInstancie << " CPU " << cpuInstancie << "\n";
    std::cout << "GAIN " << cpuUnParUn - cpuInstancie << "\n";
    return 0;
}
