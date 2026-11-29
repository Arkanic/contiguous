#include <stdio.h>
#include <stdlib.h>
#include "fileparse.h"
#include "tokenfile.h"
#include "toktrie.h"
#include "joiner.h"

int main(void) {
    struct tk_tokenmap *map = tk_blank();
    for(uint16_t i = 0; i < 256; i++) {
        unsigned char c = (unsigned char)i;
        tk_addtoken(map, ss_create(1, &c));
    }

    FILE *input = fopen("./LICENSE", "r");
    jn_tokenize(map, input, 1000);
    fclose(input);

    FILE *tkm = fopen("./bruh.tkm", "w");
    tk_writefile(tkm, map);
    fclose(tkm);

    tk_free(map);

    return 0;
}