#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

namespace {

struct Point {
    long long x = 0;
    long long z = 0;
};

struct Mur {
    Point a;
    Point b;
};

long long Croix(const Point &a, const Point &b, const Point &c) {
    return (b.x - a.x) * (c.z - a.z) - (b.z - a.z) * (c.x - a.x);
}

// Le point c, deja aligne avec a et b, est-il entre a et b (bouts compris) ?
bool DansLaBoite(const Point &a, const Point &b, const Point &c) {
    const bool enX = c.x >= std::min(a.x, b.x) && c.x <= std::max(a.x, b.x);
    const bool enZ = c.z >= std::min(a.z, b.z) && c.z <= std::max(a.z, b.z);
    return enX && enZ;
}

bool Opposes(long long u, long long v) {
    return (u > 0 && v < 0) || (u < 0 && v > 0);
}

// Deux segments se coupent ou se touchent, meme par un bout, meme alignes.
bool Coupe(const Point &p1, const Point &p2, const Point &q1, const Point &q2) {
    const long long d1 = Croix(q1, q2, p1);
    const long long d2 = Croix(q1, q2, p2);
    const long long d3 = Croix(p1, p2, q1);
    const long long d4 = Croix(p1, p2, q2);
    if (Opposes(d1, d2) && Opposes(d3, d4)) {
        return true;
    }
    if (d1 == 0 && DansLaBoite(q1, q2, p1)) {
        return true;
    }
    if (d2 == 0 && DansLaBoite(q1, q2, p2)) {
        return true;
    }
    if (d3 == 0 && DansLaBoite(p1, p2, q1)) {
        return true;
    }
    if (d4 == 0 && DansLaBoite(p1, p2, q2)) {
        return true;
    }
    return false;
}

bool Bloque(const Point &auditeur, const Point &cible, const std::vector<Mur> &murs) {
    for (const Mur &m : murs) {
        if (Coupe(auditeur, cible, m.a, m.b)) {
            return true;
        }
    }
    return false;
}

long long Absolu(long long v) {
    return (v < 0) ? -v : v;
}

}  // namespace

int main() {
    long long ecart = 0;
    Point source;
    std::cin >> ecart >> source.x >> source.z;
    int nbMurs = 0;
    std::cin >> nbMurs;
    std::vector<Mur> murs(static_cast<std::size_t>(nbMurs));
    for (Mur &m : murs) {
        std::cin >> m.a.x >> m.a.z >> m.b.x >> m.b.z;
    }
    int nbPositions = 0;
    std::cin >> nbPositions;

    // Trois cibles : la source, puis la source decalee en x, puis en z.
    Point cibles[3];
    cibles[0] = source;
    cibles[1].x = source.x + ecart;
    cibles[1].z = source.z;
    cibles[2].x = source.x;
    cibles[2].z = source.z + ecart;

    long long sautUn = 0;
    long long sautTrois = 0;
    long long precedentUn = 0;
    long long precedentTrois = 0;

    for (int i = 1; i <= nbPositions; ++i) {
        Point auditeur;
        std::cin >> auditeur.x >> auditeur.z;

        const int b1 = Bloque(auditeur, cibles[0], murs) ? 1 : 0;
        int b3 = 0;
        for (const Point &cible : cibles) {
            if (Bloque(auditeur, cible, murs)) {
                ++b3;
            }
        }

        // En milliemes : le volume baisse de 70 % a occlusion pleine, la coupure de 90 %.
        const long long v1 = 1000 - 700 * b1;
        const long long c1 = 1000 - 900 * b1;
        const long long v3 = std::llround(1000.0 - 700.0 * b3 / 3.0);
        const long long c3 = 1000 - 300 * b3;

        if (i > 1) {
            sautUn = std::max(sautUn, Absolu(v1 - precedentUn));
            sautTrois = std::max(sautTrois, Absolu(v3 - precedentTrois));
        }
        precedentUn = v1;
        precedentTrois = v3;
        std::cout << i << " UN " << b1 << " " << v1 << " " << c1 << " TROIS " << b3 << " " << v3
                  << " " << c3 << "\n";
    }

    std::cout << "SAUT_MAX UN " << sautUn << " TROIS " << sautTrois << "\n";
    return 0;
}
