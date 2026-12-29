/* HSTMATCH module=hstp_trans_main.prx start=0x0017caec end=0x0017cba8 symbol=FUN_0017caec lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the pages are a list of records with a count in place of byte offsets, and the tests of the row have no assignments in them; exact match verified; names and types await human review. */
/* The page that `delta` steps from `current` lead to: past an end it wraps around or stops there. On the last page, which
   may have fewer than four rows, the row of the cursor is moved up to a row that exists. */
#define ROWS 4  /* rows of a full page */

struct PageRow {
    int unk0;
    unsigned count;             /* 0x04 rows in use */
    int unk8;
};

template <class T> struct Vector {
    T *data;
    int count;

    T &operator[](int index) { return data[index]; }
};

struct Pager {
    int unk00;
    unsigned row;               /* 0x04 row of the cursor */
    char pad08[16];
    Vector<PageRow> pages;      /* 0x18 */
};

extern "C" int FUN_0017caec(int, Pager *pager, int current, int delta, int wrap)
{
    int page = current + delta;
    unsigned row = pager->row;
    int count = pager->pages.count;

    if (page == count - 1 && pager->pages[page].count < ROWS && pager->pages[page].count - 1 < row) {
        pager->row = pager->pages[page].count - 1;
    } else if (page < 0) {
        if (wrap != 0) {
            page = count - 1;
            if (pager->pages[page].count < ROWS && pager->pages[page].count - 1 < row)
                pager->row = pager->pages[page].count - 1;
        } else {
            page = 0;
        }
    } else if (page >= count) {
        if (wrap != 0)
            page = 0;
        else
            page = count - 1;
    }
    return page;
}
