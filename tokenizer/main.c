#include <stdio.h>
#include <stdlib.h>
#include "fileparse.h"
#include "tokenfile.h"
#include "toktrie.h"

int main(void) {
    struct tk_tokenmap *map = tk_blank();
    
    struct sstr *h = ss_fromstr("h");
    struct sstr *hi = ss_fromstr("hi");
    struct sstr *hilo = ss_fromstr("hilo");
    struct sstr *bob = ss_fromstr("bob");

    tk_addtoken(map, h);
    tk_addtoken(map, hilo);
    tk_addtoken(map, hi);
    tk_addtoken(map, bob);

    tkt_print(&map->toktrie);

    FILE *fp = fopen("./bruh.txt", "w");
    tk_writefile(fp, map);
    fclose(fp);

    tk_free(map);

    return 0;
}