#include "int.h"

void int32_to_bytes(uint8_t bytes[4], uint32_t n) {
	for (int i=0; i<32; i+=8) {
		bytes[3-(i/8)] = (n >> i) & 0xff;
	}
}
void int64_to_bytes(uint8_t bytes[8], uint64_t n) {
	for (int i=0; i<64; i+=8) {
		bytes[7-(i/8)] = (n >> i) & 0xff;
	}
}

uint32_t bytes_to_int32(uint8_t bytes[4]) {
	uint32_t n = 0;
	for (int i=0; i<32; i+=8) {
		uint32_t temp_number = bytes[i/8];
		temp_number = temp_number << i;
		n |= (bytes[3-(i/8)] << i);
	}
	return n;
}
uint64_t bytes_to_int64(uint8_t bytes[8]) {
	uint64_t n = 0;
	for (int i=0; i<64; i+=8) {
		n |= (bytes[7-(i/8)] << i);
	}
	return n;
}