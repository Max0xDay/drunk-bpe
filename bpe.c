#include "bpe.h"
#include <stdlib.h>
#include <string.h>

Vocabulary* create_vocabulary(uint32_t capacity) {
    Vocabulary* vocab = malloc(sizeof(Vocabulary));
    vocab->tokens = malloc(sizeof(Token) * capacity);
    vocab->size = 0;
    vocab->capacity = capacity;
    
    for (uint32_t i = 0; i < 256; i++) {
        vocab->tokens[i].bytes[0] = (uint8_t)i;
        vocab->tokens[i].length = 1;
        vocab->tokens[i].id = i;
        vocab->size++;
    }
    
    return vocab;
}

void destroy_vocabulary(Vocabulary* vocab) {
    free(vocab->tokens);
    free(vocab);
}

PairCounter* create_pair_counter(uint32_t capacity) {
    PairCounter* counter = malloc(sizeof(PairCounter));
    counter->pairs = malloc(sizeof(BytePair) * capacity);
    counter->hash_table = calloc(HASH_TABLE_SIZE, sizeof(uint32_t));
    counter->size = 0;
    counter->capacity = capacity;
    return counter;
}

void destroy_pair_counter(PairCounter* counter) {
    free(counter->pairs);
    free(counter->hash_table);
    free(counter);
}

TokenSequence* create_token_sequence(uint32_t capacity) {
    TokenSequence* seq = malloc(sizeof(TokenSequence));
    seq->data = malloc(sizeof(uint32_t) * capacity);
    seq->size = 0;
    seq->capacity = capacity;
    return seq;
}

void destroy_token_sequence(TokenSequence* seq) {
    free(seq->data);
    free(seq);
}

int train_bpe(const uint8_t* data, size_t data_length, Vocabulary* vocab, uint32_t num_merges) {
    TokenSequence* tokens = create_token_sequence(data_length);
    
    for (size_t i = 0; i < data_length; i++) {
        tokens->data[i] = data[i];
        tokens->size++;
    }
    
    for (uint32_t merge = 0; merge < num_merges && vocab->size < vocab->capacity; merge++) {
        PairCounter* counter = create_pair_counter(vocab->size * vocab->size);
        
        count_byte_pairs_asm((uint8_t*)tokens->data, 
                              tokens->size * sizeof(uint32_t), 
                              counter->pairs, 
                              &counter->size);
        
        if (counter->size == 0) break;
        
        BytePair best_pair;
        find_best_pair_asm(counter->pairs, counter->size, &best_pair);
        
        if (best_pair.count < 2) {
            destroy_pair_counter(counter);
            break;
        }
        
        uint32_t new_token_id = vocab->size;
        Token* new_token = &vocab->tokens[new_token_id];
        
        Token* first_token = &vocab->tokens[best_pair.first];
        Token* second_token = &vocab->tokens[best_pair.second];
        
        memcpy(new_token->bytes, first_token->bytes, first_token->length);
        memcpy(new_token->bytes + first_token->length, second_token->bytes, second_token->length);
        new_token->length = first_token->length + second_token->length;
        new_token->id = new_token_id;
        
        merge_tokens_asm(tokens->data, tokens->size, best_pair.first, best_pair.second, new_token_id);
        
        vocab->size++;
        destroy_pair_counter(counter);
    }
    
    destroy_token_sequence(tokens);
    return 0;
}

TokenSequence* tokenize(const uint8_t* text, size_t length, const Vocabulary* vocab) {
    TokenSequence* result = create_token_sequence(length);
    
    for (size_t i = 0; i < length; i++) {
        result->data[i] = text[i];
        result->size++;
    }
    
    int changed = 1;
    while (changed) {
        changed = 0;
        for (uint32_t token_idx = vocab->size - 1; token_idx >= 256; token_idx--) {
            Token* token = &vocab->tokens[token_idx];
            if (token->length < 2) continue;
            
            uint32_t first_id = 0;
            for (uint32_t i = 0; i < vocab->size; i++) {
                if (vocab->tokens[i].length == 1 && vocab->tokens[i].bytes[0] == token->bytes[0]) {
                    first_id = i;
                    break;
                }
            }
            
            for (size_t i = 0; i < result->size - 1; i++) {
                if (result->data[i] == first_id) {
                    int match = 1;
                    size_t token_pos = 1;
                    size_t seq_pos = i + 1;
                    
                    while (token_pos < token->length && seq_pos < result->size) {
                        int found_match = 0;
                        for (uint32_t j = 0; j < vocab->size; j++) {
                            if (vocab->tokens[j].length == 1 && 
                                vocab->tokens[j].bytes[0] == token->bytes[token_pos] &&
                                result->data[seq_pos] == j) {
                                found_match = 1;
                                break;
                            }
                        }
                        if (!found_match) {
                            match = 0;
                            break;
                        }
                        token_pos++;
                        seq_pos++;
                    }
                    
                    if (match && token_pos == token->length) {
                        result->data[i] = token_idx;
                        for (size_t j = i + 1; j < result->size - (token->length - 1); j++) {
                            result->data[j] = result->data[j + (token->length - 1)];
                        }
                        result->size -= (token->length - 1);
                        changed = 1;
                    }
                }
            }
        }
    }
    
    return result;
}