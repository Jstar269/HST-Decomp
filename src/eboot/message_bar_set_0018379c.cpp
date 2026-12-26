/* HSTMATCH module=EBOOT.BIN start=0x0018379c end=0x00183954 symbol=FUN_0018379c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define TEXT_SIZE 2048

struct ItemApi {
    char pad00[0x43];
    unsigned char unk43;
};

struct MessageBar {
    int unk0000;
    void *label;            /* 0x0004 */
    char pad0008[0x1744 - 8];
    char text[TEXT_SIZE];   /* 0x1744 */
};

extern "C" {
extern char *DAT_002e082c;  /* separator */
extern char DAT_002e097c[]; /* "%s%s%s%s%s" */
ItemApi *FUN_0016bc70(void);
char *FUN_001fea10(int bank, int group, int index);
char *FUN_001fec00(int index);
int FUN_00014a40(const char *);
void *FUN_00000a90(unsigned int size);
void FUN_000009e4(void *);
char *FUN_000149a8(char *, const char *);
int FUN_00014934(const char *, const char *);
void FUN_000143b0(char *, const char *, ...);
void FUN_00110a78(void *label, char *text, int restart);
}

/* Builds the message bar text: action, item name and item text; restarts the scroll when it changed. */
extern "C" void FUN_0018379c(MessageBar *self, int item, int action_first, int choosing)
{
    char *action;
    if (choosing) {
        if (FUN_0016bc70()->unk43) {
            action = FUN_001fea10(18, 26, 1);
        } else {
            action = FUN_001fea10(18, 24, 0);
        }
    } else {
        action = FUN_001fea10(18, 24, 3);
    }
    char *name = FUN_001fea10(13, 0, item);
    char *text = FUN_001fec00(item);
    int length = FUN_00014a40(name) + FUN_00014a40(DAT_002e082c) + FUN_00014a40(action) + FUN_00014a40(text);
    char *old = (char *)FUN_00000a90(TEXT_SIZE);
    FUN_000149a8(old, self->text);
    if (action_first) {
        FUN_000143b0(self->text, DAT_002e097c, action, DAT_002e082c, name, DAT_002e082c, text);
        if (FUN_00014934(old, self->text) == 0) {
            FUN_00110a78(self->label, self->text, 0);
        } else {
            FUN_00110a78(self->label, self->text, 1);
        }
    } else {
        FUN_000143b0(self->text, DAT_002e097c, name, DAT_002e082c, text, DAT_002e082c, action);
        FUN_00110a78(self->label, self->text, 1);
    }
    if (old != 0) {
        FUN_000009e4(old);
    }
}
