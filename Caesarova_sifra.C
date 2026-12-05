#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Chyba: Nespravny pocet argumentov.\n");
        return 1;
    }

    char *s = argv[1];
    int i = 0;
    int znamienko = 1;
    long posun = 0;

    if (s[0] == '\0') {
        fprintf(stderr, "Chyba: Prazdny posun.\n");
        return 1;
    }
    if (s[i] == '-') {
        znamienko = -1;
        i++;
    } else if (s[i] == '+') {
        i++;
    }
    if (s[i] == '\0') {
        fprintf(stderr, "Chyba: Neplatny posun.\n");
        return 1;
    }

    for (; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9') {
            fprintf(stderr, "Chyba: Posun obsahuje neplatny znak.\n");
            return 1;
        }
        posun = posun * 10 + (s[i] - '0');
        if (posun * znamienko < -1000000 || posun * znamienko > 1000000) {
            fprintf(stderr, "Chyba: Posun je mimo rozsahu.\n");
            return 1;
        }
    }

    int k = (int)((posun * znamienko) % 26);
    if (k < 0) {
        k += 26;
    }

    for (i = 0; argv[2][i] != '\0'; i++) {
        unsigned char c = (unsigned char)argv[2][i];

        if (c >= 'A' && c <= 'Z') {
            c = (unsigned char)('A' + (c - 'A' + k) % 26);
        } else if (c >= 'a' && c <= 'z') {
            c = (unsigned char)('a' + (c - 'a' + k) % 26);
        }

        putchar(c);
    }

    putchar('\n');
    return 0;
}