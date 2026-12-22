#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

namespace {

struct Pose {
    long long t = 0;
    long long x = 0;
    long long lacet = 0;
};

struct Lissee {
    double x = 0.0;
    double lacet = 0.0;
};

// Ramene un lacet entre 0 et 360.
double Ramener(double l) {
    double r = std::fmod(l, 360.0);
    if (r < 0.0) {
        r += 360.0;
    }
    return r;
}

Lissee Lisser(const std::vector<Pose> &poses, long long u) {
    Lissee r;
    const Pose &premiere = poses.front();
    const Pose &derniere = poses.back();
    if (u <= premiere.t) {
        r.x = static_cast<double>(premiere.x);
        r.lacet = static_cast<double>(premiere.lacet);
        return r;
    }
    if (u >= derniere.t) {
        r.x = static_cast<double>(derniere.x);
        r.lacet = static_cast<double>(derniere.lacet);
        return r;
    }
    // Les deux poses A et B qui se suivent, avec tA <= u < tB.
    std::size_t a = 0;
    for (std::size_t i = 0; i + 1 < poses.size(); ++i) {
        if (poses[i].t <= u) {
            a = i;
        }
    }
    const Pose &pa = poses[a];
    const Pose &pb = poses[a + 1];
    const double f = static_cast<double>(u - pa.t) / static_cast<double>(pb.t - pa.t);
    r.x = static_cast<double>(pa.x) + f * static_cast<double>(pb.x - pa.x);
    // Le lacet passe par le chemin le plus court.
    const long long ecartBrut = ((pb.lacet - pa.lacet + 540) % 360 + 360) % 360;
    const double e = static_cast<double>(ecartBrut - 180);
    r.lacet = Ramener(static_cast<double>(pa.lacet) + f * e);
    return r;
}

}  // namespace

int main() {
    int n = 0;
    std::cin >> n;
    std::vector<Pose> poses(static_cast<std::size_t>(n));
    for (Pose &p : poses) {
        std::cin >> p.t >> p.x >> p.lacet;
    }
    int m = 0;
    std::cin >> m;

    std::cout << std::fixed << std::setprecision(1);
    bool premier = true;
    double brutPrecedent = 0.0;
    double lissePrecedent = 0.0;
    double sautBrut = 0.0;
    double sautLisse = 0.0;

    for (int i = 0; i < m; ++i) {
        long long u = 0;
        std::cin >> u;

        // BRUT : la derniere pose recue a l'instant u, ou la premiere s'il n'y en a aucune.
        std::size_t index = 0;
        for (std::size_t j = 0; j < poses.size(); ++j) {
            if (poses[j].t <= u) {
                index = j;
            }
        }
        const Pose &brut = poses[index];
        const Lissee lisse = Lisser(poses, u);

        if (!premier) {
            sautBrut = std::max(sautBrut, std::fabs(static_cast<double>(brut.x) - brutPrecedent));
            sautLisse = std::max(sautLisse, std::fabs(lisse.x - lissePrecedent));
        }
        premier = false;
        brutPrecedent = static_cast<double>(brut.x);
        lissePrecedent = lisse.x;

        std::cout << u << " BRUT " << brut.x << " " << brut.lacet << " LISSE " << lisse.x << " "
                  << lisse.lacet << "\n";
    }

    std::cout << "SAUT_MAX BRUT " << sautBrut << " LISSE " << sautLisse << "\n";
    return 0;
}
