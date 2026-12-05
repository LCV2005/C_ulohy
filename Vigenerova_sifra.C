#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Chyba: Nespravny pocet argumentov.\n");
        return 1;
    }

    char *rezim = argv[1];
    int smer = 0;

    if (rezim[0] == 'e' && rezim[1] == 'n' && rezim[2] == 'c' && rezim[3] == '\0') {
        smer = 1;
    } else if (rezim[0] == 'd' && rezim[1] == 'e' && rezim[2] == 'c' && rezim[3] == '\0') {
        smer = -1;
    } else {
        fprintf(stderr, "Chyba: Neplatny rezim.\n");
        return 1;
    }

    char *kluc = argv[2];
    int dlzka_kluca = 0;

    if (kluc[0] == '\0') {
        fprintf(stderr, "Chyba: Kluc nesmie byt prazdny.\n");
        return 1;
    }

    while (kluc[dlzka_kluca] != '\0') {
        char z = kluc[dlzka_kluca];
        if (!((z >= 'A' && z <= 'Z') || (z >= 'a' && z <= 'z'))) {
            fprintf(stderr, "Chyba: Kluc smie obsahovat iba ASCII pismena.\n");
            return 1;
        }
        dlzka_kluca++;
    }

    int pozicia_kluca = 0;

    for (int i = 0; argv[3][i] != '\0'; i++) {
        unsigned char c = (unsigned char)argv[3][i];

        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            char z_kluca = kluc[pozicia_kluca];
            int posun;

            if (z_kluca >= 'A' && z_kluca <= 'Z') {
                posun = z_kluca - 'A';
            } else {
                posun = z_kluca - 'a';
            }

            int k = (smer * posun + 26) % 26;

            if (c >= 'A' && c <= 'Z') {
                c = (unsigned char)('A' + (c - 'A' + k) % 26);
            } else {
                c = (unsigned char)('a' + (c - 'a' + k) % 26);
            }

            pozicia_kluca = (pozicia_kluca + 1) % dlzka_kluca;
        }

        putchar(c);
    }

    putchar('\n');
    return 0;
}