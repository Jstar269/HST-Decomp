/* HSTMATCH module=EBOOT.BIN start=0x002a734c end=0x002a761c symbol=FUN_002a734c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/mode_panel_obj.h"
#include "hst/vshistory.h"
struct Gfx { virtual void m0(); virtual void show(int); };
struct Entry_002a761c { char pad[36]; int f24, f28; };
struct Rec_002a761c { char pad[24], s18[24]; float f30; };
struct Rows {
    char pad[0x64];
    Entry_002a761c *hundreds[12], *ones[12], *tens[12];
    char padf4[48];
    Entry_002a761c *icons[12];
    char pad154[48];
    Entry_002a761c *items[12];
    char pad1b4[0x328 - 0x1b4];
    Gfx *digits[12], *gfx, *next;
    char pad360;
    char text[38][128];
};
union Menu { ModePanel panel; Rows rows; };
struct Save { char pad[HISTORY_LIST_OFFSET]; char history[1]; };
struct Binding { int a, b, base; };
extern "C" {
    extern Save *DAT_003415a8;
    extern Binding DAT_00301510[];
    extern char DAT_00301038[], DAT_00300a90[];
    int FUN_002af274(char *);
    Rec_002a761c *FUN_002af27c(void *, int);
    void FUN_000ffb3c(void *, int);
    void FUN_0010f5d4(Gfx *, int);
    int FUN_002af26c(Rec_002a761c *);
    double FUN_00020f5c(float);
    int FUN_000143b0(char *, const char *, ...);
    char *FUN_000149a8(char *, const char *);
}
inline void frame(Entry_002a761c *p, int value) { p->f24 = value; p->f28 = value; }
extern "C" void FUN_002a734c(Menu *p)
{
    char *history = DAT_003415a8->history;
    Rows &r = p->rows;
    for (int i = 0; i < 12; ++i) {
        int index = p->panel.unk166c + i;
        if (index < FUN_002af274(history)) {
            Rec_002a761c *rec = FUN_002af27c(history, index);
            FUN_000ffb3c(r.items[i], 0);
            int n = p->panel.unk166c + i + 1;
            if (n >= 100) {
                FUN_000ffb3c(r.ones[i], 1);
                FUN_000ffb3c(r.tens[i], 1);
                r.digits[i]->show(1);
                FUN_000ffb3c(r.hundreds[i], 0);
            } else if (n >= 10) {
                FUN_000ffb3c(r.ones[i], 1);
                FUN_000ffb3c(r.hundreds[i], 1);
                FUN_000ffb3c(r.tens[i], 0);
                r.digits[i]->show(0);
                FUN_0010f5d4(r.digits[i], n);
            } else {
                FUN_000ffb3c(r.tens[i], 1);
                r.digits[i]->show(1);
                FUN_000ffb3c(r.hundreds[i], 1);
                FUN_000ffb3c(r.ones[i], 0);
                frame(r.ones[i], n + DAT_00301510[i + 13].base);
            }
            float value = rec->f30;
            int kind = FUN_002af26c(rec);
            FUN_000143b0(r.text[i + 12], DAT_00301038, FUN_00020f5c(value));
            FUN_000ffb3c(r.icons[i], 0);
            frame(r.icons[i], kind + DAT_00301510[i + 49].base);
            FUN_000149a8(r.text[i], rec->s18);
        } else {
            FUN_000ffb3c(r.items[i], 1);
            FUN_000ffb3c(r.ones[i], 1);
            FUN_000ffb3c(r.tens[i], 1);
            r.digits[i]->show(1);
            FUN_000ffb3c(r.hundreds[i], 1);
            FUN_000143b0(r.text[i + 12], DAT_00300a90);
            FUN_000ffb3c(r.icons[i], 1);
            FUN_000149a8(r.text[i], DAT_00300a90);
        }
    }
    r.next->show(FUN_002af274(history) < 13);
}
