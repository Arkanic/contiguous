#ifndef TOKENFILE_H
#define TOKENFILE_H

#include <stdint.h>
#include "fileparse.h"
#include "token.h"
#include "toktrie.h"


struct tk_tokenmap {
    uint16_t tokencount;
    // pointer rather than direct store, so that extra space isnt allocated if less tokens are used, should be sorted by id
    struct tk_token *tokens[65536];
    struct tkt_node toktrie; // root token node for reverse parsing
};

struct tk_tokenmap *tk_readfile(FILE *fp);

#endif