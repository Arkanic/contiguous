#include "toktrie.h"
#include <stdio.h>

void tkt_init(struct tkt_node *n, struct tk_token *token) {
    for(uint8_t i = 0; i < 256; i++) {
        n->children[i] = NULL;
    }
    n->token = token;
}

struct tkt_node *tkt_create(struct tk_token *token) {
    struct tkt_node *n = malloc(sizeof(struct tkt_node));
    tkt_init(n, token);

    return n;
}

void tkt_freerec(struct tkt_node *node) {
    if(node == NULL) return;
    for(uint8_t i = 0; i < 256; i++) {
        tkt_freerec(node->children[i]);
    }

    free(node);
}