#include <iostream>
#include <string>

int main() {
    int n = 0;
    std::cin >> n;

    long long total = 0;
    long long gain = 0;
    int listes = 0;

    for (int i = 0; i < n; ++i) {
        std::string chemin;
        std::string type;
        long long octets = 0;
        std::cin >> chemin >> octets >> type;

        long long livree = 0;
        long long employee = 0;
        std::string config;
        if (type == "TEXTURE") {
            std::cin >> livree >> employee;
        } else if (type == "EXECUTABLE") {
            std::cin >> config;
        }
        total += octets;

        // Seuls les fichiers de plus de 102400 octets sont listes.
        if (octets <= 102400) {
            continue;
        }
        ++listes;
        std::cout << chemin << " " << octets << " ";
        if (type == "TEXTURE") {
            if (livree > employee) {
                // Une texture deux fois trop large en cote pese quatre fois trop.
                const long long r = (livree / employee) * (livree / employee);
                std::cout << "REDUIRE " << r << "\n";
                gain += octets - octets / r;
            } else {
                std::cout << "NECESSAIRE\n";
            }
        } else if (type == "EXECUTABLE") {
            std::cout << (config == "Debug" ? "REFAIRE_EN_RELEASE" : "NECESSAIRE") << "\n";
        } else {
            std::cout << "A_JUSTIFIER\n";
        }
    }

    if (listes == 0) {
        std::cout << "AUCUN\n";
    }
    std::cout << "TOTAL " << total << "\n";
    std::cout << "GAIN " << gain << "\n";
    std::cout << "APRES " << total - gain << "\n";
    return 0;
}
