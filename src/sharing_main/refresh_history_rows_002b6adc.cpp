/* HSTMATCH module=hstp_trans_main.prx start=0x002b6adc end=0x002b6dac symbol=FUN_002b6adc lang=c++ */
/* Clone of src/eboot/refresh_history_rows_002a734c.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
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
    extern Save *DAT_003ea8e8;
    extern Binding DAT_003aa5ac[];
    extern char DAT_003aa0d4[], DAT_003a9b2c[];
    int FUN_002beb30(char *);
    Rec_002a761c *FUN_002beb38(void *, int);
    void FUN_00105470(void *, int);
    void FUN_00116fd4(Gfx *, int);
    int FUN_002beb28(Rec_002a761c *);
    double FUN_00020f84(float);
    int FUN_000143b0(char *, const char *, ...);
    char *FUN_000149a8(char *, const char *);
}
inline void frame(Entry_002a761c *p, int value) { p->f24 = value; p->f28 = value; }
extern "C" void FUN_002b6adc(Menu *p)
{
    char *history = DAT_003ea8e8->history;
    Rows &r = p->rows;
    for (int i = 0; i < 12; ++i) {
        int index = p->panel.unk166c + i;
        if (index < FUN_002beb30(history)) {
            Rec_002a761c *rec = FUN_002beb38(history, index);
            FUN_00105470(r.items[i], 0);
            int n = p->panel.unk166c + i + 1;
            if (n >= 100) {
                FUN_00105470(r.ones[i], 1);
                FUN_00105470(r.tens[i], 1);
                r.digits[i]->show(1);
                FUN_00105470(r.hundreds[i], 0);
            } else if (n >= 10) {
                FUN_00105470(r.ones[i], 1);
                FUN_00105470(r.hundreds[i], 1);
                FUN_00105470(r.tens[i], 0);
                r.digits[i]->show(0);
                FUN_00116fd4(r.digits[i], n);
            } else {
                FUN_00105470(r.tens[i], 1);
                r.digits[i]->show(1);
                FUN_00105470(r.hundreds[i], 1);
                FUN_00105470(r.ones[i], 0);
                frame(r.ones[i], n + DAT_003aa5ac[i + 13].base);
            }
            float value = rec->f30;
            int kind = FUN_002beb28(rec);
            FUN_000143b0(r.text[i + 12], DAT_003aa0d4, FUN_00020f84(value));
            FUN_00105470(r.icons[i], 0);
            frame(r.icons[i], kind + DAT_003aa5ac[i + 49].base);
            FUN_000149a8(r.text[i], rec->s18);
        } else {
            FUN_00105470(r.items[i], 1);
            FUN_00105470(r.ones[i], 1);
            FUN_00105470(r.tens[i], 1);
            r.digits[i]->show(1);
            FUN_00105470(r.hundreds[i], 1);
            FUN_000143b0(r.text[i + 12], DAT_003a9b2c);
            FUN_00105470(r.icons[i], 1);
            FUN_000149a8(r.text[i], DAT_003a9b2c);
        }
    }
    r.next->show(FUN_002beb30(history) < 13);
}
