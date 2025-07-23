#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "sha.h"

static void dump_hex(uint8_t* hash, size_t len) {
	for(size_t i=0; i<len; i++) {
		printf("%02x", hash[i]);
	}
	printf("\n");
}

int test() {
	uint8_t hash[20];
	//"The quick brown fox jumps over the lazy dog" => "2fd4e1c67a2d28fced849ee1bb76e7391b93eb12";
	//"The quick brown fox jumps over the lazy cog" => "de9f2c7fd25e1b3afad3e85a0bd17d9b100db4b3";
	//"" => "da39a3ee5e6b4b0d3255bfef95601890afd80709";
	//"a" => "86f7e437faa5a7fce15d1ddcb9eaeaea377667b8"

	char* message = "The quick brown fox jumps over the lazy cog";
	char* target = "de9f2c7fd25e1b3afad3e85a0bd17d9b100db4b3";

	if (sha_1(hash, (unsigned char*)message, strlen(message))) {
		printf("msg: %s\n", message);
		printf("tar: %s\n", target);
		printf("got: ");
		dump_hex(hash, 20);
		printf("\n");
	}

	return EXIT_SUCCESS;
}