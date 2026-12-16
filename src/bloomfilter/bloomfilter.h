#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct{
	char *name;
	uint32_t bytes;
	uint8_t *data;
}BloomFilter;

bool create_bloom_filter_file(char *name, uint32_t bytes);
struct BloomFilter *load_bloom_filter(char *name);
