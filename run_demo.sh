#!/bin/bash

echo "BPE Tokenizer Demo - Hybrid C/Assembly Implementation"
echo "===================================================="
echo
echo "IMPORTANT: The assembly code does NOT contain any text!"
echo "Text comes from C code (main.c) and is passed to assembly via memory pointers."
echo "Assembly receives data through CPU registers and reads the same RAM as C."
echo
echo "Press Enter to see the main BPE tokenizer..."
read

echo "Running main BPE tokenizer..."
echo "(Text source: C code in main.c, processed by assembly functions)"
./bpe_final

echo
echo "Press Enter to see performance benchmark..."
read

echo "Running performance benchmark..."
echo "(Assembly functions processing C-provided data)"
./benchmark

echo
echo "Press Enter to see bit-level analysis..."
read

echo "Running bit-level algorithm analysis..."
echo "(Shows exactly how C data flows through assembly bit operations)"
./bit_analysis

echo
echo "Demo complete! Check README.md for detailed data flow explanation."