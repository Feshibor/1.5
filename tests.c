#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

void write_temp_file(const char *filename, const char *content) {
    FILE *f = fopen(filename, "w");
    assert(f != NULL);
    fputs(content, f);
    fclose(f);
}

char *read_file(const char *filename) {
    FILE *f = fopen(filename, "r");
    assert(f != NULL);
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *buf = malloc(size + 1);
    assert(buf != NULL);
    fread(buf, 1, size, f);
    buf[size] = '\0';
    fclose(f);
    return buf;
}

void test_dflag() {
    const char *input = "abc123xyz456\n";
    const char *expected = "abcxyz\n";
    write_temp_file("temp_in.txt", input);

    FILE *in = fopen("temp_in.txt", "r");
    FILE *out = fopen("temp_out.txt", "w");
    dflag(in, out);
    fclose(in);
    fclose(out);

    char *result = read_file("temp_out.txt");
    assert(strcmp(result, expected) == 0);
    free(result);
}

void test_iflag() {
    const char *input = "abc123xyz";
    const char *expected = "6"; // a,b,c,x,y,z → всего 6 латинских букв
    write_temp_file("temp_in.txt", input);

    FILE *in = fopen("temp_in.txt", "r");
    FILE *out = fopen("temp_out.txt", "w");
    iflag(in, out);
    fclose(in);
    fclose(out);

    char *result = read_file("temp_out.txt");

    // функция теперь не добавляет \n в конце, поэтому можно сравнивать напрямую
    assert(strcmp(result, expected) == 0);
    free(result);
}


void test_sflag() {
    const char *input = "abc123!@#"; // 3 спецсимвола ! @ #
    const char *expected = "3";

    write_temp_file("temp_in.txt", input);

    FILE *in = fopen("temp_in.txt", "r");
    FILE *out = fopen("temp_out.txt", "w");
    sflag(in, out);
    fclose(in);
    fclose(out);

    char *result = read_file("temp_out.txt");

    // Убираем все \n перед сравнением
    for (int i = 0; result[i]; i++)
        if (result[i] == '\n') result[i] = '\0';

    assert(strcmp(result, expected) == 0);

    free(result);

    printf("sflag test passed!\n");
}

void test_aflag() {
    const char *input = "abc123";
    const char *expected = "616263123";
    write_temp_file("temp_in.txt", input);

    FILE *in = fopen("temp_in.txt", "r");
    FILE *out = fopen("temp_out.txt", "w");
    aflag(in, out);
    fclose(in);
    fclose(out);

    char *result = read_file("temp_out.txt");
    assert(strcmp(result, expected) == 0);
    free(result);
}

int main() {
    test_dflag();
    test_iflag();
    test_sflag();
    test_aflag();

    printf("All file-based flag tests passed!\n");
    return 0;
}
