/* HSTMATCH module=hstp_trans_main.prx start=0x000025a8 end=0x0000260c symbol=FUN_000025a8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (Claude Code, claude-opus-5-6); exact match verified; the original is assembly, and so is this; names and types await human review. */
/* Jumps into a catch block. a0 is the record that __throw filled, a2 the address of the block. Every saved
   register gets its value from the record, then the stack pointer, and control does not come back, which C cannot
   say. */
asm void FUN_000025a8(void)
{
    .set noreorder
    lw $s0,96($a0)              /* the saved registers */
    lw $s1,100($a0)
    lw $s2,104($a0)
    lw $s3,108($a0)
    lw $s4,112($a0)
    lw $s5,116($a0)
    lw $s6,120($a0)
    lw $s7,124($a0)
    lw $s8,152($a0)
    lwc1 $f20,264($a0)          /* the saved float registers */
    lwc1 $f21,268($a0)
    lwc1 $f22,272($a0)
    lwc1 $f23,276($a0)
    lwc1 $f24,280($a0)
    lwc1 $f25,284($a0)
    lwc1 $f26,288($a0)
    lwc1 $f27,292($a0)
    lwc1 $f28,296($a0)
    lwc1 $f29,300($a0)
    lwc1 $f30,304($a0)
    lwc1 $f31,308($a0)
    lw $sp,28($a0)              /* the stack pointer of the function with the catch block */
    lw $v0,164($a0)             /* the room that the block needs below it */
    jr $a2
    sub $sp,$sp,$v0             /* (delay slot) */
}
