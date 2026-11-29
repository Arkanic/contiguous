#ifndef TOKTRIE_H
#define TOKTRIE_H

// token trie, designed for tree storage of tokens (256 children)

struct tkt_node {
    struct tkt_node *children[256];
    struct sstr *token;
    int32_t id;
};


void tkt_init(struct tkt_node *n, struct sstr *token);
struct tkt_node *tkt_create(struct sstr *token);
void tkt_freerec(struct tkt_node *node);
void tkt_print(struct tkt_node *node);

#endif