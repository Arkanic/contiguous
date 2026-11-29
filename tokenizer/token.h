// file is seperated for dependency reasons

#ifndef TOKEN_H
#define TOKEN_H

#include <stdint.h>

struct tk_token {
    uint16_t id;
    struct sstr *content;
};

#endif