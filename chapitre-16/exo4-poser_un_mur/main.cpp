#include <iostream>
#include <string>
#include <vector>

namespace {

struct Mur {
    long long id = 0;
    long long x1 = 0;
    long long z1 = 0;
    long long x2 = 0;
    long long z2 = 0;
};

}  // namespace

int main() {
    int n = 0;
    std::cin >> n;

    std::vector<Mur> faites;       // les murs du lieu, dans l'ordre ou ils ont ete poses
    std::vector<Mur> defaites;
    long long dernierId = 0;       // un identifiant donne n'est jamais redonne
    int bouton = 0;                // le bouton vaut 0 avant la premiere image
    long long coinX = 0;
    long long coinZ = 0;
    long long courantX = 0;
    long long courantZ = 0;

    for (int t = 1; t <= n; ++t) {
        std::string premier;
        std::cin >> premier;
        const char *phase = "VISEE";

        if (premier == "ANNULER") {
            phase = "REFUSE";
            if (!faites.empty()) {
                defaites.push_back(faites.back());
                faites.pop_back();
                phase = "ANNULE";
            }
        } else if (premier == "REFAIRE") {
            phase = "REFUSE";
            if (!defaites.empty()) {
                faites.push_back(defaites.back());
                defaites.pop_back();
                phase = "REFAIT";
            }
        } else {
            const int b = std::stoi(premier);
            long long x = 0;
            long long z = 0;
            std::cin >> x >> z;
            if (b == 1 && bouton == 0) {
                coinX = x;
                coinZ = z;
                courantX = x;
                courantZ = z;
                phase = "DEBUT";
            } else if (b == 1) {
                courantX = x;           // rien n'est cree pendant l'apercu
                courantZ = z;
                phase = "APERCU";
            } else if (bouton == 1) {
                // Au relachement, le point de cette image ne compte pas.
                const long long dx = courantX - coinX;
                const long long dz = courantZ - coinZ;
                if (dx * dx + dz * dz < 100) {
                    phase = "TROP_COURT";
                } else {
                    Mur m;
                    m.id = ++dernierId;
                    m.x1 = coinX;
                    m.z1 = coinZ;
                    m.x2 = courantX;
                    m.z2 = courantZ;
                    faites.push_back(m);
                    defaites.clear();
                    phase = "POSE";
                }
            }
            bouton = b;
        }
        std::cout << t << " " << phase << " " << faites.size() << " " << faites.size() << " "
                  << defaites.size() << "\n";
    }

    // Les identifiants de la pile "faites" sont croissants : c'est l'ordre du lieu.
    if (faites.empty()) {
        std::cout << "AUCUN\n";
    }
    for (const Mur &m : faites) {
        std::cout << "MUR " << m.id << " " << m.x1 << " " << m.z1 << " " << m.x2 << " " << m.z2
                  << "\n";
    }
    return 0;
}
