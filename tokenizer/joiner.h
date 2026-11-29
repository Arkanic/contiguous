#ifndef JOINER_H
#define JOINER_H

#include "tokenfile.h"

uint16_t *jn_findmostusedpair(struct tk_tokenmap *map, FILE *input);
struct tk_tokenmap *jn_initbase(void);
void jn_tokenize(struct tk_tokenmap *map, FILE *input, uint16_t repetitions);

#endif