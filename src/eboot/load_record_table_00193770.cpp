/* HSTMATCH module=EBOOT.BIN start=0x00193770 end=0x001938d8 symbol=FUN_00193770 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the file and the table are records with their members in place of offsets, and the file is released through an inline function; exact match verified; names and types await human review. */
/* Loads the table of records from its file unless it is there already. Returns 1 when it was loaded now, 0 otherwise,
   also when the size of the file does not fit its count. */
struct Record {
    int words[39];
};

struct RecordFile {
    int count;
    Record records[1];
};

struct RecordTable {
    int count;
    Record *records;

    RecordTable() : count(0), records(0) {}
};

extern "C" {
extern RecordTable *DAT_00341730;
extern const char *DAT_002e1420;
extern unsigned char DAT_002e1524;
extern char DAT_0008d650;               /* the constructor of a record */
RecordFile *FUN_0004cad0(const char *path, int *size, int align, int mode);
void FUN_00011090(void *to, const void *from, int bytes);
void *FUN_00000a90(unsigned size);
Record *FUN_000008d8(void *memory, void *constructor, void *destructor, unsigned size, unsigned count);
void FUN_000104e0(void *file);
}

void *operator new(unsigned size) throw();

static inline void FileFree(void *file)
{
    if (file != 0)
        FUN_000104e0(file);
}

extern "C" int FUN_00193770(void)
{
    int size;
    int count;
    int loaded = 0;

    if (DAT_00341730 == 0) {
        RecordFile *file = FUN_0004cad0(DAT_002e1420, &size, 16, 1);
        if (file != 0) {
            FUN_00011090(&count, file, sizeof(file->count));
            if (size == count * (int)sizeof(Record) + 4) {
                DAT_00341730 = new RecordTable;
                if (DAT_00341730 != 0) {
                    DAT_00341730->records = FUN_000008d8(FUN_00000a90(count * sizeof(Record) + 16), &DAT_0008d650, 0,
                                                         sizeof(Record), count);
                    DAT_00341730->count = count;
                    FUN_00011090(DAT_00341730->records, file->records, count * sizeof(Record));
                    if (DAT_002e1524 != 0)
                        DAT_002e1524 = 0;
                    loaded = 1;
                }
            }
            FileFree(file);
        }
    }
    return loaded;
}
