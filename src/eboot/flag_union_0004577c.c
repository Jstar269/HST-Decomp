/* HSTMATCH module=EBOOT.BIN start=0x0004577c end=0x000457b4 symbol=FUN_0004577c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the inline storage and external pointer; exact match verified; names and types await human review. */
typedef struct {
  char pad00[0xc];
  union {
    unsigned flags;
    struct {
      unsigned short tag;
      char local[6];
    } text;
  } storage;
  char *external;
} Buffer;

extern void FUN_000457b4(Buffer *);

char *FUN_0004577c(Buffer *buffer)
{
  FUN_000457b4(buffer);
  if (buffer->storage.flags & 1)
    return buffer->external;
  return buffer->storage.text.local;
}
