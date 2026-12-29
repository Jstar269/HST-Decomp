/* HSTMATCH module=hstp_trans_main.prx start=0x0027c1d8 end=0x0027c26c symbol=FUN_0027c1d8 lang=c99 */
/* Clone of src/eboot/scale_and_route_0026b25c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: used fabsf and matched the float branch and mode arguments; readability pass; exact match verified; names and types await human review. */

/* Object whose offset value is eased. */
typedef struct EaseTarget {
  char pad0[0x60];
  float offset; /* 0x60 */
} EaseTarget;

/* Owner with a pointer to the slot that holds the target, and a flag word at 0x5c. */
typedef struct EaseOwner {
  char pad0[4];
  EaseTarget **target_slot; /* 0x04 */
  char pad8[0x5c - 8];
  int flag;                 /* 0x5c */
} EaseOwner;

extern void FUN_00108dac();
extern void FUN_0027aa2c();
extern float fabsf(float);

/* Halves the target's offset each call; once it is within 16 units, switches the layout mode (1, or 3 when the flag is set). */
void FUN_0027c1d8(EaseOwner *self)
{
  float offset;
  
  offset = (*self->target_slot)->offset;
  offset = offset + -offset * 0.5f;
  (*self->target_slot)->offset = offset;
  FUN_00108dac();
  if (fabsf(offset) < 16.0f) {
    if (self->flag == 0)
      FUN_0027aa2c(self,1);
    else
      FUN_0027aa2c(self,3);
  }
}
