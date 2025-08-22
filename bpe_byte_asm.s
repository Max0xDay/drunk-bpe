.text
.globl count_byte_pairs_asm
.globl merge_tokens_asm
.globl hash_pair_asm
.globl find_best_pair_asm

# Parameters: data(%rdi), length(%rsi), pairs_array(%rdx), pair_count_ptr(%rcx)
count_byte_pairs_asm:
    pushq %rbp
    movq %rsp, %rbp
    pushq %rbx
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    
    movq %rdi, %r8
    movq %rsi, %r9
    movq %rdx, %r10
    movq %rcx, %r11
    
    movl $0, (%r11)
    xorq %rax, %rax
    
    cmpq $2, %r9
    jb .Lcount_done
    
    xorq %r12, %r12
    
.Lcount_loop:
    movq %r12, %r13
    incq %r13
    cmpq %r9, %r13
    jae .Lcount_done
    
    movzbl (%r8,%r12,1), %ebx   # 0-extend byte loads
    movzbl (%r8,%r13,1), %ecx
    
    movl (%r11), %r14d
    xorq %r15, %r15
    
.Lsearch_existing:
    cmpq %r14, %r15
    jae .Ladd_new_pair
    
    movq %r15, %r13
    imulq $16, %r13             # BytePair is 16 bytes: 4 + 4 + 8
    
    cmpl (%r10,%r13,1), %ebx
    jne .Lnext_existing
    cmpl 4(%r10,%r13,1), %ecx
    jne .Lnext_existing
    
    incq 8(%r10,%r13,1)
    jmp .Lcontinue_count
    
.Lnext_existing:
    incq %r15
    jmp .Lsearch_existing
    
.Ladd_new_pair:
    movl (%r11), %r13d
    imulq $16, %r13
    movl %ebx, (%r10,%r13,1)
    movl %ecx, 4(%r10,%r13,1)
    movq $1, 8(%r10,%r13,1)
    incl (%r11)
    incq %rax
    
.Lcontinue_count:
    incq %r12
    jmp .Lcount_loop
    
.Lcount_done:
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rbx
    popq %rbp
    ret

# Parameters: tokens_array(%rdi), array_length(%rsi), old_first(%edx), old_second(%ecx), new_token(%r8d)
merge_tokens_asm:
    pushq %rbp
    movq %rsp, %rbp
    pushq %rbx
    pushq %r12
    pushq %r13
    pushq %r14
    
    movq %rdi, %r8
    movq %rsi, %r9
    movl %edx, %r10d
    movl %ecx, %r11d
    movl %r8d, %r12d            # NOTE: 5th param access issue 
    
    xorq %r13, %r13
    
.Lmerge_loop:
    cmpq %r9, %r13
    jae .Lmerge_done
    
    movq %r13, %r14
    incq %r14
    cmpq %r9, %r14
    jae .Lmerge_done
    
    movl (%r8,%r13,4), %eax
    movl (%r8,%r14,4), %ebx
    
    cmpl %r10d, %eax
    jne .Lnext_merge
    cmpl %r11d, %ebx
    jne .Lnext_merge
    
    movl %r12d, (%r8,%r13,4)
    
.Lshift_tokens:
    incq %r14
    cmpq %r9, %r14
    jae .Lshift_done
    movl (%r8,%r14,4), %eax
    movl %eax, -4(%r8,%r14,4)   # shift left to remove token
    jmp .Lshift_tokens
    
.Lshift_done:
    decq %r9
    jmp .Lnext_merge
    
.Lnext_merge:
    incq %r13
    jmp .Lmerge_loop
    
.Lmerge_done:
    popq %r14
    popq %r13
    popq %r12
    popq %rbx
    popq %rbp
    ret

# Parameters: first_token(%edi), second_token(%esi)
hash_pair_asm:
    pushq %rbp
    movq %rsp, %rbp
    
    movl %edi, %eax
    movl %esi, %edx
    
    imull $2654435761, %eax     # golden ratio constant (2^32 / φ)
    imull $2654435761, %edx
    
    xorl %edx, %eax
    
    shrl $16, %eax              # upper bits better diston
    andl $0xFFFF, %eax
    
    popq %rbp
    ret

# Parameters: pairs_array(%rdi), array_length(%rsi), result_ptr(%rdx)
find_best_pair_asm:
    pushq %rbp
    movq %rsp, %rbp
    pushq %rbx
    pushq %r12
    pushq %r13
    
    movq %rdi, %r8
    movq %rsi, %r9
    movq %rdx, %r10
    
    movl $0, (%r10)
    movl $0, 4(%r10)
    movq $0, 8(%r10)
    
    cmpq $0, %r9
    je .Lfind_done
    
    movq 8(%r8), %r12           # assume first pair is best
    movq $0, %r11
    movq $1, %rax
    
.Lfind_loop:
    cmpq %r9, %rax
    jae .Lfind_done
    
    movq %rax, %rbx
    imulq $16, %rbx
    movq 8(%r8,%rbx,1), %rcx
    
    cmpq %r12, %rcx
    jbe .Lnext_find
    
    movq %rcx, %r12
    movq %rax, %r11
    
.Lnext_find:
    incq %rax
    jmp .Lfind_loop
    
.Lfind_done:
    movq %r11, %rax
    imulq $16, %rax
    
    movl (%r8,%rax,1), %ebx
    movl %ebx, (%r10)
    movl 4(%r8,%rax,1), %ebx
    movl %ebx, 4(%r10)
    movq 8(%r8,%rax,1), %rbx
    movq %rbx, 8(%r10)
    
    popq %r13
    popq %r12
    popq %rbx
    popq %rbp
    ret