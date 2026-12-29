/* HSTMATCH module=EBOOT.BIN start=0x001014e8 end=0x00101590 symbol=FUN_001014e8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent (Codex, gpt-6.3-astra): type the buffer passed to reserve; exact match verified; names and types await human review. */
extern void FUN_00107174(void *, unsigned int);
extern void FUN_00101798(void *, unsigned int, int, int, int, int, unsigned int);
typedef struct ByteBuffer {
    void *data;
    unsigned int size;
    unsigned int capacity;
} ByteBuffer;

typedef struct Obj {
    char pad00[0x10];
    ByteBuffer buffer;
} Obj;
void FUN_001014e8(Obj *self, const unsigned char *input, unsigned int count) {
  if (self->buffer.size == 0 && self->buffer.capacity < count)
    FUN_00107174(&self->buffer, count);
  for (int i = 0; i < (int)count; ++i)
    FUN_00101798(self, input[i], -1, 0, 0, -1, 0x80808080);
}
