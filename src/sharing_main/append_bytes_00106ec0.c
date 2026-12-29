/* HSTMATCH module=hstp_trans_main.prx start=0x00106ec0 end=0x00106f68 symbol=FUN_00106ec0 lang=c99 */
/* Clone of src/eboot/append_bytes_001014e8.c (hstclone.py tag u1r1s) corrected by an AI agent (Codex, gpt-6.3-astra): type the buffer passed to reserve; exact match verified; names and types await human review. */
extern void FUN_0010cf34(void *, unsigned int);
extern void FUN_00107170(void *, unsigned int, int, int, int, int, unsigned int);
typedef struct ByteBuffer {
    void *data;
    unsigned int size;
    unsigned int capacity;
} ByteBuffer;

typedef struct Obj {
    char pad00[0x10];
    ByteBuffer buffer;
} Obj;
void FUN_00106ec0(Obj *self, const unsigned char *input, unsigned int count) {
  if (self->buffer.size == 0 && self->buffer.capacity < count)
    FUN_0010cf34(&self->buffer, count);
  for (int i = 0; i < (int)count; ++i)
    FUN_00107170(self, input[i], -1, 0, 0, -1, 0x80808080);
}
