#include <iostream>
#include <string>

namespace {

// Le rapport a / b avec deux chiffres apres le point, arrondi au plus proche, en entiers.
std::string Rapport(long long a, long long b) {
    if (b == 0) {
        return "0.00";
    }
    const long long centiemes = (a * 200 + b) / (2 * b);
    std::string reste = std::to_string(centiemes % 100);
    if (reste.size() < 2) {
        reste = "0" + reste;
    }
    return std::to_string(centiemes / 100) + "." + reste;
}

}  // namespace

int main() {
    long long frequence = 0;
    std::cin >> frequence;
    long long tailleDebug = 0;
    long long tailleRelease = 0;
    std::cin >> tailleDebug >> tailleRelease;
    long long demarrageDebug = 0;
    long long demarrageRelease = 0;
    std::cin >> demarrageDebug >> demarrageRelease;
    int n = 0;
    std::cin >> n;

    long long sommeDebug = 0;
    long long sommeRelease = 0;
    int faussesAlertes = 0;
    int vraisProblemes = 0;

    for (int i = 1; i <= n; ++i) {
        long long d = 0;      // dixiemes de milliseconde, en mise au point
        long long r = 0;      // dixiemes de milliseconde, en livrable
        std::cin >> d >> r;
        sommeDebug += d;
        sommeRelease += r;

        // Une image tient dans le budget si t x F <= 10000, en entiers.
        const bool debugTient = (d * frequence <= 10000);
        const bool releaseTient = (r * frequence <= 10000);
        const char *verdict = "A_VERIFIER";
        if (debugTient && releaseTient) {
            verdict = "RIEN";
        } else if (releaseTient) {
            verdict = "FAUSSE_ALERTE";
            ++faussesAlertes;
        } else if (!debugTient) {
            verdict = "VRAI_PROBLEME";
        }
        if (!releaseTient) {
            ++vraisProblemes;
        }
        std::cout << i << " " << (debugTient ? "OK" : "TROP") << " "
                  << (releaseTient ? "OK" : "TROP") << " " << verdict << "\n";
    }

    std::cout << "TAILLE " << Rapport(tailleDebug, tailleRelease) << "\n";
    std::cout << "DEMARRAGE " << Rapport(demarrageDebug, demarrageRelease) << "\n";
    if (n > 0) {
        // Le rapport des images se calcule sur les sommes, pas en moyenne de rapports.
        std::cout << "IMAGE " << Rapport(sommeDebug, sommeRelease) << "\n";
    }
    std::cout << "FAUSSES_ALERTES " << faussesAlertes << " VRAIS_PROBLEMES " << vraisProblemes
              << "\n";
    return 0;
}
