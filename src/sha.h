#ifndef SHA_H
#define SHA_H

#include <stdint.h>

bool sha_1(uint8_t dest[20], uint8_t* source, size_t len);

#endif