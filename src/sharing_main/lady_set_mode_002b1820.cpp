/* HSTMATCH module=hstp_trans_main.prx start=0x002b1820 end=0x002b1b64 symbol=FUN_002b1820 rodata=0x002dc0b0 lang=c++ helpers=FUN_002aff58@0x002aff58-0x002aff84 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s2, Sonnet 5.6); exact match verified; names and types await human review. */
struct Row { int head[3]; int stamp; };
extern "C" {
static void FUN_002aff58(...) {}
}
extern "C" {
extern const char DAT_002dc3e4[], DAT_002dc3d0[], DAT_002dc3c0[], DAT_002dc394[], DAT_002dc380[], DAT_002dc370[];
extern const char DAT_002dc494[], DAT_002dc480[], DAT_002dc470[], DAT_002dc444[], DAT_002dc430[], DAT_002dc420[];
extern const char DAT_002dc410[];
}
struct MenuTable {
    int rowNum; Row *rows; int labelNum; int labels[1];
    Row *GetRow(int label, int offset)
    {
        if (!(label < labelNum)) {
            FUN_002aff58(DAT_002dc3e4, DAT_002dc3d0, DAT_002dc3c0, 594);
            for (;;) {}
        }
        int index = offset + labels[label];
        if (!(index < rowNum)) {
            FUN_002aff58(DAT_002dc394, DAT_002dc380, DAT_002dc370, 596);
            for (;;) {}
        }
        return &rows[index];
    }
    int GetStamp(int label, int offset)
    {
        if (!(label < labelNum)) {
            FUN_002aff58(DAT_002dc494, DAT_002dc480, DAT_002dc470, 602);
            for (;;) {}
        }
        int index = offset + labels[label];
        if (!(index < rowNum)) {
            FUN_002aff58(DAT_002dc444, DAT_002dc430, DAT_002dc420, 604);
            for (;;) {}
        }
        return rows[index].stamp;
    }
};
struct Stamp { unsigned char state; char pad[4]; };
struct Profile {
    char pad0[0xff3]; unsigned char unlockA; unsigned char unlockB;
    char pad1[0x3444 - 0xff5]; Stamp stamps[12];
    Stamp *GetStampRecord(int i) { if (i >= 0 && i < 12) return &stamps[i]; return 0; }
};
struct SaveData {
    char pad0[0x80]; Profile profile;
};
struct Effect { void *obj; void *sub; int type; };
struct Lady {
    char pad0[0x1b0]; int mode; int time; int label; char pad1[0x1c4 - 0x1bc]; int cursor; char pad2[4]; MenuTable *table;
    char pad3[4]; Effect *effect; char pad4[0x1e4 - 0x1d8]; unsigned char shown; char pad5[0x1fc - 0x1e5]; unsigned char busy;
};
extern "C" {
void FUN_002b0ca4(Lady *self, Row *row, int flag);
void FUN_0022b474(void *obj, float x, float y);
void FUN_00230c40(void *obj);
void FUN_0022b498(void *obj, int anim, int flag);
extern SaveData *DAT_003ea8e8;
}
extern "C" void FUN_002b1820(Lady *self, int mode)
{
    self->mode = mode;
    self->time = 0;
    switch (self->mode) {
    case 0:
        self->shown = 0;
        break;
    case 1:
        self->cursor = 0;
        self->busy = 0;
        FUN_002b0ca4(self, self->table->GetRow(self->label, self->cursor), 0);
        break;
    case 4:
        self->cursor = 0;
        FUN_002b0ca4(self, self->table->GetRow(self->label, self->cursor), 1);
        break;
    case 2: {
        int stamp = self->table->GetStamp(self->label, self->cursor);
        if (stamp > 0)
            FUN_002aff58(DAT_002dc410, stamp);
        int type = stamp - 1;
        Effect *e = self->effect;
        e->type = type;
        if (type == 2) {
        } else if (type == 1) {
            DAT_003ea8e8->profile.GetStampRecord(type)->state = 4;
        } else if (type == 0) {
            DAT_003ea8e8->profile.unlockA = 4;
            DAT_003ea8e8->profile.unlockB = 4;
        }
        FUN_0022b474(e->obj, 100.0f, 136.0f);
        if (type == 2)
            FUN_00230c40(e->sub);
        else if (type == 1)
            FUN_0022b498(e->obj, 13, 0);
        else if (type == 0)
            FUN_0022b498(e->obj, 8, 0);
        break;
    }
    case 3:
    case 5:
        break;
    }
}
