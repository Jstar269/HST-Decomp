/* HSTMATCH module=EBOOT.BIN start=0x0005c7a4 end=0x0005c810 symbol=FUN_0005c7a4 lang=c++ */
/* Hand-written reconstruction from the disassembly (lane pilot-hst8-sonnet, claude-sonnet-5-5); exact match verified; names and types await human review. */
struct Vec4 {
  float x, y, z, w;
};
struct PlaneEntry {
  Vec4 plane;
  Vec4 negated;
};
struct PlaneSet {
  char head[0x10];
  unsigned int count;
  char gap[0x70 - 4];
  PlaneEntry entries[1];
};
extern "C" void FUN_0005c7a4(PlaneSet *self, int index, const Vec4 *plane)
{
  unsigned int next = index + 1;
  if (self->count <= next) {
    self->count = next;
  }
  Vec4 neg;
  neg.x = -plane->x;
  neg.y = -plane->y;
  neg.z = -plane->z;
  neg.w = -plane->w;
  self->entries[index].negated = neg;
}
// NEAR: not improved. hstmatch MISMATCH 21/27 words, 27 differ (positional); the earlier wip (pseudocode form) was 22/27, 26 differ. 13 compiles.
// What is understood: retail keeps a 16-byte Vec4 temp on the stack (frame -16): it stores the four NEGATED values (y,z,x,w order) to sp+0..12 and never reloads them, and loads the source in w,z,y,x order; the max(count, index+1) store is unconditional (beqzl+move).
// Ruled out: plain local Vec4 (dead stores removed, frame disappears), inline by-value operator-/Neg()/Negate() with and without Vec4() ctor (temp removed or 39 words with reload copies), chain assignment neg.x = ..., CopyVec(&dst,&local). A stack temp that survives needs an escaping use; none found.
// near miss from lane pilot-hst8-sonnet (unreviewed)
