/* HSTMATCH module=hstp_trans_main.prx start=0x0000100c end=0x00001040 symbol=__ptmf_scall lang=c99 */
/* Reconstruction by an AI agent from the disassembly (Claude Code, claude-opus-5-6); exact match verified; the original is assembly, and so is this; names and types await human review. */
/* Calls through a C++ pointer to member. $t9 points at the pointer: the offset to add to `this`, the offset of the
   virtual table entry (negative when the function is not virtual), and the function itself or the offset of the
   virtual table pointer in the object. The argument registers stay as the caller set them, which C cannot say. */
asm void __ptmf_scall(void)
{
    .set noreorder
    .set noat
    lw $at,0($t9)               /* what to add to `this` */
    lw $t8,4($t9)               /* offset in the virtual table, or negative */
    lw $t9,8($t9)               /* the function, or the offset of the virtual table pointer */
    bltz $t8,not_virtual        /* not virtual: t9 is the function */
    addu $a0,$a0,$at            /* (delay slot) adjust `this` */
    addu $t9,$a0,$t9
    lw $t9,0($t9)               /* the virtual table */
    nop
    addu $t9,$t9,$t8
    lw $t9,0($t9)               /* the function */
    nop
not_virtual:
    jr $t9                      /* it returns to our caller */
    nop
}
