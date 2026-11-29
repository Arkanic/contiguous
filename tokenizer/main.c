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

    FILE *input = fopen("./source.txt", "rb");
    fseek(input, 0, SEEK_END);
    size_t input_length = (size_t)ftell(input);
    rewind(input);

    unsigned char *input_bytes = malloc(input_length);
    fread(input_bytes, 1, input_length, input);
    fclose(input);

    jn_tokenize(map, input_bytes, input_length, 1000);
    free(input_bytes);

    FILE *tkm = fopen("./bruh.tkm", "w");
    tk_writefile(tkm, map);
    fclose(tkm);

    tk_free(map);

    return 0;
}