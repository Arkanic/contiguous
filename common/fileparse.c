#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "fileparse.h"

struct sstr *ss_create(uint16_t len, char *content) {
    struct sstr *s = malloc(sizeof(struct sstr) + (sizeof(char) * len));
    if(s == NULL) return NULL;

    s->len = len;
    s->content = (char *)(s + 1);
    memcpy(s->content, content, len);

    return s;
}

void ss_free(struct sstr *s) {
    free(s);
}

struct sstr *ss_fromstr(char *str) {
    return ss_create(strlen(str), str);
}

char *ss_tostr(struct sstr *s) {
    char *str = malloc(sizeof(char) * (s->len + 1));
    memcpy(str, s->content, s->len);
    *(str + s->len) = '\0';

    return str;
}

void ss_print(struct sstr *s) {
    for(uint16_t i = 0; i < s->len; i++) {
        printf("%c", s->content[i]);
    }
}

/// file stuff

struct sstr *ss_readfile(FILE *fp) {
    // first get length
    unsigned char bytes[2];
    if(fread(bytes, sizeof(bytes), 1, fp) != 1) return NULL;
    uint16_t len = (unsigned int)bytes[0] | (unsigned int)(bytes[1] << 8);
    
    // now copy over
    struct sstr *s = malloc(sizeof(struct sstr) + (sizeof(char) * len));
    if(s == NULL) return NULL;

    s->len = len;
    s->content = (char *)(s + 1);
    for(uint16_t i = 0; i < len; i++) {
        int c = fgetc(fp);
        if(c == EOF) {
            free(s);
            return NULL;
        }
        *(s->content + i) = c;
    }

    return s;
}

void ss_writefile(FILE *fp, struct sstr *s) {
    unsigned char bytes[2];
    bytes[0] = s->len & 0xff;
    bytes[1] = (s->len >> 8) & 0xff;

    fwrite(bytes, 1, 2, fp);
    fwrite(s->content, 1, s->len, fp);
}

int fp_readnum_s(FILE *fp, void *value, size_t size) {
    unsigned char *bytes = value;

    for (size_t i = 0; i < size; i++) {
        int byte = fgetc(fp);
        if (byte == EOF) return 0;
        bytes[i] = (unsigned char)byte;
    }

    return 1;
}

void fp_writenum_s(FILE *fp, const void *value, size_t size) {
    const unsigned char *bytes = value;

    for (size_t i = 0; i < size; i++) {
        fputc(bytes[i], fp);
    }
}
