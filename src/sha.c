#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "sha.h"
#include "int.h"
#include "bit.h"
#include "utils.h"

typedef void (*compression_fn)(uint32_t*, uint8_t*);

static void md(uint32_t* hash, uint8_t* source, size_t source_len, size_t block_len, compression_fn compression) {
	uint8_t* block = allocate(NULL, block_len);

	// full blocks
	uint64_t read = 0;
	while (read + block_len < source_len) {
		memcpy(block, source + read, block_len);
		compression(hash, block);
		read += block_len;
	}

	// padded blocks
	int bytes_left = source_len - read;
	memcpy(block, source + read, bytes_left);
	memset(block + (bytes_left), 0x80, 1);

	int padding_bytes = block_len - bytes_left - 9;
	if (padding_bytes >= 0) {
		memset(block + (bytes_left + 1), 0, padding_bytes);
	} else {
		memset(block + (bytes_left + 1), 0, block_len - bytes_left - 1);
		compression(hash, block);
		memset(block, 0, 56);
	}
	int64_to_bytes(block + 56, source_len * 8);
	compression(hash, block);
	
	free(block);
}

static void sha_1_compression(uint32_t hash[5], uint8_t source[64]) {
	// build schedule
	uint32_t w[80];
	for (int i=0; i<16; i++) {
		w[i] = bytes_to_int32(source + (i*4));
	}
	for (int i=16; i<80; i++) {
        w[i] = rotl32((w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16]), 1);
	}

	// main loop
	uint32_t a = hash[0];
	uint32_t b = hash[1];
	uint32_t c = hash[2];
	uint32_t d = hash[3];
	uint32_t e = hash[4];

	for (int i=0; i<80; i++) {
		uint32_t f, k;
		if (i < 20) {
			f = (b & c) | (~b & d);
			k = 0x5A827999;
		} else if (i < 40) {
			f = b ^ c ^ d;
			k = 0x6ED9EBA1;
		} else if (i < 60) {
			f = (b & c) ^ (b & d) ^ (c & d); 
			k = 0x8F1BBCDC;
		} else {
			f = b ^ c ^ d;
			k = 0xCA62C1D6;
		}

		uint32_t temp = rotl32(a, 5) + f + e + k + w[i];
		e = d;
		d = c;
		c = rotl32(b, 30);
		b = a;
		a = temp;
    }

	// export hash
	hash[0] = hash[0] + a;
	hash[1] = hash[1] + b;
	hash[2] = hash[2] + c; 
	hash[3] = hash[3] + d; 
	hash[4] = hash[4] + e;
}

bool sha_1(uint8_t dest[20], uint8_t* source, size_t len) {
	uint32_t hash[5] = {
		0x67452301,
		0xEFCDAB89,
		0x98BADCFE,
		0x10325476,
		0xC3D2E1F0
	};
	md(hash, source, len, 64, sha_1_compression);

	for (int i=0; i<5; i++) {
		int32_to_bytes(dest + (i*4), hash[i]);
	}
	return true;
}