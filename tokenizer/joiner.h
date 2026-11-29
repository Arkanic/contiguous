#ifndef JOINER_H
#define JOINER_H

#include <stddef.h>
#include "tokenfile.h"

uint16_t *jn_findmostusedpair(struct tk_tokenmap *map, const unsigned char *input, size_t input_length);
struct tk_tokenmap *jn_initbase(void);
void jn_tokenize(struct tk_tokenmap *map, const unsigned char *input, size_t input_length, uint16_t repetitions);

#endif