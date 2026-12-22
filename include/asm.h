#ifndef ASM_H
#define ASM_H

/* For the assembly sources (src/asm/). They hold only functions that were written in assembly in the original program
   (config/original_asm.txt); compiled code gets a C or C++ source.

   Every instruction is written out: the assembler neither fills delay slots nor expands anything by itself, except
   `la`, `li` and `move`. An instruction in a delay slot is indented by one more space. */

    .set noreorder
    .set noat

/* The registers by the names the disassembly uses. */
#define zero $0
#define at $1
#define v0 $2
#define v1 $3
#define a0 $4
#define a1 $5
#define a2 $6
#define a3 $7
#define t0 $8
#define t1 $9
#define t2 $10
#define t3 $11
#define t4 $12
#define t5 $13
#define t6 $14
#define t7 $15
#define s0 $16
#define s1 $17
#define s2 $18
#define s3 $19
#define s4 $20
#define s5 $21
#define s6 $22
#define s7 $23
#define t8 $24
#define t9 $25
#define k0 $26
#define k1 $27
#define gp $28
#define sp $29
#define fp $30
#define ra $31

/* LEAF(name) ... END(name): a global function in .text. */
#define LEAF(name) \
    .text; \
    .align 3; \
    .globl name; \
    .type name, @function; \
name:

#define END(name) \
    .size name, . - name

#endif
