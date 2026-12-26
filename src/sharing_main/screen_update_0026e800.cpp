/* HSTMATCH module=hstp_trans_main.prx start=0x0026e800 end=0x0026eb50 symbol=FUN_0026e800 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s2, Sonnet 5.6); exact match verified; names and types await human review. */
struct Sprite { char pad[0xe]; unsigned short flags; };
struct SpriteSet { char pad[0x10]; Sprite **items; int count; Sprite *Get(int i) const; };
struct Menu { char pad0[0x54]; SpriteSet *sprites; char pad1[0x68 - 0x58]; int mode; };
struct Room { char pad0[0x5c]; int ready; char pad1[0x80 - 0x60]; int kind; char pad2[0x2c03 - 0x84]; unsigned char closing; };
struct Dialog {
    virtual void v0(); virtual void v1(); virtual void Update(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void Close(); virtual void v7(); virtual void v8(); virtual int Done();
};
struct Timer { int frames; };
struct Screen { char pad0[0x3c]; Room *room; Dialog *dialog; int state; int ticks; void SetState(int s); };
extern "C" {
void FUN_00292408(Room *r);
void FUN_0001dc34(void *pad, int key);
void FUN_0001de88(void *pad, int key, int on);
void FUN_001c2130(void *p, float time);
void FUN_00108f54(Menu *m, int a);
int FUN_001204dc(Menu *m);
void FUN_00244258(Timer *t, int msg);
void FUN_0026e410(const char *fmt, ...);
extern void *DAT_003751d4;
extern Menu *DAT_003ea8ec;
extern char DAT_003eaad8[];
extern Timer DAT_003f39a8;
extern const char DAT_002d0090[], DAT_002d005c[], DAT_002d0050[];
}
inline Sprite *SpriteSet::Get(int i) const
{
    if (!(count > i)) {
        FUN_0026e410(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019);
        for (;;) {}
    }
    return items[i];
}
inline void Screen::SetState(int s)
{
    state = s;
    ticks = 0;
    switch (state) {
    case 0:
        dialog->Close();
        break;
    case 1:
        FUN_001c2130(DAT_003eaad8, 0.25f);
        break;
    }
}
extern "C" void FUN_0026e800(Screen *self)
{
    self->dialog->Update();
    if (self->room->closing) {
        FUN_00292408(self->room);
        self->dialog->Close();
        return;
    }
    switch (self->state) {
    case 0:
        if (self->dialog->Done()) {
            FUN_0001dc34(DAT_003751d4, 0x2000);
            FUN_0001de88(DAT_003751d4, 0x2000, 1);
            FUN_0001dc34(DAT_003751d4, 0x4000);
            FUN_0001de88(DAT_003751d4, 0x4000, 1);
            self->SetState(1);
        }
        break;
    case 1:
        if (self->ticks >= 40) {
            if (!(DAT_003ea8ec->sprites->Get(0)->flags & 3) && DAT_003ea8ec->mode == 6) {
                if (FUN_001204dc(DAT_003ea8ec)) {
                    FUN_00292408(self->room);
                    self->dialog->Close();
                    return;
                }
            } else if (!self->room->ready) {
                DAT_003f39a8.frames = 60;
                FUN_00108f54(DAT_003ea8ec, 1);
                FUN_00244258(&DAT_003f39a8, 63);
            } else {
                switch (self->room->kind) {
                case 3:
                    DAT_003f39a8.frames = 60;
                    FUN_00108f54(DAT_003ea8ec, 1);
                    FUN_00244258(&DAT_003f39a8, 63);
                    break;
                case 2:
                    DAT_003f39a8.frames = 60;
                    FUN_00108f54(DAT_003ea8ec, 1);
                    FUN_00244258(&DAT_003f39a8, 64);
                    break;
                case 1:
                case 0:
                    DAT_003f39a8.frames = 60;
                    switch (self->room->kind) {
                    case 3:
                        FUN_00108f54(DAT_003ea8ec, 1);
                        FUN_00244258(&DAT_003f39a8, 63);
                        break;
                    case 2:
                        FUN_00108f54(DAT_003ea8ec, 1);
                        FUN_00244258(&DAT_003f39a8, 64);
                        break;
                    case 1:
                    case 0:
                        FUN_00108f54(DAT_003ea8ec, 1);
                        FUN_00244258(&DAT_003f39a8, 61);
                        break;
                    }
                    break;
                }
            }
        }
        break;
    }
    self->ticks++;
}
