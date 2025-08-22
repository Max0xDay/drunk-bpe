#include "bpe.h"
#include <stdio.h>
#include <string.h>

void print_binary(uint32_t value, const char* label) {
    printf("%s: 0x%08x = ", label, value);
    for (int i = 31; i >= 0; i--) {
        printf("%d", (value >> i) & 1);
        if (i % 8 == 0 && i > 0) printf(" ");
    }
    printf("\n");
}

void analyze_hash_function(void) {
    printf("Hash Function Bit-Level Analysis\n");
    printf("================================\n\n");
    
    uint32_t test_pairs[][2] = {
        {'a', 'b'}, {'b', 'a'}, {'l', 'l'}, {'t', 'h'}, {' ', 'o'}
    };
    
    for (int i = 0; i < 5; i++) {
        uint32_t first = test_pairs[i][0];
        uint32_t second = test_pairs[i][1];
        
        printf("Input pair: '%c' (0x%02x) + '%c' (0x%02x)\n", 
               (char)first, first, (char)second, second);
        
        print_binary(first, "First byte ");
        print_binary(second, "Second byte");
        
        uint32_t hash1 = first * 2654435761U;
        uint32_t hash2 = second * 2654435761U;
        
        print_binary(hash1, "First hash ");
        print_binary(hash2, "Second hash");
        
        uint32_t xor_result = hash1 ^ hash2;
        print_binary(xor_result, "XOR result ");
        
        uint32_t final_hash = (xor_result >> 16) & 0xFFFF;
        printf("Final hash: 0x%04x = %u\n", final_hash, final_hash);
        
        uint32_t asm_hash = hash_pair_asm(first, second);
        printf("ASM result: 0x%04x = %u\n", asm_hash, asm_hash);
        printf("Match: %s\n\n", (final_hash == asm_hash) ? "YES" : "NO");
    }
}

void analyze_byte_pair_counting(void) {
    printf("Byte Pair Counting Bit-Level Analysis\n");
    printf("=====================================\n\n");
    
    const char* test_text = "hello";
    size_t len = strlen(test_text);
    
    printf("Input text: \"%s\"\n", test_text);
    printf("Bytes: ");
    for (size_t i = 0; i < len; i++) {
        printf("0x%02x ", (uint8_t)test_text[i]);
    }
    printf("\n\n");
    
    printf("Expected pairs:\n");
    for (size_t i = 0; i < len - 1; i++) {
        uint8_t first = test_text[i];
        uint8_t second = test_text[i + 1];
        printf("  '%c%c' = (0x%02x, 0x%02x) = (%u, %u)\n", 
               first, second, first, second, first, second);
    }
    printf("\n");
    
    BytePair pairs[100];
    uint32_t pair_count = 0;
    
    count_byte_pairs_asm((uint8_t*)test_text, len, pairs, &pair_count);
    
    printf("Assembly found %u pairs:\n", pair_count);
    for (uint32_t i = 0; i < pair_count; i++) {
        printf("  Pair %u: (%u, %u) count=%lu\n", 
               i, pairs[i].first, pairs[i].second, pairs[i].count);
        if (pairs[i].first < 128 && pairs[i].second < 128) {
            printf("    Characters: '%c%c'\n", 
                   (char)pairs[i].first, (char)pairs[i].second);
        }
    }
}

int main(void) {
    printf("BPE Tokenizer - Bit-Level Algorithm Analysis\n");
    printf("============================================\n\n");
    
    analyze_hash_function();
    analyze_byte_pair_counting();
    
    return 0;
}