#include <iostream>

namespace {

bool DansLaSalle(long long v, long long demiCote) {
    return v >= -demiCote && v <= demiCote;
}

}  // namespace

int main() {
    long long demiCote = 0;
    std::cin >> demiCote;
    long long positionX = 0;
    long long positionZ = 0;
    std::cin >> positionX >> positionZ;
    int nbImages = 0;
    std::cin >> nbImages;

    bool tenue = false;          // la gachette etait-elle tenue a l'image d'avant ?
    bool viseValide = false;     // le point vise a la DERNIERE image tenue
    long long viseX = 0;
    long long viseZ = 0;
    int sauts = 0;

    for (int i = 1; i <= nbImages; ++i) {
        int gachette = 0;
        long long ox = 0;
        long long oy = 0;
        long long oz = 0;
        long long dx = 0;
        long long dy = 0;
        long long dz = 0;
        std::cin >> gachette >> ox >> oy >> oz >> dx >> dy >> dz;

        if (gachette == 1) {
            viseValide = false;
            if (dy < 0) {
                // La division se fait a la fin, tronquee vers zero, comme en C++.
                const long long x = ox + dx * oy / (-dy);
                const long long z = oz + dz * oy / (-dy);
                if (DansLaSalle(x, demiCote) && DansLaSalle(z, demiCote)) {
                    viseValide = true;
                    viseX = x;
                    viseZ = z;
                }
            }
            if (viseValide) {
                std::cout << i << " VISE " << viseX << " " << viseZ << "\n";
            } else {
                std::cout << i << " VISE HORS\n";
            }
            tenue = true;
        } else {
            if (tenue) {
                // Le relachement : on saute seulement si le dernier point vise est valide.
                if (viseValide) {
                    positionX = viseX;
                    positionZ = viseZ;
                    ++sauts;
                    std::cout << i << " SAUT " << positionX << " " << positionZ << "\n";
                } else {
                    std::cout << i << " ANNULE\n";
                }
            }
            tenue = false;
        }
    }

    std::cout << "POSITION " << positionX << " " << positionZ << "\n";
    std::cout << "SAUTS " << sauts << "\n";
    return 0;
}
