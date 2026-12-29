/* HSTMATCH module=hstp_trans_main.prx start=0x00110adc end=0x00110be0 symbol=FUN_00110adc lang=c99 */
/* Clone of src/eboot/text_set_relocate_0010ad1c.c (hstclone.py tag c064507): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): typed header, groups and string offsets; exact match verified; names and types await human review. */
/* One group of strings. In the file both levels hold offsets from its start; loading adds the address of the file. */
typedef struct TextGroup {
    int strings;            /* 0x00 table of `count` string offsets */
    int count;              /* 0x04 */
    int unk8;
} TextGroup;

/* A 'TO1' text file: its header and, behind it, the groups. */
typedef struct TextFile {
    char magic[4];
    int unk4;
    int groupCount;         /* 0x08 */
    int unkc;
    TextGroup groups[];     /* 0x10 */
} TextFile;

typedef struct TextBank {
    unsigned char ownsBuffer;
    char *base;             /* 0x04 the loaded file, zero until then */
    TextFile *file;         /* 0x08 */
    TextGroup *groups;      /* 0x0c */
} TextBank;

extern char DAT_0037ff6c[];
extern void FUN_00012ad0(const char *);

/* Takes a loaded text file into the bank and turns its offsets into addresses. */
int FUN_00110adc(TextBank *bank, char *data)
{
    int i;
    int j;
    int *string;

    if (bank->base != 0) {
        return 0;
    }
    bank->base = data;
    bank->file = (TextFile *)data;
    if (data[0] != 'T' || data[1] != 'O' || data[2] != '1') {
        FUN_00012ad0(DAT_0037ff6c);
        return 0;
    }
    bank->groups = ((TextFile *)bank->base)->groups;
    for (i = 0; i < bank->file->groupCount; i++) {
        bank->groups[i].strings += (int)bank->base;
        string = (int *)bank->groups[i].strings;
        for (j = 0; j < bank->groups[i].count; j++) {
            *string = *string + (int)bank->base;
            string++;
        }
    }
    return 1;
}
