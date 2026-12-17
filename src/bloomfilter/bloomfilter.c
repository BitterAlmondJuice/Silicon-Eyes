#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../a5hash/a5hash.h"
#include "bloomfilter.h"


uint8_t read_byte_from_file(FILE *f, long n) {
    fseek(f, n, SEEK_SET);
    return (uint8_t)fgetc(f);
}
void write_byte_to_file(FILE *f, long n, uint8_t byte) {
    fseek(f, n, SEEK_SET);
    fputc(byte, f);
}

bool create_bloom_filter_file(char *name, uint32_t bytes){
	FILE *fptr = fopen(name, "w");
	if (fptr == NULL) {
        perror("Could not open file");
        exit(1);
    }
	if(fptr != NULL){
        uint8_t *zeros = calloc(bytes, 1);
		fwrite(zeros, sizeof(uint8_t), bytes, fptr);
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
	return filter;
}

bool add_to_filter(char *new_entry, BloomFilter *filter) {
    uint64_t hash = a5hash(new_entry, strlen(new_entry), 0xDEADBEEF);
    uint64_t bloomfilter_position = hash % ((uint64_t)filter->bytes * 8);

    uint8_t position_in_byte = bloomfilter_position % 8;
    uint64_t byte_offset = bloomfilter_position / 8;

    FILE *filter_file = fopen(filter->name, "rb+");
    if (!filter_file)
        return false;
    uint8_t readbyte = read_byte_from_file(filter_file, byte_offset);
    uint8_t newbyte = readbyte | (1u << position_in_byte);

    write_byte_to_file(filter_file, byte_offset, newbyte);

    fclose(filter_file);
    return true;
}

bool is_in_filter(char *entry, BloomFilter *filter){
    uint64_t hash = a5hash(entry, strlen(entry), 0xDEADBEEF);
    uint64_t bloomfilter_position = hash % ((uint64_t)filter->bytes * 8);

    uint8_t position_in_byte = bloomfilter_position % 8;
    uint64_t byte_offset = bloomfilter_position / 8;

    FILE *filter_file = fopen(filter->name, "rb");
    if (!filter_file)
        return false;
    uint8_t readbyte = read_byte_from_file(filter_file, byte_offset);
    fclose(filter_file);
    if (readbyte & (1u << position_in_byte)) {
    return true;
    } else {
        return false;
    }
}