#include <algorithm>
#include <iostream>

namespace {

// Ce que retient un recepteur de poses : le dernier paquet applique et ses statistiques.
struct Recepteur {
    bool aApplique = false;
    long long numero = 0;
    long long position = 0;
    int bonds = 0;
    long long reculMax = 0;
};

void Appliquer(Recepteur &r, long long numero, long long x) {
    if (r.aApplique) {
        if (numero < r.numero) {
            ++r.bonds;
        }
        r.reculMax = std::max(r.reculMax, r.position - x);
    }
    r.aApplique = true;
    r.numero = numero;
    r.position = x;
}

}  // namespace

int main() {
    int n = 0;
    std::cin >> n;

    Recepteur sans;
    Recepteur avec;
    int desordre = 0;
    int jetes = 0;
    bool premier = true;
    long long plusGrand = 0;

    for (int i = 1; i <= n; ++i) {
        long long numero = 0;
        long long x = 0;
        std::cin >> numero >> x;

        // Le desordre se mesure contre le plus grand numero recu avant ce paquet.
        if (!premier && numero < plusGrand) {
            ++desordre;
        }
        if (premier || numero > plusGrand) {
            plusGrand = numero;
        }
        premier = false;

        // SANS applique tout. AVEC jette un numero strictement inferieur au dernier applique.
        Appliquer(sans, numero, x);
        std::cout << i << " " << numero << " SANS " << x << " AVEC ";
        if (!avec.aApplique || numero >= avec.numero) {
            Appliquer(avec, numero, x);
            std::cout << x << "\n";
        } else {
            ++jetes;
            std::cout << "JETE\n";
        }
    }

    std::cout << "BONDS SANS " << sans.bonds << " AVEC " << avec.bonds << "\n";
    std::cout << "RECUL_MAX SANS " << sans.reculMax << " AVEC " << avec.reculMax << "\n";
    std::cout << "DESORDRE " << desordre << " SUR " << n << "\n";
    std::cout << "JETES " << jetes << "\n";
    return 0;
}
