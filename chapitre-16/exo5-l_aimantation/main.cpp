#include <cmath>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Mur {
    long long x1 = 0;
    long long z1 = 0;
    long long x2 = 0;
    long long z2 = 0;
};

// Le multiple de pas le plus proche ; a egalite, on s'eloigne de zero.
long long Aimanter(long long v, long long pas) {
    const long long absolu = (v < 0) ? -v : v;
    const long long multiple = (2 * absolu + pas) / (2 * pas) * pas;
    return (v < 0) ? -multiple : multiple;
}

long long RacineEntiere(long long n) {
    long long r = static_cast<long long>(std::sqrt(static_cast<double>(n)));
    while (r * r > n) {
        --r;
    }
    while ((r + 1) * (r + 1) <= n) {
        ++r;
    }
    return r;
}

}  // namespace

int main() {
    long long pas = 0;
    int n = 0;
    std::cin >> pas >> n;

    std::vector<Mur> murs(static_cast<std::size_t>(n));
    for (Mur &m : murs) {
        std::string mode;
        std::cin >> mode >> m.x1 >> m.z1 >> m.x2 >> m.z2;
        if (mode == "AIMANTE") {
            m.x1 = Aimanter(m.x1, pas);
            m.z1 = Aimanter(m.z1, pas);
            m.x2 = Aimanter(m.x2, pas);
            m.z2 = Aimanter(m.z2, pas);
        }
    }

    for (std::size_t i = 0; i < murs.size(); ++i) {
        const Mur &m = murs[i];
        std::cout << i + 1 << " " << m.x1 << " " << m.z1 << " " << m.x2 << " " << m.z2 << "\n";
    }

    // Les murs forment une boucle : la fin du dernier rejoint le debut du premier.
    int joints = 0;
    long long fenteMax = 0;
    for (std::size_t i = 0; i < murs.size(); ++i) {
        const Mur &suivant = murs[(i + 1) % murs.size()];
        const long long ex = suivant.x1 - murs[i].x2;
        const long long ez = suivant.z1 - murs[i].z2;
        if (ex == 0 && ez == 0) {
            ++joints;
        }
        const long long fente = RacineEntiere(ex * ex + ez * ez);
        if (fente > fenteMax) {
            fenteMax = fente;
        }
    }
    std::cout << "JOINTS " << joints << " SUR " << n << "\n";
    std::cout << "FENTE_MAX " << fenteMax << "\n";
    return 0;
}
