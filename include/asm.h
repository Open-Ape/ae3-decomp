#ifndef ASM_H
#define ASM_H

/* For the assembly sources (src/asm/). They hold only functions that were written in assembly in the original program
   (config/original_asm.txt); compiled code gets a C or C++ source.

   Every instruction is written out: the assembler neither fills delay slots nor expands anything by itself, except
   `la`, `li` and `move`. An instruction in a delay slot is indented by one more space.

   The EE, the main processor, is a MIPS with additions. The ones that occur in these sources:

     lq, sq                          load, store all 128 bits of a general register
     padduw, paddh                   add word by word (4 words), halfword by halfword (8 halfwords)
     psllh, psrlh, psrah             shift every halfword: left, right, right and keep the sign
     pminh, pmaxh                    halfword by halfword the smaller, the larger value (signed)
     pcgth                           all bits set in every halfword where the first value is greater (signed), else 0
     por, pnor                       or, nor of all 128 bits
     pextlb, pextub  rd, zero, rt    the lower, the upper 8 bytes of rt, each widened to a halfword
     ppacb   rd, rs, rt              the reverse: the low bytes of the 8 halfwords in rt, then of those in rs
     pcpyld  rd, rs, rt              the lower half of rt, then the lower half of rs
     qfsrv   rd, rs, rt              16 of the 32 bytes in rt (the first 16) and rs, beginning at byte number SA. SA is
                                     a register of its own: mtsab sets it in bytes, mtsah in halfwords, mfsa and mtsa
                                     copy it as it is
     mthi1, mtlo1, mfhi1, mflo1      HI and LO of the second multiplier
     sync.l, sync.p                  wait until the loads and stores, until the instructions before this one are done */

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

/* LEAF(name) ... END(name): a global function in .text. (MIPS sources use the name LEAF for functions that call no
   others; here it stands for all.) `.set noreorder` comes after `.align`: the other way round, the assembler puts nops
   in front of the first function of a file. */
#define LEAF(name) \
    .text; \
    .align 3; \
    .set noreorder; \
    .globl name; \
    .type name, @function; \
name:

#define END(name) \
    .size name, . - name; \
    .set reorder

#endif
