#!/bin/bash

echo "Building BPE Tokenizer..."

gcc -O3 -Wall -Wextra -std=c99 -march=native -mtune=native -c bpe.c -o bpe.o
gcc -O3 -Wall -Wextra -std=c99 -march=native -mtune=native -c main.c -o main.o
gcc -O3 -march=native -mtune=native -c bpe_byte_asm.s -o bpe_byte_asm.o

gcc -O3 bpe.o main.o bpe_byte_asm.o -o bpe_final

gcc -O3 bpe.o bpe_byte_asm.o benchmark.c -o benchmark
gcc -O3 bpe.o bpe_byte_asm.o bit_analysis.c -o bit_analysis

echo "Build complete!"
echo "Executables created:"
echo "  ./bpe_final    - Main BPE tokenizer"
echo "  ./benchmark    - Performance benchmark"
echo "  ./bit_analysis - Bit-level algorithm analysis"