#include "toktrie.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "fileparse.h"

void tkt_init(struct tkt_node *n, struct sstr *token, int32_t id) {
    for(unsigned int i = 0; i < 256; i++) {
        n->children[i] = NULL;
    }
    n->token = token;
    n->id = id;
}

struct tkt_node *tkt_create(struct sstr *token, int32_t id) {
    struct tkt_node *n = malloc(sizeof(struct tkt_node));
    tkt_init(n, token, id);

    return n;
}

void tkt_freerec(struct tkt_node *node) {
    if(node == NULL) return;
    for(unsigned int i = 0; i < 256; i++) {
        tkt_freerec(node->children[i]);
    }

    free(node);
}

void tkt_print(struct tkt_node *node) {
    printf(": {\n");

    if(node->token != NULL) {
        ss_print(node->token);
        printf(" %d \n", node->id);
    }

    for(unsigned int i = 0; i < 256; i++) {
        if(node->children[i] != NULL) {
            printf("%c ", i);
            tkt_print(node->children[i]);
        }
    }
    printf("\n}\n");
}