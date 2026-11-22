#include <iostream>

namespace {

// La droite de la tete, vue de dessus en (x, z), pour un lacet de 0, 1, 2 puis 3 quarts de tour.
const long long kDroite[4][2] = { { 1, 0 }, { 0, -1 }, { -1, 0 }, { 0, 1 } };

} // namespace

int main() {
    long long hz = 0;
    long long ipd = 0;       // l'ecart entre les yeux, en millimetres, un entier pair
    long long nbImages = 0;
    std::cin >> hz >> ipd >> nbImages;

    long long x = 0;
    long long y = 0;
    long long z = 0;
    long long k0 = 0;        // lacet de depart, en quarts de tour
    long long dk = 0;        // pas de lacet par image
    long long vx = 0;        // pas en x par image
    std::cin >> x >> y >> z >> k0 >> dk >> vx;

    // La periode, en nanosecondes entieres ; 72 si hz vaut 1 ou moins.
    const long long cadence = (hz <= 1) ? 72 : hz;
    const long long periode = 1000000000LL / cadence;
    std::cout << "PERIODE " << periode << "\n";

    const long long demi = ipd / 2;
    for (long long t = 1; t <= nbImages; ++t) {
        // Tout est scripte : aucune lecture de l'horloge ni d'une entree.
        const long long k = (((k0 + (t - 1) * dk) % 4) + 4) % 4;
        const long long tx = x + (t - 1) * vx;
        const long long dx = kDroite[k][0];
        const long long dz = kDroite[k][1];

        const long long gx = tx - demi * dx;     // l'oeil gauche : la tete moins ipd / 2 fois la droite
        const long long gz = z - demi * dz;
        const long long ex = tx + demi * dx;     // l'oeil droit : la tete plus ipd / 2 fois la droite
        const long long ez = z + demi * dz;

        std::cout << t << " G " << gx << " " << y << " " << gz
                  << " D " << ex << " " << y << " " << ez
                  << " I " << t * periode << "\n";    // l'horloge scriptee : t x periode
    }
    return 0;
}
