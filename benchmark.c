#include "bpe.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void benchmark_assembly_functions(void) {
    const char* large_text = "the quick brown fox jumps over the lazy dog the quick brown fox jumps over the lazy dog the quick brown fox jumps over the lazy dog the quick brown fox jumps over the lazy dog the quick brown fox jumps over the lazy dog the quick brown fox jumps over the lazy dog the quick brown fox jumps over the lazy dog the quick brown fox jumps over the lazy dog";
    
    size_t text_len = strlen(large_text);
    BytePair pairs[1000];
    uint32_t pair_count = 0;
    
    printf("Benchmarking assembly functions\n");
    printf("Text length: %zu bytes\n", text_len);
    
    clock_t start = clock();
    for (int i = 0; i < 10000; i++) {
        pair_count = 0;
        count_byte_pairs_asm((uint8_t*)large_text, text_len, pairs, &pair_count);
    }
    clock_t end = clock();
    
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Assembly count_byte_pairs: %f seconds for 10000 iterations\n", time_taken);
    printf("Found %u unique pairs\n", pair_count);
    
    if (pair_count > 0) {
        BytePair best;
        start = clock();
        for (int i = 0; i < 100000; i++) {
            find_best_pair_asm(pairs, pair_count, &best);
        }
        end = clock();
        
        time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("Assembly find_best_pair: %f seconds for 100000 iterations\n", time_taken);
        printf("Best pair: (%u,%u) count=%lu\n", best.first, best.second, best.count);
    }
    
    start = clock();
    for (int i = 0; i < 1000000; i++) {
        uint32_t hash = hash_pair_asm(i & 0xFF, (i >> 8) & 0xFF);
        (void)hash;
    }
    end = clock();
    
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Assembly hash_pair: %f seconds for 1000000 iterations\n", time_taken);
}

int main(void) {
    printf("BPE Assembly Performance Benchmark\n");
    printf("===================================\n\n");
    
    benchmark_assembly_functions();
    
    printf("\nFull BPE training benchmark:\n");
    const char* training_text = "this is a test text for training byte pair encoding algorithm this is a test text for training byte pair encoding algorithm this is a test text for training byte pair encoding algorithm";
    size_t training_len = strlen(training_text);
    
    Vocabulary* vocab = create_vocabulary(MAX_VOCAB_SIZE);
    
    clock_t start = clock();
    train_bpe((uint8_t*)training_text, training_len, vocab, 50);
    clock_t end = clock();
    
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Full BPE training: %f seconds\n", time_taken);
    printf("Final vocabulary size: %u\n", vocab->size);
    
    destroy_vocabulary(vocab);
    
    return 0;
}