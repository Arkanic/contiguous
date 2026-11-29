#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "tokenfile.h"
#include "fileparse.h"
#include "toktrie.h"

// format when stored in file:
// TKM <uint16 token count> <token count worth of serialized tokens>
// serialized token format:
// <sstr>

/**
 * Read token map file
 */
struct tk_tokenmap *tk_readfile(FILE *fp) {
    char header[3];
    if(fread(header, 3, 1, fp) != 1) return NULL;
    // check file header
    if(header[0] != 'T' || header[1] != 'K' || header[2] != 'M') return NULL;

    uint16_t token_count = 0;
    fp_readnum(fp, &token_count);
    if(token_count == 0) return NULL;

    struct tk_tokenmap *map = malloc(sizeof(struct tk_tokenmap));
    map->tokencount = token_count;
    tkt_init(&map->toktrie, NULL, -1);

    // now begin bulk token read
    for(uint16_t i = 0; i < token_count; i++) {
        struct sstr *token = ss_readfile(fp);
        if(token == NULL) return NULL; // memory leak but like this is an unrecoverable error anyway

        map->tokens[i] = token;
        
        struct tkt_node *current_node = &map->toktrie; // root node
        for(uint16_t j = 0; j < token->len; j++) {
            // now create tree depth up to the token, and create the token
            unsigned char subtoken = (unsigned char)token->content[j];
            struct tkt_node *next_node = current_node->children[subtoken];
            if(next_node == NULL) {
                next_node = tkt_create(NULL, -1);
                current_node->children[subtoken] = next_node;
            }

            current_node = next_node;
        }
        current_node->token = token; // set the token
        current_node->id = i;
    }

    return map;
}

/**
 * write map to file
 */
void tk_writefile(FILE *fp, struct tk_tokenmap *map) {
    fputc('T', fp);
    fputc('K', fp);
    fputc('M', fp);

    fp_writenum(fp, map->tokencount);
    for(uint16_t i = 0; i < map->tokencount; i++) {
        ss_writefile(fp, map->tokens[i]);
    }
}

/**
 * create empty token map
 */
struct tk_tokenmap *tk_blank(void) {
    struct tk_tokenmap *map = malloc(sizeof(struct tk_tokenmap));
    map->tokencount = 0;
    tkt_init(&map->toktrie, NULL, -1);

    return map;
}

void tk_addtoken(struct tk_tokenmap *map, struct sstr *token) {
    map->tokencount++;
    map->tokens[map->tokencount - 1] = token;
        
    struct tkt_node *current_node = &map->toktrie; // root node
    for(uint16_t j = 0; j < token->len; j++) {
        // now create tree depth up to the token, and create the token
        unsigned char subtoken = (unsigned char)token->content[j];
        struct tkt_node *next_node = current_node->children[subtoken];
        if(next_node == NULL) {
            next_node = tkt_create(NULL, -1);
            current_node->children[subtoken] = next_node;
        }

        current_node = next_node;
    }
    current_node->token = token; // set the token
    current_node->id = map->tokencount - 1;
}

void tk_free(struct tk_tokenmap *map) {

    for(uint16_t i = 0; i < 256; i++) {
        tkt_freerec(map->toktrie.children[i]);
    }

    for(uint16_t i = 0; i < map->tokencount; i++) {
        ss_free(map->tokens[i]);
    }

    free(map);
}

void tk_joinaddtoken(struct tk_tokenmap *map, uint16_t before, uint16_t after) {
    struct sstr *before_s = map->tokens[before];
    struct sstr *after_s = map->tokens[after];

    char *joinedcontent = malloc(sizeof(char) * (before_s->len + after_s->len));
    memcpy(joinedcontent, before_s->content, before_s->len);
    memcpy(joinedcontent + before_s->len, after_s->content, after_s->len);
    
    struct sstr *new_s = ss_create(before_s->len + after_s->len, joinedcontent);
    free(joinedcontent);

    tk_addtoken(map, new_s);
}