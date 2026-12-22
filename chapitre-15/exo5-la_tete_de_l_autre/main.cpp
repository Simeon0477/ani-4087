#include <cmath>
#include <iostream>
#include <string>

namespace {

const double kPi = 3.14159265358979323846;

struct Vecteur {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

struct Quaternion {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    double w = 1.0;
};

// Le produit vectoriel p x q.
Vecteur Produit(const Vecteur &p, const Vecteur &q) {
    Vecteur r;
    r.x = p.y * q.z - p.z * q.y;
    r.y = p.z * q.x - p.x * q.z;
    r.z = p.x * q.y - p.y * q.x;
    return r;
}

// Tourne v par (x, y, z, w) : u = (x, y, z), c1 = u x v, c2 = u x c1, v' = v + 2 w c1 + 2 c2.
Vecteur Tourner(const Quaternion &q, const Vecteur &v) {
    Vecteur u;
    u.x = q.x;
    u.y = q.y;
    u.z = q.z;
    const Vecteur c1 = Produit(u, v);
    const Vecteur c2 = Produit(u, c1);
    Vecteur r;
    r.x = v.x + 2.0 * q.w * c1.x + 2.0 * c2.x;
    r.y = v.y + 2.0 * q.w * c1.y + 2.0 * c2.y;
    r.z = v.z + 2.0 * q.w * c1.z + 2.0 * c2.z;
    return r;
}

// L'avant et le haut apres rotation, chacun en milliemes entiers.
struct Resultat {
    long long avant[3] = { 0, 0, 0 };
    long long haut[3] = { 0, 0, 0 };
};

Resultat Evaluer(const Quaternion &q) {
    Vecteur avantRepos;
    avantRepos.z = -1.0;
    Vecteur hautRepos;
    hautRepos.y = 1.0;
    const Vecteur a = Tourner(q, avantRepos);
    const Vecteur h = Tourner(q, hautRepos);
    Resultat r;
    r.avant[0] = std::llround(a.x * 1000.0);
    r.avant[1] = std::llround(a.y * 1000.0);
    r.avant[2] = std::llround(a.z * 1000.0);
    r.haut[0] = std::llround(h.x * 1000.0);
    r.haut[1] = std::llround(h.y * 1000.0);
    r.haut[2] = std::llround(h.z * 1000.0);
    return r;
}

bool Egaux(const long long a[3], const long long b[3]) {
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}

void Afficher(int i, const char *etiquette, const Resultat &r) {
    std::cout << i << " " << etiquette << " " << r.avant[0] << " " << r.avant[1] << " "
              << r.avant[2] << " " << r.haut[0] << " " << r.haut[1] << " " << r.haut[2];
}

}  // namespace

int main() {
    std::string ordre;
    std::cin >> ordre;
    int n = 0;
    std::cin >> n;

    int erreurs = 0;
    for (int i = 1; i <= n; ++i) {
        long long lacet = 0;
        long long tangage = 0;
        std::cin >> lacet >> tangage;

        // Le quaternion envoye, a partir des moities des angles.
        const double ha = static_cast<double>(lacet) * kPi / 180.0 / 2.0;
        const double hb = static_cast<double>(tangage) * kPi / 180.0 / 2.0;
        Quaternion envoye;
        envoye.x = std::cos(ha) * std::sin(hb);
        envoye.y = std::sin(ha) * std::cos(hb);
        envoye.z = -std::sin(ha) * std::sin(hb);
        envoye.w = std::cos(ha) * std::cos(hb);

        // Il voyage dans l'ordre x y z w ; le recepteur le relit dans l'ordre demande.
        Quaternion recu = envoye;
        if (ordre == "WXYZ") {
            recu.w = envoye.x;
            recu.x = envoye.y;
            recu.y = envoye.z;
            recu.z = envoye.w;
        }

        const Resultat re = Evaluer(envoye);
        const Resultat rr = Evaluer(recu);
        const bool avantJuste = Egaux(re.avant, rr.avant);
        const bool hautJuste = Egaux(re.haut, rr.haut);
        const char *verdict = "JUSTE";
        if (!avantJuste) {
            verdict = "FAUX";
        } else if (!hautJuste) {
            verdict = "RENVERSE";
        }
        if (!avantJuste || !hautJuste) {
            ++erreurs;
        }

        Afficher(i, "ENVOYE", re);
        std::cout << "\n";
        Afficher(i, "RECU", rr);
        std::cout << " " << verdict << "\n";
    }

    std::cout << "ERREURS " << erreurs << " SUR " << n << "\n";
    return 0;
}
