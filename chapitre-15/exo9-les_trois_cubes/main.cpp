#include <iostream>
#include <string>
#include <vector>

namespace {

// L'avant et la droite de la tete, vus de dessus en (x, z), selon le lacet en quarts de tour.
const long long kAvant[4][2] = { { 0, -1 }, { -1, 0 }, { 0, 1 }, { 1, 0 } };
const long long kDroite[4][2] = { { 1, 0 }, { 0, -1 }, { -1, 0 }, { 0, 1 } };

long long Absolu(long long v) {
    return (v < 0) ? -v : v;
}

}  // namespace

int main() {
    long long moi = 0;
    std::string mode;
    std::cin >> moi >> mode;
    long long yeuxX = 0;
    long long yeuxY = 0;
    long long yeuxZ = 0;
    std::cin >> yeuxX >> yeuxY >> yeuxZ;

    int nbCouleurs = 0;
    std::cin >> nbCouleurs;
    std::vector<std::string> couleurs(static_cast<std::size_t>(nbCouleurs));
    for (std::string &c : couleurs) {
        std::cin >> c;
    }
    int n = 0;
    std::cin >> n;

    std::vector<long long> dessines;        // les identifiants dessines, dans l'ordre de leur rang
    int poses = 0;
    bool ecranUni = false;

    for (int i = 0; i < n; ++i) {
        long long id = 0;
        long long hx = 0;
        long long hy = 0;
        long long hz = 0;
        long long lacet = 0;
        std::cin >> id >> hx >> hy >> hz >> lacet;

        // Avec le filtre, votre propre pose, revenue par la diffusion, n'est pas dessinee.
        if (mode == "FILTRE" && id == moi) {
            std::cout << id << " SOI IGNORE\n";
            continue;
        }

        // Une couleur par identifiant, selon le rang de sa premiere apparition dessinee.
        std::size_t rang = dessines.size();
        for (std::size_t j = 0; j < dessines.size(); ++j) {
            if (dessines[j] == id) {
                rang = j;
            }
        }
        if (rang == dessines.size()) {
            dessines.push_back(id);
        }
        const std::string &couleur = couleurs[rang % couleurs.size()];

        const int k = static_cast<int>(((lacet % 4) + 4) % 4);
        // Le repere de regard est sur la face avant : la tete plus 100 fois l'avant.
        const long long regardX = hx + 100 * kAvant[k][0];
        const long long regardZ = hz + 100 * kAvant[k][1];
        std::cout << id << " COULEUR " << couleur << " REGARD " << regardX << " " << hy << " "
                  << regardZ << "\n";
        ++poses;

        // Vos yeux sont dans le cube (180 de large, 220 de haut, 200 de profondeur) ?
        const long long vx = yeuxX - hx;
        const long long vy = yeuxY - hy;
        const long long vz = yeuxZ - hz;
        const long long g = vx * kDroite[k][0] + vz * kDroite[k][1];
        const long long f = vx * kAvant[k][0] + vz * kAvant[k][1];
        if (Absolu(g) < 90 && Absolu(vy) < 110 && Absolu(f) < 100) {
            ecranUni = true;
        }
    }

    std::cout << "DESSINES " << poses << " CUBES " << 3 * poses << "\n";
    std::cout << (ecranUni ? "ECRAN UNI" : "ECRAN NORMAL") << "\n";
    return 0;
}
