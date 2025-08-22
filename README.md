# Drunk-BPE Tokenizer 
An unstructured but kinda cool byte pair encoding tokeniser that runs in asm. Hybrid files are there for learning and for text ingestion. 
Uses golden ratio hashing with DMA and a 16 bytepair layout. Ment as a challenge turned into a pain. 

### Text Input Source
The assembly code **does NOT** contain any text data. Instead:

1. **C code** (`main.c`) defines the input text:
   ```c
   const char* sample_text = "hello world hello world...";
   ```

2. **C code** (`bpe.c`) passes memory pointers to assembly via CPU registers:
   ```c
   count_byte_pairs_asm((uint8_t*)data, length, pairs_array, &count);
   //                   ^^^^^^^^^^^^^
   //                   Memory address passed to assembly
   ```

3. **Assembly code** receives pointers through x86-64 calling convention:
   ```asm
   movq %rdi, %r8    # r8 = data pointer from C
   movq %rsi, %r9    # r9 = length from C  
   ```

4. **Assembly directly reads RAM** using the pointers C provided:
   ```asm
   movzbl (%r8,%r12,1), %ebx   # Load byte from memory address
   ```
