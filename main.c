#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

int main(int argc, char *argv[]) {
    if (argc != 3 && argc != 4) {
        printf("ARGUMENT ERROR\n");
        return 1;
    }

    char *flag = argv[1];
    char *input_path = argv[2];
    char *output_path = NULL;

    if (flag[0] != '-' && flag[0] != '/') {
        printf("FLAG ERROR\n");
        return 1;
    }

    if (flag[1] == 'n' && argc == 4) {
        output_path = argv[3];
    } else if (flag[1] != 'n' && argc == 3) {
        int len = 5 + strlen(input_path);
        output_path = malloc(len);
        if (!output_path) {
            printf("MEMORY ERROR\n");
            return 4;
        }
        snprintf(output_path, len, "out_%s", input_path);
    } else {
        printf("SIZE ARGUMENT ERROR\n");
        return 1;
    }

    FILE *in = fopen(input_path, "r");
    if (!in) {
        printf("ERROR OPEN INPUT FILE\n");
        if (flag[1] != 'n' && argc == 3) {
            free(output_path);
        }
        return 2;
    }

    FILE *out = fopen(output_path, "w");
    if (!out) {
        printf("ERROR OPEN OUTPUT FILE\n");
        fclose(in);
        if (flag[1] != 'n' && argc == 3) {
            free(output_path);
        }
        return 3;
    }

    if (flag[1] == 'd' || flag[2] == 'd') {
        dflag(in, out);
    } else if (flag[1] == 'i' || flag[2] == 'i') {
        iflag(in, out);
    } else if (flag[1] == 's' || flag[2] == 's') {
        sflag(in, out);
    } else if (flag[1] == 'a' || flag[2] == 'a') {
        aflag(in, out);
    }

    fclose(in);
    fclose(out);
    if (flag[1] != 'n' && argc == 3) {
        free(output_path);
    }
    return 0;
}
