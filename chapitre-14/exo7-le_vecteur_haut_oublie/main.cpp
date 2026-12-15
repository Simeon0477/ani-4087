#include <iostream>

namespace {

struct Vecteur {
    long long x = 0;
    long long y = 0;
    long long z = 0;
};

long long Scalaire(const Vecteur &a, const Vecteur &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// La droite est le produit vectoriel avant x haut, dans cet ordre.
Vecteur Produit(const Vecteur &f, const Vecteur &u) {
    Vecteur r;
    r.x = f.y * u.z - f.z * u.y;
    r.y = f.z * u.x - f.x * u.z;
    r.z = f.x * u.y - f.y * u.x;
    return r;
}

bool Nul(const Vecteur &v) {
    return v.x == 0 && v.y == 0 && v.z == 0;
}

}  // namespace

int main() {
    int nbAuditeurs = 0;
    std::cin >> nbAuditeurs;

    int incomplets = 0;
    for (int i = 1; i <= nbAuditeurs; ++i) {
        Vecteur avant;
        Vecteur haut;
        Vecteur source;
        std::cin >> avant.x >> avant.y >> avant.z;
        std::cin >> haut.x >> haut.y >> haut.z;
        std::cin >> source.x >> source.y >> source.z;

        const Vecteur droite = Produit(avant, haut);
        const char *cote = "SANS_DROITE";
        if (!Nul(droite)) {
            const long long r = Scalaire(source, droite);
            cote = "MILIEU";
            if (r > 0) {
                cote = "DROITE";
            } else if (r < 0) {
                cote = "GAUCHE";
            }
        }

        const char *vertical = "INCONNU";
        if (!Nul(haut)) {
            const long long u = Scalaire(source, haut);
            vertical = "NIVEAU";
            if (u > 0) {
                vertical = "DESSUS";
            } else if (u < 0) {
                vertical = "DESSOUS";
            }
        }

        const long long f = Scalaire(source, avant);
        const char *devant = "TRAVERS";
        if (f > 0) {
            devant = "DEVANT";
        } else if (f < 0) {
            devant = "DERRIERE";
        }

        // Un auditeur est incomplet une seule fois, si sa droite ou son haut est nul.
        if (Nul(droite) || Nul(haut)) {
            ++incomplets;
        }
        std::cout << i << " " << cote << " " << vertical << " " << devant << "\n";
    }

    std::cout << "INCOMPLETS " << incomplets << " SUR " << nbAuditeurs << "\n";
    return 0;
}
