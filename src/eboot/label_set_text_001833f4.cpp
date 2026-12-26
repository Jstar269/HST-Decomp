/* HSTMATCH module=EBOOT.BIN start=0x001833f4 end=0x0018379c symbol=FUN_001833f4 lang=c++ */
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
extern const char *DAT_002e082c;      /* separator */
extern const char DAT_002e097c[];     /* "%s%s%s%s%s" */
Rule *FUN_0016bc70();
const char *FUN_001fea10(int bank, int group, int index);
const char *FUN_001fecb4(int stage);
const char *FUN_001fec00(int index);
void FUN_00110a78(void *label, const char *text, int restart);
int FUN_000143b0(char *, const char *, ...);
int FUN_00014a40(const char *);
void *FUN_00000a90(unsigned int size);
char *FUN_000149a8(char *, const char *);
int FUN_00014934(const char *, const char *);
void FUN_000009e4(void *);
}

/* Builds the message bar text of the record under the cursor: a notice, or the item and its description. */
extern "C" void FUN_001833f4(MessageBar *self, int id, int item, int action_first, const Cursor *cursor)
{
    Record *record = cursor->Current();
    if (self->label == 0)
        return;
    if (id == ID_NONE) {
        FUN_00110a78(self->label, FUN_001fea10(18, 24, 2), 0);
        return;
    }
    if (id == ID_RANDOM) {
        FUN_00110a78(self->label, FUN_001fea10(18, 24, 1), 0);
        return;
    }
    bool named = false;
    const char *action = 0;
    if (FUN_0016bc70()->free) {
        named = true;
        action = FUN_001fea10(18, 26, 0);
    } else if (record->closed) {
        FUN_00110a78(self->label, FUN_001fea10(18, 22, 0), 0);
    } else if (record->hidden) {
        FUN_00110a78(self->label, FUN_001fea10(18, 22, 1), 0);
    } else if (record->limited) {
        const char *format;
        switch (FUN_0016bc70()->stageCount) {
        case 1: {
            int first = FUN_0016bc70()->Stage(0);
            format = FUN_001fea10(18, 22, 2);
            FUN_000143b0(self->text, format, FUN_001fecb4(first));
            break;
        }
        case 2: {
            int first = FUN_0016bc70()->Stage(0);
            int second = FUN_0016bc70()->Stage(1);
            format = FUN_001fea10(18, 22, 3);
            const char *name = FUN_001fecb4(first);
            FUN_000143b0(self->text, format, name, FUN_001fecb4(second));
            break;
        }
        }
        FUN_00110a78(self->label, self->text, 0);
    } else {
        named = true;
        action = FUN_001fea10(18, 23, id);
    }
    if (named) {
        const char *name = FUN_001fea10(13, 0, item);
        const char *description = FUN_001fec00(item);
        FUN_00014a40(DAT_002e082c);
        FUN_00014a40(name);
        FUN_00014a40(action);
        FUN_00014a40(description);
        char *old = (char *)FUN_00000a90(TEXT_SIZE);
        FUN_000149a8(old, self->text);
        if (action_first)
            FUN_000143b0(self->text, DAT_002e097c, action, DAT_002e082c, name, DAT_002e082c, description);
        else
            FUN_000143b0(self->text, DAT_002e097c, name, DAT_002e082c, description, DAT_002e082c, action);
        if (FUN_00014934(old, self->text) == 0)
            FUN_00110a78(self->label, self->text, 0);
        else
            FUN_00110a78(self->label, self->text, 1);
        if (old)
            FUN_000009e4(old);
    }
}
