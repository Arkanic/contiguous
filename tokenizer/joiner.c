#include <stdlib.h>
#include <stdio.h>
#include "joiner.h"
#include "hm.h"
#include "toktrie.h"

#define OCCURENCES_HM_EXP 10

static uint32_t pair_key(uint16_t before, uint16_t after) {
    return ((uint32_t)before << 16) | after;
}

uint16_t *jn_findmostusedpair(struct tk_tokenmap *map, const unsigned char *input, size_t input_length) {
    struct hm_map *occurences = hm_create_u32(OCCURENCES_HM_EXP);

    uint16_t max_before_id = 0;
    uint16_t max_after_id = 0;
    uint32_t max_occurrences = 0;
    struct tkt_node *previous_token = NULL;
    struct tkt_node *current_candidate = NULL;
    struct tkt_node *current_node = NULL;
    int depth_since_candidate = 0; // used to shift read head back to correct position
    size_t input_index = 0;
    while(input_index < input_length) {
        unsigned char c = input[input_index++];

        if(current_candidate == NULL) {
            current_candidate = map->toktrie.children[c]; // expected to exist as a full token, need full base set in order to represent everything
            current_node = current_candidate;
        } else {
            depth_since_candidate++;
            if(current_node->children[c] != NULL) {
                // going down, further token path found
                current_node = current_node->children[c];  

                if(current_node->token != NULL) { // new candidate token found
                    current_candidate = current_node;
                    depth_since_candidate = 0;
                }
            } else {
                // no further path found, our current candidate is the best one.
                struct tkt_node *token = current_candidate;
                if(previous_token != NULL) {
                    uint32_t key = pair_key((uint16_t)previous_token->id, (uint16_t)token->id);
                    uint32_t *numoccurences = hm_get_u32(occurences, key);
                    if(numoccurences == NULL) {
                        numoccurences = malloc(sizeof(*numoccurences));
                        *numoccurences = 1;
                        hm_insert_u32(occurences, key, numoccurences);
                    } else {
                        (*numoccurences)++;
                    }
                    if(*numoccurences > max_occurrences) {
                        max_occurrences = *numoccurences;
                        max_before_id = previous_token->id;
                        max_after_id = token->id;
                    }
                }
                previous_token = token;
                if(depth_since_candidate > input_index) input_index = 0;
                else input_index -= depth_since_candidate;
                current_candidate = NULL;
                current_node = NULL;
                depth_since_candidate = 0;
            }
        }
    }

    if(max_occurrences == 0) {
        hm_destroy(occurences, free);
        return NULL;
    }

    uint16_t *output = malloc(sizeof(uint16_t) * 2);
    if(output == NULL) {
        hm_destroy(occurences, free);
        return NULL;
    }
    output[0] = max_before_id;
    output[1] = max_after_id;

    hm_destroy(occurences, free);
    return output; // most common before and after token combination for this particular getup
}

struct tk_tokenmap *jn_initbase(void) {
    struct tk_tokenmap *map = tk_blank();
    for(uint16_t i = 0; i < 256; i++) {
        unsigned char c = (unsigned char)i;
        tk_addtoken(map, ss_create(1, &c));
    }

    return map;
}


void jn_tokenize(struct tk_tokenmap *map, const unsigned char *input, size_t input_length, uint16_t repetitions) {
    for(uint16_t i = 0; i < repetitions; i++) {
        printf("repetition %d complete\n", i);
        uint16_t *pair = jn_findmostusedpair(map, input, input_length);
        if(pair == NULL) break;
        tk_joinaddtoken(map, pair[0], pair[1]);
        free(pair);
    }
}