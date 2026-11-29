#ifndef TOKTRIE_H
#define TOKTRIE_H

#include "token.h"

// token trie, designed for tree storage of tokens (256 children)
struct tkt_node {
    struct tk_node *children[256];
    struct tk_token *token;
};


void tkt_init(struct tkt_node *n, struct tk_token *token);
struct tkt_node *tkt_create(struct tk_token *token);
void tkt_freerec(struct tkt_node *node);

#endif