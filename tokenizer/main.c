#include <stdio.h>
#include <stdlib.h>
#include "fileparse.h"

int main(void) {
    FILE *fp = fopen("./bruh.txt", "r");

    struct sstr *hi = ss_readfile(fp);
    struct sstr *bob = ss_readfile(fp);

    char *one = ss_tostr(hi);
    char *two = ss_tostr(bob);
    printf("%s %s\n", one, two);
    
    free(one);
    free(two);

    fclose(fp);
    ss_free(hi);
    ss_free(bob);

    return 0;
}