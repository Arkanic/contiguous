#include "joiner.h"
#include "hm.h"
#include "toktrie.h"

struct sstr **jn_findmostusedpair(struct tk_tokenmap *map, FILE *input) {
    struct hm_map *occurences = hm_create(18); // cant really afford a resize, so start big

    char key[6]; // temp to store uint16 -> char * conversions

    struct sstr *previous_token = NULL;
    struct tkt_node *current_candidate = NULL;
    struct tkt_node *current_node = NULL;
    int depth_since_candidate = 0; // used to shift read head back to correct position
    for(int in = fgetc(input); in != EOF; in = fgetc(input)) {
        char c = in;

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
                struct sstr *token = current_candidate->token;
                if(previous_token != NULL) {
                    numtokey()
                    struct hm_map *token_occurencebucket = hm_get(occurences, )
                }
                previous_token = token;
            }
        }
    }
}

void numtokey(uint16_t num, char key[6]) {
    snprintf(key, sizeof(key), "%u", (unsigned)num);
}