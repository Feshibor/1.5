#include "functions.h"
#include <stdio.h>

void dflag(FILE *in, FILE *out) {
    int c;
    while ((c = fgetc(in)) != EOF) {
        if (c < '0' || c > '9') {
            fputc(c, out);
        }
    }
}

void iflag(FILE *in, FILE *out) {
    int c;
    int count = 0;
    while ((c = fgetc(in)) != EOF) {
        if (c == '\n') {
            fprintf(out, "%d\n", count);
            count = 0;
        } else if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            count++;
        }
    }
    if (count > 0) {
        fprintf(out, "%d\n", count);
    }
}

void sflag(FILE *in, FILE *out) {
    int c;
    int count = 0;
    while ((c = fgetc(in)) != EOF) {
        if (c == '\n') {
            fprintf(out, "%d\n", count);
            count = 0;
        } else if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                     (c >= '0' && c <= '9') || c == ' ')) {
            count++;
        }
    }
    if (count > 0) {
        fprintf(out, "%d\n", count);
    }
}

void aflag(FILE *in, FILE *out) {
    int c;
    while ((c = fgetc(in)) != EOF) {
        if (c >= '0' && c <= '9') {
            fputc(c, out);
        } else {
            fprintf(out, "%X", c);
        }
    }
}
