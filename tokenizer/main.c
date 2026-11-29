#include <stdio.h>
#include <stdlib.h>
#include "fileparse.h"

int main(void) {
    FILE *fp = fopen("./bruh.txt", "w");

    uint16_t input = 1234;
    fp_writenum(fp, input);
    fclose(fp);

    fp = fopen("./bruh.txt", "r");
    uint16_t num;
    fp_readnum(fp, &num);

    printf("%d\n", num);

    return 0;
}