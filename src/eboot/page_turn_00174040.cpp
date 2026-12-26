/* HSTMATCH module=EBOOT.BIN start=0x00174040 end=0x00174260 symbol=FUN_00174040 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define VALUE_UNSET 0x7fffffff
#define PAGE_LAST 4

struct PageRow {
    int column;   /* 0x00 */
    int row;      /* 0x04 */
    int unk08;
    int unk0c;
    int unk10;
};

struct IntVec {
    int *data;
    unsigned size;
    unsigned capacity;
    int &operator[](unsigned i) { return data[i]; }
};

struct PageMenu {
    char pad000[0x174];
    void *view;          /* 0x174 */
    void *slots;         /* 0x178 */
    char pad17c[0x5b8 - 0x17c];
    int page;            /* 0x5b8 */
    int unk5bc;
    IntVec page_ids;     /* 0x5c0 */
    PageRow row[5];      /* 0x5cc */
    int CurrentPage() const { return page; }
};

extern "C" {
extern char DAT_0034179c[];
int FUN_00179560(PageMenu *self, int page);
int FUN_0017947c(PageMenu *self, int column, int row);
int FUN_0017951c(PageMenu *self, int page);
void FUN_00185970(void *view, int page, int column, int row, int unk0c, int id, int unk08, int fresh, int index, int on);
void FUN_001b1c44(void *sound, int id);
void FUN_0017cfb4(void *slots, int state);
}

/* Turns to another page: `page` directly, or the next usable one in direction `step`; returns whether it changed. */
extern "C" int FUN_00174040(PageMenu *self, int step, int wrap, int keep, int page)
{
    int changed = 0;
    int old = self->page;
    if (page != VALUE_UNSET) {
        self->page = page;
        old = VALUE_UNSET;
    } else if (step > 0) {
        int next = old + 1;
        if ((unsigned)next >= self->page_ids.size) {
            if (wrap) {
                self->page = 0;
            }
        } else {
            for (;;) {
                if ((unsigned)next >= self->page_ids.size) {
                    self->page = 0;
                    break;
                }
                if (self->page_ids[next] != VALUE_UNSET) {
                    self->page = next;
                    break;
                }
                next++;
            }
        }
    } else if (step < 0) {
        int next = old - 1;
        if (next < 0) {
            if (wrap) {
                self->page = self->page_ids.size - 1;
            }
        } else {
            for (;;) {
                if (next < 0) {
                    self->page = 0;
                    break;
                }
                if (self->page_ids[next] != VALUE_UNSET) {
                    self->page = next;
                    break;
                }
                next--;
            }
        }
    }
    if (old != self->CurrentPage()) {
        int index = FUN_00179560(self, self->page);
        if (keep) {
            int id = FUN_0017947c(self, self->row[self->page].column, self->row[self->page].row);
            FUN_00185970(self->view, self->page, self->row[self->page].column, self->row[self->page].row,
                         self->row[self->page].unk0c, id, self->row[self->page].unk08, 0, index, 1);
        } else {
            int id = FUN_0017951c(self, self->page);
            FUN_00185970(self->view, self->page, self->row[self->page].column, self->row[self->page].row,
                         self->row[self->page].unk0c, id, self->row[self->page].unk08, 1, index, 1);
        }
        FUN_001b1c44(DAT_0034179c, 6);
        if (self->page == PAGE_LAST) {
            FUN_0017cfb4(self->slots, 3);
        } else {
            FUN_0017cfb4(self->slots, 1);
        }
        changed = 1;
    }
    return changed;
}
