#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct{
	char *name;
	uint32_t bytes;
	uint8_t *data;
}BloomFilter;

bool create_bloom_filter_file(char *name, uint32_t bytes){
	FILE *fptr = fopen(name, "w");
	if (fptr == NULL) {
        perror("Could not open file");
        exit(1);
    }
	if(fptr != NULL){
		uint8_t *data = malloc((size_t) bytes);
		fwrite(data, sizeof(uint8_t), bytes, fptr);
		fclose(fptr);
	}
}
BloomFilter *load_bloom_filter(char *name){
	FILE *filter_file = fopen(name, "rb");

    if (filter_file == NULL) {
        perror("Could not open file");
        exit(1);
    }

    fseek(filter_file, 0, SEEK_END);

    long size = ftell(filter_file);
	rewind(filter_file);
	uint8_t *data = malloc((size_t)size);

	if (data == NULL && size > 0) {
        fclose(filter_file);
        exit(1);
    }

    size_t bytes_read = fread(data, 1, (size_t)size, filter_file);

    if (bytes_read != (size_t)size) {
        fprintf(stderr, "Failed to read entire file\n");
        free(data);
        fclose(filter_file);
        exit(1);
    }

	BloomFilter *filter = malloc(sizeof(BloomFilter));
	filter->name = name;
	filter->bytes = size;
	filter->data = data;
	return filter;
}
