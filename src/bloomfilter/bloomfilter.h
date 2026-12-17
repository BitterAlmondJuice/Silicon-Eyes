#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct{
	char *name;
	uint32_t bytes;
	uint8_t *data;
}BloomFilter;

bool create_bloom_filter_file(char *name, uint32_t bytes);
BloomFilter *load_bloom_filter(char *name);
bool add_to_filter(char *new_entry, BloomFilter *filter);
bool is_in_filter(char *entry, BloomFilter *filter);