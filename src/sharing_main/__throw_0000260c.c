/* HSTMATCH module=hstp_trans_main.prx start=0x0000260c end=0x00002688 symbol=__throw lang=c99 */
/* Reconstruction by an AI agent from the disassembly (Claude Code, claude-opus-5-6); exact match verified; the original is assembly, and so is this; names and types await human review. */
/* Throws a C++ exception: a0 is the type, a1 the object, a2 its destructor. It stores the saved registers of the
   function that throws in a record on the stack and gives that record to the handler. A compiled function could
   have changed them before its first statement, so C cannot say it. The handler does not return. */
extern void FUN_000011b0(void);

asm void __throw(void)
{
    .set noreorder
    addu $v0,$sp,$zero          /* the stack pointer of the function that throws */
    addiu $sp,$sp,-312          /* room for the record */
    sw $s0,96($sp)              /* the saved registers */
    sw $s1,100($sp)
    sw $s2,104($sp)
    sw $s3,108($sp)
    sw $s4,112($sp)
    sw $s5,116($sp)
    sw $s6,120($sp)
    sw $s7,124($sp)
    sw $s8,152($sp)
    swc1 $f20,264($sp)          /* the saved float registers */
    swc1 $f21,268($sp)
    swc1 $f22,272($sp)
    swc1 $f23,276($sp)
    swc1 $f24,280($sp)
    swc1 $f25,284($sp)
    swc1 $f26,288($sp)
    swc1 $f27,292($sp)
    swc1 $f28,296($sp)
    swc1 $f29,300($sp)
    swc1 $f30,304($sp)
    swc1 $f31,308($sp)
    sw $v0,20($sp)
    sw $v0,28($sp)
    sw $ra,16($sp)              /* where the throw is */
    sw $a0,0($sp)               /* the type */
    sw $a1,4($sp)               /* the object */
    sw $a2,8($sp)               /* the destructor */
    jal FUN_000011b0
    addu $a0,$sp,$zero          /* (delay slot) the record */
}
