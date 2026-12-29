/* HSTMATCH module=hstp_trans_main.prx start=0x0004587c end=0x000458b4 symbol=FUN_0004587c lang=c99 */
/* Clone of src/eboot/flag_union_0004577c.c (hstclone.py tag dsn8b): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the inline storage and external pointer; exact match verified; names and types await human review. */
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

extern void FUN_000458b4(Buffer *);

char *FUN_0004587c(Buffer *buffer)
{
  FUN_000458b4(buffer);
  if (buffer->storage.flags & 1)
    return buffer->external;
  return buffer->storage.text.local;
}
