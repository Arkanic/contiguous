#include <stdint.h>
#include "ll.h"

#ifndef HASHMAP_H
enum hm_key_type {
    HM_KEY_STRING,
    HM_KEY_U32
};

struct hm_map {
    unsigned short size_exp;
    unsigned long items;
    enum hm_key_type key_type;

    struct ll_list **buckets;
};

struct hm_element {
    char *key;
    uint32_t numeric_key;
    void *value;
};

struct hm_map *hm_create(unsigned short size_exp);
struct hm_map *hm_create_u32(unsigned short size_exp);
void hm_insert(struct hm_map *map, char *key, void *data);
void hm_insert_u32(struct hm_map *map, uint32_t key, void *data);
void *hm_get(struct hm_map *map, char *key);
void *hm_get_u32(struct hm_map *map, uint32_t key);
void *hm_delete(struct hm_map *map, char *key);
void *hm_delete_u32(struct hm_map *map, uint32_t key);
char **hm_keys(struct hm_map *map);
void **hm_values(struct hm_map *map);
void **hm_freeall(struct hm_map *map);
void hm_destroy(struct hm_map *map, void (*free_value)(void *));
void hm_bucket_print(struct hm_map *map);
#endif

#define HASHMAP_H