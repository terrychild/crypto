#ifndef INT_H
#define INT_H

#include <stdint.h>

void int32_to_bytes(uint8_t bytes[8], uint32_t n);
void int64_to_bytes(uint8_t bytes[8], uint64_t n);

uint32_t bytes_to_int32(uint8_t bytes[8]); 
uint64_t bytes_to_int64(uint8_t bytes[8]);

#endif