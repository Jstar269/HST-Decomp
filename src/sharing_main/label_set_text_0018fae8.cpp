/* HSTMATCH module=hstp_trans_main.prx start=0x0018fae8 end=0x0018fe90 symbol=FUN_0018fae8 lang=c++ */
/* Hand-written reconstruction (lane p6, Claude Sonnet 5.6) from the disassembly, starting from wip/label_set_text_001833f4.cpp (lane small); exact match verified; names and types await human review. */

#define TEXT_SIZE 2048

struct Rule {
    char pad00[0x43];
    unsigned char free;       /* 0x43 */
    char pad44[0x80 - 0x44];
    int stages[2];            /* 0x80 */
    int stageCount;           /* 0x88 */
    int Stage(int i) const { return i < stageCount ? stages[i] : 0; }
};

struct Record {
    char pad00[8];
    unsigned char closed;     /* 0x08 */
    char pad09[2];
    unsigned char hidden;     /* 0x0b */
    unsigned char limited;    /* 0x0c */
};

struct Column {
    Record **items;
    int count;
    int capacity;
};

struct Cursor {
    int unk00;
    int row;                  /* 0x04 */
    int column;               /* 0x08 */
    char pad0c[0x18 - 0x0c];
    Column *columns;          /* 0x18 */
    Record *Current() const { return columns[column].items[row]; }
};

struct MessageBar {
    int unk0000;
    void *label;              /* 0x0004 */
    char pad0008[0x1744 - 8];
    char text[TEXT_SIZE];     /* 0x1744 */
};

enum { ID_NONE = 0x7fff, ID_RANDOM = 0x7ffe };

extern "C" {
extern const char *DAT_00387e64;      /* separator */
extern const char DAT_00387fb4[];     /* "%s%s%s%s%s" */
Rule *FUN_00177e98();
const char *FUN_0020d1e0(int bank, int group, int index);
const char *FUN_0020d484(int stage);
const char *FUN_0020d3d0(int index);
void FUN_0011988c(void *label, const char *text, int restart);
int FUN_000143b0(char *, const char *, ...);
int FUN_00014a40(const char *);
void *FUN_00000a90(unsigned int size);
char *FUN_000149a8(char *, const char *);
int FUN_00014934(const char *, const char *);
void FUN_000009e4(void *);
}

/* Builds the message bar text of the record under the cursor: a notice, or the item and its description. */
extern "C" void FUN_0018fae8(MessageBar *self, int id, int item, int action_first, const Cursor *cursor)
{
    Record *record = cursor->Current();
    if (self->label == 0)
        return;
    if (id == ID_NONE) {
        FUN_0011988c(self->label, FUN_0020d1e0(18, 24, 2), 0);
        return;
    }
    if (id == ID_RANDOM) {
        FUN_0011988c(self->label, FUN_0020d1e0(18, 24, 1), 0);
        return;
    }
    bool named = false;
    const char *action = 0;
    if (FUN_00177e98()->free) {
        named = true;
        action = FUN_0020d1e0(18, 26, 0);
    } else if (record->closed) {
        FUN_0011988c(self->label, FUN_0020d1e0(18, 22, 0), 0);
    } else if (record->hidden) {
        FUN_0011988c(self->label, FUN_0020d1e0(18, 22, 1), 0);
    } else if (record->limited) {
        const char *format;
        switch (FUN_00177e98()->stageCount) {
        case 1: {
            int first = FUN_00177e98()->Stage(0);
            format = FUN_0020d1e0(18, 22, 2);
            FUN_000143b0(self->text, format, FUN_0020d484(first));
            break;
        }
        case 2: {
            int first = FUN_00177e98()->Stage(0);
            int second = FUN_00177e98()->Stage(1);
            format = FUN_0020d1e0(18, 22, 3);
            const char *name = FUN_0020d484(first);
            FUN_000143b0(self->text, format, name, FUN_0020d484(second));
            break;
        }
        }
        FUN_0011988c(self->label, self->text, 0);
    } else {
        named = true;
        action = FUN_0020d1e0(18, 23, id);
    }
    if (named) {
        const char *name = FUN_0020d1e0(13, 0, item);
        const char *description = FUN_0020d3d0(item);
        FUN_00014a40(DAT_00387e64);
        FUN_00014a40(name);
        FUN_00014a40(action);
        FUN_00014a40(description);
        char *old = (char *)FUN_00000a90(TEXT_SIZE);
        FUN_000149a8(old, self->text);
        if (action_first)
            FUN_000143b0(self->text, DAT_00387fb4, action, DAT_00387e64, name, DAT_00387e64, description);
        else
            FUN_000143b0(self->text, DAT_00387fb4, name, DAT_00387e64, description, DAT_00387e64, action);
        if (FUN_00014934(old, self->text) == 0)
            FUN_0011988c(self->label, self->text, 0);
        else
            FUN_0011988c(self->label, self->text, 1);
        if (old)
            FUN_000009e4(old);
    }
}
