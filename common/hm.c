#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hm.h"
#include "ll.h"

// quadruple hashmap size for every resize (+2 bits to hashmap addressing)
#define RESIZE_INCREMENT_BITCOUNT 2
static unsigned long hm_hash(char *key, unsigned short size_exp) {
    unsigned long h = 3323198485ul;
    for(; *key; ++key) {
        h ^= *key;
        h *= 0x5bd1e995;
        h ^= h >> 15;
    }

    unsigned long mask = (1UL << size_exp) - 1;
    h = h & mask;

    return h;
}

static unsigned long hm_hash_u32(uint32_t key, unsigned short size_exp) {
    key ^= key >> 16;
    key *= UINT32_C(0x7feb352d);
    key ^= key >> 15;
    key *= UINT32_C(0x846ca68b);
    key ^= key >> 16;

    return (unsigned long)key & ((1UL << size_exp) - 1);
}

static unsigned long hm_bucket_count(struct hm_map *map) {
    return 1UL << map->size_exp;
}

struct ll_list **_hm_bucket_init(unsigned short size_exp) {
    unsigned long truesize = 1UL << size_exp;
    struct ll_list **buckets = malloc(sizeof(*buckets) * truesize);
    for(unsigned long i = 0; i < truesize; i++) buckets[i] = NULL;

    return buckets;
}

static struct hm_map *hm_create_type(unsigned short size_exp, enum hm_key_type key_type) {
    struct hm_map *map = malloc(sizeof(*map));

    map->size_exp = size_exp;
    map->items = 0;
    map->key_type = key_type;

    map->buckets = _hm_bucket_init(size_exp);

    return map;
}

struct hm_map *hm_create(unsigned short size_exp) {
    return hm_create_type(size_exp, HM_KEY_STRING);
}

struct hm_map *hm_create_u32(unsigned short size_exp) {
    return hm_create_type(size_exp, HM_KEY_U32);
}

void hm_bucket_print(struct hm_map *map) {
    printf("BUCKET SIZE: %d ITEMS: %lu\n", map->size_exp, map->items);
    for(unsigned long i = 0; i < hm_bucket_count(map); i++) {
        if(map->buckets[i] == NULL) {
            printf("  |- bucket %04lu empty\n", i);
        } else {
            printf("  |- bucket %04lu\n", i);
            for(struct ll_item *item = map->buckets[i]->head; item != NULL; item = item->next) {
                struct hm_element *elem = item->item;
                if(map->key_type == HM_KEY_U32) {
                    printf("       |- entry \"%u\"\n", elem->numeric_key);
                } else {
                    printf("       |- entry \"%s\"\n", elem->key);
                }
            }
        }
    }
}

struct hm_element **_hm_flatten(struct hm_map *map) {
    unsigned long hashmap_items_index = 0;
    struct hm_element **hashmap_items = malloc(sizeof(*hashmap_items) * map->items);

    for(unsigned long i = 0; i < hm_bucket_count(map); i++) {
        struct ll_list *bucket = map->buckets[i];
        if(bucket == NULL) continue;

        struct ll_item *item = bucket->head;
        while(item != NULL) {
            struct ll_item *next = item->next;
            hashmap_items[hashmap_items_index] = item->item;
            hashmap_items_index++;
            free(item);
            item = next;
        }
        free(bucket);
    }

    return hashmap_items;
}

void _hm_insert_element(struct hm_map *map, struct hm_element *element) {
    unsigned long hash = map->key_type == HM_KEY_U32
        ? hm_hash_u32(element->numeric_key, map->size_exp)
        : hm_hash(element->key, map->size_exp);
    if(map->buckets[hash] == NULL) map->buckets[hash] = ll_create();

    ll_push(map->buckets[hash], element);
}

void _hm_resize_map(struct hm_map *map) {
    struct hm_element **elements = _hm_flatten(map);
    free(map->buckets);

    map->size_exp += RESIZE_INCREMENT_BITCOUNT;
    map->buckets = _hm_bucket_init(map->size_exp);

    for(unsigned long i = 0; i < map->items; i++) {
        _hm_insert_element(map, elements[i]);
    }

    free(elements);
}

static void hm_maybe_resize(struct hm_map *map) {
    if(map->size_exp + RESIZE_INCREMENT_BITCOUNT > 32) return;
    if(map->items > (hm_bucket_count(map) * 3UL) / 4UL) {
        _hm_resize_map(map);
    }
}

void hm_insert(struct hm_map *map, char *key, void *data) {
    struct hm_element *element = malloc(sizeof(*element));
    element->key = malloc(sizeof(char) * (strlen(key) + 1));
    strcpy(element->key, key);
    element->numeric_key = 0;
    element->value = data;

    _hm_insert_element(map, element);
    map->items++;

    hm_maybe_resize(map);
}

void hm_insert_u32(struct hm_map *map, uint32_t key, void *data) {
    struct hm_element *element = malloc(sizeof(*element));
    element->key = NULL;
    element->numeric_key = key;
    element->value = data;

    _hm_insert_element(map, element);
    map->items++;

    hm_maybe_resize(map);
}

static void *hm_get_element(struct hm_map *map, unsigned long hash, char *key, uint32_t numeric_key) {
    struct ll_list *bucket = map->buckets[hash];
    if(bucket == NULL) return NULL;

    for(struct ll_item *item = bucket->head; item != NULL; item = item->next) {
        struct hm_element *element = item->item;
        int matches = map->key_type == HM_KEY_U32
            ? element->numeric_key == numeric_key
            : strcmp(key, element->key) == 0;
        if(matches) return element->value;
    }

    return NULL;
}

void *hm_get(struct hm_map *map, char *key) {
    return hm_get_element(map, hm_hash(key, map->size_exp), key, 0);
}

void *hm_get_u32(struct hm_map *map, uint32_t key) {
    return hm_get_element(map, hm_hash_u32(key, map->size_exp), NULL, key);
}

static int hm_key_matches(struct hm_map *map, struct hm_element *element, char *key, uint32_t numeric_key) {
    if(map->key_type == HM_KEY_U32) return element->numeric_key == numeric_key;
    return strcmp(key, element->key) == 0;
}

static void *hm_delete_element(struct hm_map *map, unsigned long hash, char *key, uint32_t numeric_key) {
    struct ll_list *bucket = map->buckets[hash];
    if(bucket == NULL) return NULL;

    struct ll_item *previous = NULL;
    struct ll_item *item = bucket->head;
    while(item != NULL) {
        struct hm_element *element = item->item;
        if(hm_key_matches(map, element, key, numeric_key)) {
            void *data = element->value;
            if(previous == NULL) bucket->head = item->next;
            else previous->next = item->next;
            if(bucket->current == item) bucket->current = previous;

            if(map->key_type == HM_KEY_STRING) free(element->key);
            free(element);
            free(item);
            map->items--;

            if(bucket->head == NULL) {
                free(bucket);
                map->buckets[hash] = NULL;
            }
            return data;
        }

        previous = item;
        item = item->next;
    }

    return NULL;
}

void *hm_delete(struct hm_map *map, char *key) {
    return hm_delete_element(map, hm_hash(key, map->size_exp), key, 0);
}

void *hm_delete_u32(struct hm_map *map, uint32_t key) {
    return hm_delete_element(map, hm_hash_u32(key, map->size_exp), NULL, key);
}

static void hm_release(struct hm_map *map, void (*free_value)(void *), void **values) {
    unsigned long value_index = 0;
    for(unsigned long i = 0; i < hm_bucket_count(map); i++) {
        struct ll_list *bucket = map->buckets[i];
        if(bucket == NULL) continue;

        struct ll_item *item = bucket->head;
        while(item != NULL) {
            struct ll_item *next = item->next;
            struct hm_element *element = item->item;
            if(values != NULL) values[value_index++] = element->value;
            else if(free_value != NULL) free_value(element->value);
            if(map->key_type == HM_KEY_STRING) free(element->key);
            free(element);
            free(item);
            item = next;
        }
        free(bucket);
    }

    free(map->buckets);
    free(map);
}

char **hm_keys(struct hm_map *map) {
    if(map->key_type != HM_KEY_STRING) return NULL;

    char **keys = malloc(sizeof(*keys) * map->items);
    if(keys == NULL && map->items != 0) return NULL;

    unsigned long hashmap_items_index = 0;
    for(unsigned long i = 0; i < hm_bucket_count(map); i++) {
        struct ll_list *bucket = map->buckets[i];
        if(bucket == NULL) continue;

        for(struct ll_item *item = bucket->head; item != NULL; item = item->next) {
            struct hm_element *elem = item->item;
            keys[hashmap_items_index] = elem->key;
            hashmap_items_index++;
        }
    }

    return keys;
}

void **hm_values(struct hm_map *map) {
    unsigned long hashmap_items_index = 0;
    void **hashmap_items = malloc(sizeof(*hashmap_items) * map->items);
    if(hashmap_items == NULL && map->items != 0) return NULL;

    for(unsigned long i = 0; i < hm_bucket_count(map); i++) {
        struct ll_list *bucket = map->buckets[i];
        if(bucket == NULL) continue;

        for(struct ll_item *item = bucket->head; item != NULL; item = item->next) {
            struct hm_element *elem = item->item;
            hashmap_items[hashmap_items_index] = elem->value;
            hashmap_items_index++;
        }
    }

    return hashmap_items;
}

void **hm_freeall(struct hm_map *map) {
    void **hashmap_items = malloc(sizeof(*hashmap_items) * map->items);
    if(hashmap_items == NULL && map->items != 0) return NULL;

    hm_release(map, NULL, hashmap_items);
    return hashmap_items;
}

void hm_destroy(struct hm_map *map, void (*free_value)(void *)) {
    hm_release(map, free_value, NULL);
}