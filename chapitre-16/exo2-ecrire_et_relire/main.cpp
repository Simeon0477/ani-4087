#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

// Ecrit un float comme dans un fichier, avec k chiffres significatifs.
std::string Ecrire(float v, int k) {
    char texte[64];
    std::snprintf(texte, sizeof(texte), "%.*g", k, static_cast<double>(v));
    return texte;
}

}  // namespace

int main() {
    int n = 0;
    std::cin >> n;

    int perdus[2] = { 0, 0 };
    int differents[2] = { 0, 0 };
    const int chiffres[2] = { 6, 9 };

    for (int i = 1; i <= n; ++i) {
        std::string nombre;
        std::cin >> nombre;
        const float v = std::strtof(nombre.c_str(), nullptr);

        std::cout << i;
        for (int c = 0; c < 2; ++c) {
            const std::string t1 = Ecrire(v, chiffres[c]);      // le premier fichier
            const float r = std::strtof(t1.c_str(), nullptr);   // relu en float, pas en double
            const std::string t2 = Ecrire(r, chiffres[c]);      // le second fichier
            const bool garde = (r == v);
            const bool meme = (t1 == t2);
            if (!garde) {
                ++perdus[c];
            }
            if (!meme) {
                ++differents[c];
            }
            std::cout << " " << t1 << " " << (garde ? "GARDE" : "PERDU") << " "
                      << (meme ? "MEME" : "DIFFERENT");
        }
        std::cout << "\n";
    }

    std::cout << "SIX PERDUS " << perdus[0] << " DIFFERENTS " << differents[0] << "\n";
    std::cout << "NEUF PERDUS " << perdus[1] << " DIFFERENTS " << differents[1] << "\n";
    return 0;
}
