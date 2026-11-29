#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

// format when stored in file:
// TKM <uint16 token count> <token count worth of serialized tokens>
// serialized token format:
// <uint16 id> <sstr>

/**
 * Read token map file
 */
struct tk_tokenmap *tk_readfile(FILE *fp) {
    char header[3];
    if(fread(header, 3, 1, fp) != 1) return NULL;
    // check file header
    if(header[0] != 'T' || header[1] != 'K' || header[2] != 'M') return NULL;

    
}