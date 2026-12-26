/* HSTMATCH module=hstp_trans_main.prx start=0x00094ce4 end=0x00094e8c symbol=FUN_00094ce4 lang=c++ */
/* Clone of src/eboot/name_split_00092e50.cpp (hstclone.py tag r28b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lanes api-hstm and terraflex); exact match verified; names and types await human review. */
/* Finds the file name and the bare name of the loader's current record (built from the record, or cut out of the
   first listed name between ':' and '_') and creates the item for it. */
#pragma inline_depth(8)
enum { MAX_NAME = 64 };
struct Record {
    char pad00[0x62];
    signed char kind : 4;   /* 0x62 */
};
struct Database;
struct Info {
    char pad000[0x1b4];
    int id;                 /* 0x1b4 */
    short variant;          /* 0x1b8 */
};
struct Name {
    int unk00;
    char *text;             /* 0x04 */
};
struct NameList {
    int unk00;
    Name **names;           /* 0x04 */
    Name *GetName(int i) const { return names[i]; }
};
struct Loader {
    char pad00[0x50];
    Info *info;             /* 0x50 */
    char pad54[0x70 - 0x54];
    NameList *list;         /* 0x70 */
};
extern "C" {
extern Database *DAT_003e1e48;
extern const char DAT_00378c30[];
char *FUN_000149a8(char *to, const char *from); /* strcpy */
char *FUN_00014b74(char *to, const char *from, unsigned size); /* strncpy */
char *FUN_00014cfc(const char *text, int c); /* strrchr */
void FUN_0005fa04(Info *info, int arg1, int arg2, int arg3, int arg4, const char *prefix, const char *file, const char *name);
void FUN_00094f28(Loader *self, char *file, char *name, int id, int variant);
Record *FUN_000dca74(Database *database, int table, int id);
}

extern "C" void FUN_00094ce4(Loader *self, int arg1, int arg2, int arg3, int arg4, bool prefixed)
{
    if (self->info == 0)
        return;
    int id = self->info->id;
    Record *record = FUN_000dca74(DAT_003e1e48, 0, id);
    if (record == 0)
        return;
    char file[MAX_NAME];
    char name[MAX_NAME];
    bool found = false;
    const char *prefix = 0;
    if (prefixed)
        prefix = DAT_00378c30;
    if (record->kind == 0) {
        if (prefixed && self->list) {
            Name *item = self->list->GetName(0);
            if (item && item->text) {
                char *text = item->text;
                const char *start = FUN_00014cfc(text, ':');
                if (start == 0)
                    start = text;
                else
                    start++;
                const char *end = FUN_00014cfc(text, '_');
                if (end) {
                    int length = end + 1 - start;
                    FUN_00014b74(file, start, length);
                    file[length] = 0;
                    FUN_000149a8(name, file);
                    found = true;
                }
            }
        } else {
            found = true;
        }
    } else {
        FUN_00094f28(self, file, name, id, self->info->variant);
        found = true;
    }
    if (found)
        FUN_0005fa04(self->info, arg1, arg2, arg3, arg4, prefix, file, name);
}
