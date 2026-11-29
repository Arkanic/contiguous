#include <stdio.h>
#include <stdlib.h>
#include "fileparse.h"
#include "tokenfile.h"
#include "toktrie.h"

int main(void) {
    FILE *fp = fopen("./bruh.txt", "r");
    struct tk_tokenmap *map = tk_readfile(fp);
    tkt_print(&map->toktrie);
    tk_free(map);
    fclose(fp);

    return 0;
}