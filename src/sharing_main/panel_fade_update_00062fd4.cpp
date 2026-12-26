/* HSTMATCH module=hstp_trans_main.prx start=0x00062fd4 end=0x00063190 symbol=FUN_00062fd4 lang=c++ */
/* Reconstruction by an AI agent: port of panel_fade_update_00062150.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern "C" {
extern unsigned char DAT_003dabb8;
extern float DAT_003dabc0[];
extern int DAT_00376f0c;
extern int DAT_00376f10;
extern int DAT_00376f14;
extern int DAT_00376f18;
extern const char DAT_00377024[], DAT_00377050[], DAT_00377064[];
void FUN_00062fa8(const char *, ...);
void FUN_00071af0(float rate);
void FUN_0007a890(int id, int x, int y);
}

#define PANEL_LAST 31 /* index of the last of the 32 records */

/* One record: moves from (x0, y0) to (x1, y1) over span steps; timer counts the remaining steps. */
struct Panel
{
    float x0;       /* 0x00 */
    float y0;       /* 0x04 */
    float x1;       /* 0x08 */
    float y1;       /* 0x0c */
    float span;     /* 0x10 */
    float timer;    /* 0x14 */
};

/* Per-frame update while the global flag is set: sets a rate from fps, then advances every running record by
   one step and passes its interpolated position (times a per-record scale) to FUN_0007a890. */
extern "C" void FUN_00062fd4(float fps)
{
    if (DAT_003dabb8 != 0) {
        FUN_00071af0((60.0f / fps) / 59.94f);
        int i;
        Panel *panel;
        for (i = 0, panel = (Panel *)DAT_003dabc0; i <= PANEL_LAST; i++, panel++) {
            if (panel->timer > 0.0f) {
                if (!(panel->span > 0.0f)) {
                    FUN_00062fa8(DAT_00377024, DAT_00377050, DAT_00377064, 477);
                    for (;;) {}
                }
                panel->timer = panel->timer - 1.0f;
                float progress = 1.0f - panel->timer / panel->span;
                float unit_scale = 128.0f;
                switch (i) {
                case 3: unit_scale = (float)DAT_00376f0c; break;
                case 2: unit_scale = (float)DAT_00376f10; break;
                case 4: unit_scale = (float)DAT_00376f14; break;
                case 9: unit_scale = (float)DAT_00376f18; break;
                }
                FUN_0007a890(i, (int)(unit_scale * (panel->x0 + progress * (panel->x1 - panel->x0))),
                             (int)(unit_scale * (panel->y0 + progress * (panel->y1 - panel->y0))));
                if (panel->timer <= 0.0f) {
                    panel->x0 = panel->x1;
                    panel->y0 = panel->y1;
                    panel->timer = 0.0f;
                }
            }
        }
    }
}
