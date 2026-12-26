/* HSTMATCH module=hstp_trans_main.prx start=0x001b2dd4 end=0x001b2fe8 symbol=FUN_001b2dd4 lang=c++ */
/* Reconstruction by an AI agent: port of find_filled_row_001a5808.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

struct Row {
    int *elems;
    int count;
    int capacity;
    int &operator[](unsigned i) { return elems[i]; }
};

struct Table {
    Row *rows;
    Row &operator[](unsigned i) { return rows[i]; }
};

/* Moves the row up or down to the next one with an entry over the floor; the column goes back when that row is shorter. */
extern "C" void FUN_001b2dd4(int *col, int *row, int step, int rowCount, int wrap, Table *table, int floor)
{
    bool done = false;
    if (step < 0) {
        for (int i = 1; i < rowCount; i++) {
            int r = *row - i;
            if (r < 0) {
                if (wrap)
                    r += rowCount;
                else
                    done = true;
            }
            if (!done) {
                if ((*table)[r].count > 0 && (*table)[r].count - 1 < *col) {
                    for (int c = (*table)[r].count - 1; c >= 0; c--) {
                        if ((*table)[r][c] > floor) {
                            *row = r;
                            *col = c;
                            done = true;
                        }
                        if (done)
                            break;
                    }
                } else if ((*table)[r][*col] > floor) {
                    *row = r;
                    done = true;
                }
            }
            if (done)
                break;
        }
    } else {
        for (int i = 1; i < rowCount; i++) {
            int r = *row + i;
            if (r >= rowCount) {
                if (wrap)
                    r -= rowCount;
                else
                    done = true;
            }
            if (!done) {
                if ((*table)[r].count > 0 && (*table)[r].count - 1 < *col) {
                    for (int c = (*table)[r].count - 1; c >= 0; c--) {
                        if ((*table)[r][c] > floor) {
                            *row = r;
                            *col = c;
                            done = true;
                        }
                        if (done)
                            break;
                    }
                } else if ((*table)[r][*col] > floor) {
                    *row = r;
                    done = true;
                }
            }
            if (done)
                break;
        }
    }
}
