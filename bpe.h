#ifndef BPE_H
#define BPE_H

#include <stdint.h>
#include <stddef.h>

#define MAX_VOCAB_SIZE 50000
#define MAX_TOKEN_LENGTH 32
#define HASH_TABLE_SIZE 65536

typedef struct {
    uint8_t bytes[MAX_TOKEN_LENGTH];
    uint16_t length;
    uint32_t id;
} Token;

typedef struct {
    uint32_t first;
    uint32_t second;
    uint64_t count;
} BytePair;

typedef struct {
    Token* tokens;
    uint32_t size;
    uint32_t capacity;
} Vocabulary;

typedef struct {
    BytePair* pairs;
    uint32_t* hash_table;
    uint32_t size;
    uint32_t capacity;
} PairCounter;

typedef struct {
    uint32_t* data;
    uint32_t size;
    uint32_t capacity;
} TokenSequence;

uint64_t count_byte_pairs_asm(const uint8_t* data, size_t length, BytePair* pairs, uint32_t* counts);
void merge_tokens_asm(uint32_t* tokens, size_t length, uint32_t old_first, uint32_t old_second, uint32_t new_token);
uint32_t hash_pair_asm(uint32_t first, uint32_t second);
void find_best_pair_asm(const BytePair* pairs, uint32_t count, BytePair* best);

Vocabulary* create_vocabulary(uint32_t capacity);
void destroy_vocabulary(Vocabulary* vocab);
PairCounter* create_pair_counter(uint32_t capacity);
void destroy_pair_counter(PairCounter* counter);
TokenSequence* create_token_sequence(uint32_t capacity);
void destroy_token_sequence(TokenSequence* seq);

int train_bpe(const uint8_t* data, size_t data_length, Vocabulary* vocab, uint32_t num_merges);
TokenSequence* tokenize(const uint8_t* text, size_t length, const Vocabulary* vocab);

#endif