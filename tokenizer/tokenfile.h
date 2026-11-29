#ifndef TOKENFILE_H
#define TOKENFILE_H

#include <stdint.h>
#include "fileparse.h"
#include "toktrie.h"


struct tk_tokenmap {
    uint16_t tokencount;
    // pointer rather than direct store, so that extra space isnt allocated if less tokens are used, should be sorted by id
    struct sstr *tokens[65536];
    struct tkt_node toktrie; // root token node for reverse parsing
};

struct tk_tokenmap *tk_readfile(FILE *fp);
void tk_writefile(FILE *fp, struct tk_tokenmap *map);
struct tk_tokenmap *tk_blank(void);
void tk_addtoken(struct tk_tokenmap *map, struct sstr *s);
void tk_free(struct tk_tokenmap *map);
void tk_joinaddtoken(struct tk_tokenmap *map, uint16_t before, uint16_t after);

#endif