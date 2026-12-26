/* HSTMATCH module=hstp_trans_main.prx start=0x00235358 end=0x002354e0 symbol=FUN_00235358 lang=c++ */
/* Clone of src/eboot/panel_idle_00225de4.cpp (hstclone.py tag r25b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */
/* True when every part of the panel has finished its fade. */
struct Fade {
    char pad[0x78];
    float left; /* 0x78 */
    bool IsOver() const { return left <= 0.0f; }
};
struct Gauge {
    char pad[0x64];
    int id;       /* 0x64 */
    Fade *fade;   /* 0x68 */
    bool IsIdle() const { return id < 0 || fade->IsOver(); }
};
struct Button {
    char pad[0x55];
    unsigned char held; /* 0x55 */
    char pad56[0x60 - 0x56];
    int id;       /* 0x60 */
    Fade *fade;   /* 0x64 */
    bool IsIdle() const { return id < 0 || fade->IsOver(); }
    bool IsFree() const { return IsIdle() && !held; }
};
struct Label {
    char pad[0x60];
    int id;       /* 0x60 */
    int pad64;
    Fade *fade;   /* 0x68 */
    bool IsIdle() const { return id < 0 || fade->IsOver(); }
};
struct Meter {
    char pad[0x64];
    int id;       /* 0x64 */
    int pad68;
    Fade *fade;   /* 0x6c */
    bool IsPast() const;
    bool IsIdle() const { return IsPast() || fade->IsOver(); }
};
struct Panel {
    char pad[8];
    Gauge *left;    /* 0x08 */
    Gauge *right;   /* 0x0c */
    Button *button; /* 0x10 */
    int pad14;
    Label *label;   /* 0x18 */
    Meter *meter;   /* 0x1c */
};
struct Screen {
    char pad[0x3c];
    Panel *panel; /* 0x3c */
};
extern "C" int DAT_00398360;
inline bool Meter::IsPast() const { return id < 0 || id > DAT_00398360; }

extern "C" bool FUN_00235358(Screen *self)
{
    Panel *panel = self->panel;
    bool idle = true;
    idle &= panel->left->IsIdle();
    idle &= panel->right->IsIdle();
    idle &= panel->button->IsFree();
    idle &= panel->label->IsIdle();
    idle &= panel->meter->IsIdle();
    return idle;
}
