/* HSTMATCH module=hstp_trans_main.prx start=0x00233dd4 end=0x00233f50 symbol=FUN_00233dd4 lang=c++ */
/* Clone of src/eboot/pad_step_index_00224860.cpp (hstclone.py tag s10170049g1r1s): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s512a) corrected by an AI agent: pad flags as signed 2-bit fields (layout of debug_camera_update_000b94b8.cpp), the two clamps as an inline Clamp(v, const lo&, const hi&), virtual hook call; corrected by an AI agent (Claude Code, claude-opus-5-6): the clamp takes three const references, types from the headers; exact match verified; names and types await human review. */
#include "hst/page_menu.h"
#include "hst/pad_state.h"

/* Optional helper object of the menu; only virtual slot 2 is called. */
struct Hook {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
extern PadState *DAT_003751d4;
extern const int DAT_003995d4;
extern const int DAT_003995d8;
extern char DAT_003eaad8;
extern "C" void FUN_00108a2c(PageMenu *menu);
extern "C" void FUN_00111b58(void *p, int v, int z);
extern "C" void FUN_001bfc3c(void *p, int v);
extern "C" void FUN_00233cac(PageMenu *menu, int v);
inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}
/* Per-frame update: two pad edges step the cursor within [limit, count - 1]; a confirm edge arms the menu. */
extern "C" void FUN_00233dd4(PageMenu *menu)
{
    if (menu->unk54 == 0 && menu->unk118 == 0) {
        int old = menu->cursor;
        if (DAT_003751d4->byte89.st3 == 0) {
            menu->cursor = Clamp(old - 1, DAT_003995d4, menu->count - 1);
        } else if (DAT_003751d4->byte89.st1 == 0) {
            menu->cursor = Clamp(old + 1, DAT_003995d8, menu->count - 1);
        } else if (DAT_003751d4->byte8b.st1 == 0) {
            FUN_001bfc3c(&DAT_003eaad8, 3);
            menu->unk118 = 1;
        }
        if (old != menu->cursor) {
            FUN_00111b58(menu->unk8c, menu->cursor, 0);
            FUN_00233cac(menu, menu->cursor);
            FUN_001bfc3c(&DAT_003eaad8, 1);
        }
    }
    FUN_00108a2c(menu);
    if (menu->hook != 0) {
        ((Hook *)menu->hook)->v2();
    }
}
