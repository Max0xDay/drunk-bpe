#include "bpe.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_vocabulary(const Vocabulary* vocab) {
    printf("Vocabulary size: %u\n", vocab->size);
    for (uint32_t i = 0; i < vocab->size && i < 20; i++) {
        printf("Token %u: ", i);
        for (uint16_t j = 0; j < vocab->tokens[i].length; j++) {
            if (vocab->tokens[i].bytes[j] >= 32 && vocab->tokens[i].bytes[j] < 127) {
                printf("%c", vocab->tokens[i].bytes[j]);
            } else {
                printf("\\x%02x", vocab->tokens[i].bytes[j]);
            }
        }
        printf("\n");
    }
}

void print_tokens(const TokenSequence* tokens, const Vocabulary* vocab) {
    printf("Tokenized sequence (%u tokens): ", tokens->size);
    for (uint32_t i = 0; i < tokens->size; i++) {
        uint32_t token_id = tokens->data[i];
        printf("[");
        for (uint16_t j = 0; j < vocab->tokens[token_id].length; j++) {
            if (vocab->tokens[token_id].bytes[j] >= 32 && vocab->tokens[token_id].bytes[j] < 127) {
                printf("%c", vocab->tokens[token_id].bytes[j]);
            } else {
                printf("\\x%02x", vocab->tokens[token_id].bytes[j]);
            }
        }
        printf("] ");
    }
    printf("\n");
}

int main(void) {
    const char* sample_text = "hello world hello world the quick brown fox jumps over the lazy dog";
    size_t text_length = strlen(sample_text);
    
    printf("BPE Tokenizer - Assembly Optimized\n");
    printf("Sample text: %s\n", sample_text);
    printf("Text length: %zu bytes\n\n", text_length);
    
    Vocabulary* vocab = create_vocabulary(MAX_VOCAB_SIZE);
    if (!vocab) {
        fprintf(stderr, "Failed to create vocabulary\n");
        return 1;
    }
    
    printf("Training BPE with %zu merges...\n", text_length / 4);
    int result = train_bpe((const uint8_t*)sample_text, text_length, vocab, text_length / 4);
    if (result != 0) {
        fprintf(stderr, "BPE training failed\n");
        destroy_vocabulary(vocab);
        return 1;
    }
    
    printf("\nVocabulary after training:\n");
    print_vocabulary(vocab);
    
    printf("\nTokenizing sample text...\n");
    TokenSequence* tokens = tokenize((const uint8_t*)sample_text, text_length, vocab);
    if (!tokens) {
        fprintf(stderr, "Tokenization failed\n");
        destroy_vocabulary(vocab);
        return 1;
    }
    
    print_tokens(tokens, vocab);
    
    printf("\nCompression ratio: %.2f%% (original: %zu bytes, tokens: %u)\n", 
           100.0 * (1.0 - (double)tokens->size / text_length), 
           text_length, 
           tokens->size);
    
    destroy_token_sequence(tokens);
    destroy_vocabulary(vocab);
    
    printf("\nTesting individual assembly functions:\n");
    
    uint32_t test_pair1 = 0x6c6c6568;
    uint32_t test_pair2 = 0x6f77206f;
    uint32_t hash = hash_pair_asm(test_pair1, test_pair2);
    printf("Hash of pair (0x%08x, 0x%08x): 0x%04x\n", test_pair1, test_pair2, hash);
    
    printf("\nBPE tokenizer completed successfully!\n");
    return 0;
}