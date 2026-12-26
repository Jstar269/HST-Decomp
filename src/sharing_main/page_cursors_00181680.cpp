/* HSTMATCH module=hstp_trans_main.prx start=0x00181680 end=0x001818a8 symbol=FUN_00181680 lang=c++ */
/* Clone of src/eboot/page_cursors_0017523c.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define COLUMNS 4
#define ROWS_SHOWN 3

/* Vector of pointers to item ids. */
struct IdVec {
    unsigned **data;
    unsigned size;
    unsigned capacity;
    unsigned *&operator[](unsigned i) { return data[i]; }
};

/* Cursor of one page. */
struct PageRow {
    int column;      /* 0x00 */
    int row;         /* 0x04 */
    int rows;        /* 0x08 */
    int top;         /* 0x0c */
    unsigned count;  /* 0x10 */
};

struct PageMenu {
    char pad000[0x1e4];
    IdVec faces;          /* 0x1e4 */
    char pad1f0[0x1fc - 0x1f0];
    IdVec bodies;         /* 0x1fc */
    IdVec items;          /* 0x208 */
    char pad214[0x5cc - 0x214];
    PageRow page[5];      /* 0x5cc */
};

/* Puts the cursor of every page on the item in use (`ids`) and scrolls the page to show it. */
extern "C" void FUN_00181680(PageMenu *self, const unsigned short *ids)
{
    int found = 0;
    for (int i = 0; i < 5; i++) {
        PageRow *row = &self->page[i];
        switch (i) {
        case 0: {
            IdVec *list = &self->faces;
            unsigned id = ids[0];
            for (int j = 0; j < row->count; j++) {
                if (id == *(*list)[j]) {
                    found = j;
                    break;
                }
            }
            break;
        }
        case 1: {
            IdVec *list = &self->bodies;
            unsigned id = ids[1];
            for (int j = 0; j < row->count; j++) {
                if (id == *(*list)[j]) {
                    found = j;
                    break;
                }
            }
            break;
        }
        case 2: {
            row->count = self->items.size;
            unsigned id = ids[2];
            for (int j = 0; j < row->count; j++) {
                if (id == *self->items[j]) {
                    found = j;
                    break;
                }
            }
            break;
        }
        case 3: {
            row->count = self->items.size;
            unsigned id = ids[3];
            for (int j = 0; j < row->count; j++) {
                if (id == *self->items[j]) {
                    found = j;
                    break;
                }
            }
            break;
        }
        case 4:
            row->count = 0;
            found = 0;
            break;
        }
        row->column = found % COLUMNS;
        row->row = found / COLUMNS;
        int rows = row->count / COLUMNS;
        if (row->count % COLUMNS != 0) {
            rows++;
        }
        row->rows = rows;
        if (rows < ROWS_SHOWN + 1) {
            row->top = 0;
        } else if (row->row + 2 >= rows) {
            row->top = rows - ROWS_SHOWN;
        } else {
            row->top = row->row - 1;
            if (row->top < 0) {
                row->top = 0;
            }
        }
    }
}
