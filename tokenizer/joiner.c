#include <stdlib.h>
#include <stdio.h>
#include "joiner.h"
#include "hm.h"
#include "toktrie.h"

#define OCCURENCES_HM_EXP 18
#define SUBOCCURENCE_HM_EXP 4

static void free_occurences(struct hm_map *occurences) {
    unsigned long before_count = occurences->items;
    void **buckets = hm_freeall(occurences);

    for(unsigned long i = 0; i < before_count; i++) {
        struct hm_map *bucket = buckets[i];
        unsigned long pair_count = bucket->items;
        void **counts = hm_freeall(bucket);

        for(unsigned long j = 0; j < pair_count; j++) {
            free(counts[j]);
        }
        free(counts);
    }

    free(buckets);
}

void numtokey(uint16_t num, char key[6]) {
    snprintf(key, sizeof(key), "%u", (unsigned)num);
}

uint16_t keytonum(char *key) {
    unsigned int n;
    sscanf(key, "%u", &n);
    return n;
}

uint16_t *jn_findmostusedpair(struct tk_tokenmap *map, FILE *input) {
    struct hm_map *occurences = hm_create(OCCURENCES_HM_EXP); // cant really afford a resize, so start big

    char key[6]; // temp to store uint16 -> char * conversions

    struct tkt_node *previous_token = NULL;
    struct tkt_node *current_candidate = NULL;
    struct tkt_node *current_node = NULL;
    int depth_since_candidate = 0; // used to shift read head back to correct position
    for(int in = fgetc(input); in != EOF; in = fgetc(input)) {
        unsigned char c = in;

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
                    numtokey(previous_token->id, key);
                    struct hm_map *token_occurencebucket = hm_get(occurences, key);
                    if(token_occurencebucket == NULL) {
                        token_occurencebucket = hm_create(SUBOCCURENCE_HM_EXP);
                        hm_insert(occurences, key, token_occurencebucket); // add to map
                    }
                    // now increment counter
                    numtokey(token->id, key);
                    uint16_t *numoccurences = hm_get(token_occurencebucket, key);
                    if(numoccurences == NULL) {
                        numoccurences = malloc(sizeof(uint16_t));
                        *numoccurences = 1;
                        hm_insert(token_occurencebucket, key, numoccurences);
                    } else {
                        (*numoccurences)++;
                    }
                }
                previous_token = token;
                if(fseek(input, -depth_since_candidate, SEEK_CUR) != 0) {
                    free_occurences(occurences);
                    return NULL; // another failure
                }
                current_candidate = NULL;
                current_node = NULL;
                depth_since_candidate = 0;
            }
        }
    }

    char *curmax_beforetoken = NULL;
    char *curmax_aftertoken = NULL;
    uint16_t cur_record = 0;

    char **beforeTokens = hm_keys(occurences);
    for(uint16_t i = 0; i < occurences->items; i++) {
        char *beforeToken = beforeTokens[i];
        struct hm_map *token_occurencebucket = hm_get(occurences, beforeToken);
        char **afterTokens = hm_keys(token_occurencebucket);
        for(uint16_t j = 0; j < token_occurencebucket->items; j++) {
            char *afterToken = afterTokens[j];

            uint16_t *numoccurences = hm_get(token_occurencebucket, afterToken);
            if(*numoccurences > cur_record) {
                curmax_beforetoken = beforeToken;
                curmax_aftertoken = afterToken;
                cur_record = *numoccurences;
            }
        }
        free(afterTokens);
    }
    free(beforeTokens);

    if(curmax_beforetoken == NULL) {
        free_occurences(occurences);
        return NULL;
    }

    uint16_t *output = malloc(sizeof(uint16_t) * 2);
    if(output == NULL) {
        free_occurences(occurences);
        return NULL;
    }
    output[0] = keytonum(curmax_beforetoken);
    output[1] = keytonum(curmax_aftertoken);

    free_occurences(occurences);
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


void jn_tokenize(struct tk_tokenmap *map, FILE *input, uint16_t repetitions) {
    for(uint16_t i = 0; i < repetitions; i++) {
        uint16_t *pair = jn_findmostusedpair(map, input);
        if(pair == NULL) break;
        rewind(input);
        tk_joinaddtoken(map, pair[0], pair[1]);
        free(pair);
    }
}