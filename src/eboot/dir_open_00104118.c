/* HSTMATCH module=EBOOT.BIN start=0x00104118 end=0x001041dc symbol=FUN_00104118 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: constructed object kept as a pointer and passed on (null stays null, no zero-extend through uint); readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): the count and the position of the last separator are locals of their own; exact match verified; names and types await human review. */
#include "hst/types.h"

#define FILE_OBJ_SIZE 0x10 /* allocation size of the opened-file object */
#define PATH_SIZE 256      /* directory path buffer */

struct CsvFile;

typedef struct DirLoader {
  char pad00[0x1c];
  struct CsvFile *file;    /* 0x1c opened file object */
  char *dir_path;          /* 0x20 directory part of the path (points at the caller's buffer) */
} DirLoader;

extern const char DAT_002d8a5c[];
extern const char DAT_002d8c60[];
extern void *FUN_00000bcc(int size);
extern char *FUN_000149a8(char *to, const char *from);
extern char *FUN_00014cfc(const char *text, int c);
extern struct CsvFile *FUN_000649c0(struct CsvFile *self);
extern int FUN_00064bf4(struct CsvFile *self, const char *name, int skip, const char *separators);
extern int FUN_000650e0(struct CsvFile *self);
extern void FUN_001006b0(const char *format, ...);
extern void FUN_001041f4(DirLoader *self, const char *name, u32 arg);

/* Opens name through a new file object; when it has rows, records its directory part and goes on loading, else reports the failure. */
void FUN_00104118(DirLoader *self, const char *name, u32 arg)
{
  char path[PATH_SIZE];
  struct CsvFile *file;
  int rows;

  file = (struct CsvFile *)FUN_00000bcc(FILE_OBJ_SIZE);
  if (file != 0) {
    file = FUN_000649c0(file);
  }
  self->file = file;
  FUN_00064bf4(file, name, 1, DAT_002d8a5c);
  rows = FUN_000650e0(self->file);
  if (rows < 1) {
    FUN_001006b0(DAT_002d8c60, name);
  } else {
    FUN_000149a8(path, name);
    FUN_00014cfc(path, '/')[1] = 0;
    self->dir_path = path;
    FUN_001041f4(self, name, arg);
  }
}
