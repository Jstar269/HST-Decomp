/* HSTMATCH module=hstp_trans_main.prx start=0x00109a44 end=0x00109b08 symbol=FUN_00109a44 lang=c99 */
/* Clone of src/eboot/dir_open_00104118.c (hstclone.py tag c43): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the count and the position of the last separator are locals of their own; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: constructed object kept as a pointer and passed on (null stays null, no zero-extend through u32); exact match verified; names and types await human review. */
#include "hst/types.h"

#define FILE_OBJ_SIZE 0x10 /* allocation size of the opened-file object */
#define PATH_SIZE 256      /* directory path buffer */

struct CsvFile;

typedef struct DirLoader {
  char pad00[0x1c];
  struct CsvFile *file;    /* 0x1c opened file object */
  char *dir_path;          /* 0x20 directory part of the path (points at the caller's buffer) */
} DirLoader;

extern const char DAT_0037f7fc[];
extern const char DAT_0037fa34[];
extern void *FUN_00000bcc(int size);
extern char *FUN_000149a8(char *to, const char *from);
extern char *FUN_00014cfc(const char *text, int c);
extern struct CsvFile *FUN_00065884(struct CsvFile *self);
extern int FUN_00065ab8(struct CsvFile *self, const char *name, int skip, const char *separators);
extern int FUN_00065fa4(struct CsvFile *self);
extern void FUN_0010532c(const char *format, ...);
extern void FUN_00109b20(DirLoader *self, const char *name, u32 arg);

/* Opens name through a new file object; when it has rows, records its directory part and goes on loading, else reports the failure. */
void FUN_00109a44(DirLoader *self, const char *name, u32 arg)
{
  char path[PATH_SIZE];
  struct CsvFile *file;
  int rows;

  file = (struct CsvFile *)FUN_00000bcc(FILE_OBJ_SIZE);
  if (file != 0) {
    file = FUN_00065884(file);
  }
  self->file = file;
  FUN_00065ab8(file, name, 1, DAT_0037f7fc);
  rows = FUN_00065fa4(self->file);
  if (rows < 1) {
    FUN_0010532c(DAT_0037fa34, name);
  } else {
    FUN_000149a8(path, name);
    FUN_00014cfc(path, '/')[1] = 0;
    self->dir_path = path;
    FUN_00109b20(self, name, arg);
  }
}
