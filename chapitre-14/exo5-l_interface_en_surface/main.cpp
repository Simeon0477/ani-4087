#include <iostream>

int main() {
    long long cx = 0;
    long long cy = 0;
    long long zp = 0;
    long long largeur = 0;
    long long hauteur = 0;
    std::cin >> cx >> cy >> zp >> largeur >> hauteur;
    long long colonnes = 0;
    long long lignes = 0;
    std::cin >> colonnes >> lignes;
    int nbRayons = 0;
    std::cin >> nbRayons;

    int touches = 0;
    for (int i = 1; i <= nbRayons; ++i) {
        long long ox = 0;
        long long oy = 0;
        long long oz = 0;
        long long dx = 0;
        long long dy = 0;
        long long dz = 0;
        std::cin >> ox >> oy >> oz >> dx >> dy >> dz;

        // Les trois refus, dans l'ordre, avant tout calcul.
        if (oz <= zp) {
            std::cout << i << " DOS\n";
            continue;
        }
        if (dz == 0) {
            std::cout << i << " PARALLELE\n";
            continue;
        }
        if (dz > 0) {
            std::cout << i << " OPPOSE\n";
            continue;
        }

        // Le point touche, calcule en nombres a virgule.
        const double t = static_cast<double>(zp - oz) / static_cast<double>(dz);
        const double x = static_cast<double>(ox) + t * static_cast<double>(dx);
        const double y = static_cast<double>(oy) + t * static_cast<double>(dy);

        // u va de 0 au bord gauche a 1 au bord droit ; v va de 0 en haut a 1 en bas.
        const double gauche = static_cast<double>(cx) - static_cast<double>(largeur) / 2.0;
        const double haut = static_cast<double>(cy) + static_cast<double>(hauteur) / 2.0;
        const double u = (x - gauche) / static_cast<double>(largeur);
        const double v = (haut - y) / static_cast<double>(hauteur);
        if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
            std::cout << i << " HORS\n";
            continue;
        }

        // Les pixels se comptent depuis le coin en haut a gauche.
        const long long colonne = static_cast<long long>(u * static_cast<double>(colonnes));
        const long long ligne = static_cast<long long>(v * static_cast<double>(lignes));
        std::cout << i << " PIXEL " << colonne << " " << ligne << "\n";
        ++touches;
    }

    std::cout << "TOUCHES " << touches << " SUR " << nbRayons << "\n";
    return 0;
}
