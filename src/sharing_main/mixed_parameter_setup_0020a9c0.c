/* HSTMATCH module=hstp_trans_main.prx start=0x0020a9c0 end=0x0020aa34 symbol=FUN_0020a9c0 lang=c99 */
/* Clone of src/eboot/mixed_parameter_setup_001fc2a8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p128a) corrected by an AI agent: interleaved integer and float arguments and materialized the scaled index before adding the object base; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/part_holder.h"

extern void FUN_000f3588(void *slot,u32 *unk78,float param_3,float param_4,int param_5,int param_6,float param_7,float param_8,float param_9);
extern void FUN_00105470();
extern void FUN_00108aec();

/* Part B refresh: show its widget unless enabled, then start the current slot. */
void FUN_0020a9c0(PartB *part)
{
  FUN_00105470(part->widget7c,(part->enabled != 0) ^ 1);
  FUN_00108aec(part);
  FUN_000f3588(part->slot[part->cur],
               part->unk78,0.0f,0.0f,0,0,1.0f,1.0f,1.0f);
}
