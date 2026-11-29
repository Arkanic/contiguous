#ifndef FILEPARSE_H
#define FILEPARSE_H


#include <stdint.h>
#include <stdio.h>

struct sstr {
    uint16_t len;
    char *content;
};

/**
 * dynamic alloc
 * beware using this with c strings, as it will include null terminator in sstr which
 * may not be desired. Intended for raw blocks of chars, for strings use ss_fromstr instead.
 */
struct sstr *ss_create(uint16_t len, char *content);
void ss_free(struct sstr *s);

/**
 * create sstr from cstring. Note that this is dodgy to use as it stops at first null terminator.
 */
struct sstr *ss_fromstr(char *str);

/**
 * Ensure you free string after use
 */
char *ss_tostr(struct sstr *s);

/// from/to file

struct sstr *ss_readfile(FILE *fp);
void ss_writefile(FILE *fp, struct sstr *s);

#endif