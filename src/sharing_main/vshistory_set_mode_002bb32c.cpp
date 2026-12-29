/* HSTMATCH module=hstp_trans_main.prx start=0x002bb32c end=0x002bb62c symbol=FUN_002bb32c lang=c++ data=0x003abcf8 */
/* Reconstruction by an AI agent (port of src/eboot/vshistory_set_mode_002abb70.cpp, its twin: addresses substituted by try/twins-20261026/port.py; no other change); corrected by an AI agent (Claude Code, claude-opus-5-6): the four parts are typed once in a shared header; exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
#include "hst/vshistory_parts.h"

extern "C" {
extern char DAT_003a9b2c;
extern char DAT_003b7ebc[];
extern char DAT_003b3e6c[];
extern char DAT_003eaad8[];
void FUN_002bb62c(HistoryScreen *, int);
void FUN_002b69a8(Page2 *, int);
void FUN_002b55cc(Page1 *, int);
void FUN_0001c684(char *, int, const char *);
void *FUN_00000bcc(unsigned);
CommonPanel *FUN_002b4b00(void *);
Page1 *FUN_002b5194(void *);
Page2 *FUN_002b62f8(void *);
Page3 *FUN_002b7e50(void *);
void FUN_0001c73c(char *);
int FUN_00010184(int, int);
void FUN_0001bb2c(char *, int, int);
void FUN_0001c5f4(char *, const char *);
void FUN_001c16b4(char *, int);
int FUN_0001c848();
int FUN_0001c8a0();
void FUN_000104e0(int);
void FUN_001c1f44(char *, int);
void FUN_002bb0b8(HistoryScreen *, int);
void FUN_002b88d0(Page3 *, int, int);
void FUN_002b8b2c(Page3 *, int, int);
}

#define SCRATCH_SIZE 0x100000
#define SCRATCH_ALIGN 0x40

/* Switch the screen to `mode`: mode 0 builds the four parts and loads the screen's sound banks;
   modes 1-4 reset the page that will be shown. */
extern "C" void FUN_002bb32c(HistoryScreen *self, int mode)
{
    if (mode != self->mode) {
        self->mode = mode;
        FUN_002bb62c(self, 0);
        switch (mode) {
        case HMODE_INIT: {
            self->tab = 0;
            self->saving = 0;
            self->entry_open = 0;
            self->text = StrPair(&DAT_003a9b2c);
            FUN_0001c684(DAT_003b7ebc, 1, "menu/adhoc_vshistory.xb");
            CommonPanel *common = (CommonPanel *)FUN_00000bcc(sizeof(CommonPanel));
            if (common)
                common = FUN_002b4b00(common);
            self->common = common;
            Page1 *page1 = (Page1 *)FUN_00000bcc(sizeof(Page1));
            if (page1)
                page1 = FUN_002b5194(page1);
            self->page1 = page1;
            Page2 *page2 = (Page2 *)FUN_00000bcc(sizeof(Page2));
            if (page2)
                page2 = FUN_002b62f8(page2);
            self->page2 = page2;
            Page3 *page3 = (Page3 *)FUN_00000bcc(sizeof(Page3));
            if (page3)
                page3 = FUN_002b7e50(page3);
            self->page3 = page3;
            FUN_0001c73c(DAT_003b7ebc);
            int scratch = FUN_00010184(SCRATCH_ALIGN, SCRATCH_SIZE);
            FUN_0001bb2c(DAT_003b3e6c, scratch, SCRATCH_SIZE);
            FUN_0001c5f4(DAT_003b7ebc, "menu/adhoc_vshistory_bgm.xb");
            FUN_001c16b4(DAT_003eaad8, 4);
            FUN_0001c73c(DAT_003b7ebc);
            int cur_buf = FUN_0001c848();
            int cur_size = FUN_0001c8a0();
            FUN_0001bb2c(DAT_003b3e6c, cur_buf, cur_size);
            FUN_000104e0(scratch);
            FUN_001c1f44(DAT_003eaad8, 4);
            self->common->m1();
            self->page1->m1();
            self->page2->m1();
            self->page3->m1();
            FUN_002bb0b8(self, 1);
            break;
        }
        case HMODE_PAGE1:
            FUN_002b55cc(self->page1, 0);
            break;
        case HMODE_PAGE2:
            FUN_002b69a8(self->page2, 0);
            break;
        case HMODE_PAGE3_A:
        case HMODE_PAGE3_B: {
            Page3 *page = self->page3;
            page->side_flag = (mode == HMODE_PAGE3_A);
            page->unk30c8 = 0;
            page->unk30cc = 0;
            int count = page->rows[page->NotFlag()].count;
            page->unk30d0 = count;
            HistoryScroll *scroll = page->scroll;
            scroll->count = count;
            scroll->visible = 5;
            FUN_002b88d0(page, page->unk30c0, 0);
            FUN_002b88d0(self->page3, 0, 0);
            FUN_002b8b2c(self->page3, 0, 1);
            break;
        }
        }
    }
}
