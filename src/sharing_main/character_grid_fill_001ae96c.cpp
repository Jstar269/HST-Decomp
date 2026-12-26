/* HSTMATCH module=hstp_trans_main.prx start=0x001ae96c end=0x001aed64 symbol=FUN_001ae96c lang=c++ data=0x003895bc */
/* Reconstruction by an AI agent: port of character_grid_fill_001a13a0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Fills the grid of the character choice: the two shown characters in the two versus modes, otherwise every character that
   is unlocked, three to a row; then gives the grid of the menu the same size and copies the numbers. */
#define IsUnlocked FUN_00066038
#define RowInit FUN_001b40f8
#define RowsPushBack FUN_001aed64
#define RowGrow FUN_001b4000
#define RowAppend FUN_001b4044
#define RowsAssign FUN_001b3dd8
#define GAME_MODE DAT_003f39a8

enum { MODE_VERSUS = 4, MODE_VERSUS_ONLINE = 41, COLUMNS = 3, CHARACTERS = 21, SHOWN_CHARACTERS = 2 };

struct ListTag {};
struct NumberArray;
struct NumberTable;

extern "C" {
int IsUnlocked(void *unlocks, int index, int kind);
void RowInit(NumberArray *, unsigned n, const int &x);
void RowsPushBack(NumberTable *, const NumberArray &x);
void RowGrow(NumberArray *, const int &x, ListTag);
void RowAppend(NumberArray *, unsigned n, const int &x, ListTag);
void RowsAssign(NumberTable *, unsigned n, const NumberArray &x, ListTag);
extern int GAME_MODE;
}

/* Storage of a list of numbers; NumberList is the list itself. */
struct NumberArray {
    int *data;
    unsigned count;
    unsigned capacity;

    NumberArray(unsigned n, const int &x) : data(0), count(0), capacity(0) { RowInit(this, n, x); }
    ~NumberArray();
    unsigned size() const { return count; }
    int &operator[](unsigned i) { return data[i]; }
    void grow(const int &x, ListTag) { RowGrow(this, x, ListTag()); }
    void push_back(const int &x)
    {
        if (count < capacity) {
            ++count;
            data[count - 1] = x;
        } else {
            grow(x, ListTag());
        }
    }
    void shrink(unsigned n, ListTag) { count -= n; }
    void append(unsigned n, const int &x, ListTag) { RowAppend(this, n, x, ListTag()); }
    void resize(unsigned n, const int &x)
    {
        if (n > count)
            append(n - count, x, ListTag());
        else if (n < count)
            shrink(count - n, ListTag());
    }
};

struct NumberList : NumberArray {
    NumberList(unsigned n, const int &x) : NumberArray(n, x) {}
};

/* Storage of a list of such lists; Grid is the list itself. */
struct NumberTable {
    NumberArray *data;
    unsigned count;
    unsigned capacity;

    NumberTable() : data(0), count(0), capacity(0) {}
    ~NumberTable();
    unsigned size() const { return count; }
    NumberArray &operator[](unsigned i) { return data[i]; }
    void push_back(const NumberArray &x) { RowsPushBack(this, x); }
    void assign(unsigned n, const NumberArray &x, ListTag) { RowsAssign(this, n, x, ListTag()); }
    void assign(unsigned n, const NumberArray &x) { assign(n, x, ListTag()); }
};

struct Grid : NumberTable {
};

struct CharacterMenu {
    char pad000[0x120];
    signed char shown[SHOWN_CHARACTERS];    /* 0x120 */
    char pad122[0x390 - 0x122];
    Grid grid;                  /* 0x390 */
    char pad39c[0x450 - 0x39c];
    char unlocks[4];            /* 0x450 */
};

extern "C" void FUN_001ae96c(CharacterMenu *self)
{
    Grid rows;
    int id;
    if (GAME_MODE != MODE_VERSUS && GAME_MODE != MODE_VERSUS_ONLINE) {
        int n = 0;
        for (int i = 0; i < CHARACTERS; i++) {
            if (i == 0)
                continue;
            if (IsUnlocked(self->unlocks, i - 1, 2) <= 0)
                continue;
            int column = n % COLUMNS;
            unsigned row = n / COLUMNS;
            if (rows.size() <= row) {
                NumberList cells(1, 0);
                rows.push_back(cells);
            }
            if (rows[row].size() <= column) {
                int character = i;
                rows[row].push_back(character);
            } else
                rows[row][column] = i;
            n++;
        }
    } else {
        int n = 0;
        for (int i = 0; i < SHOWN_CHARACTERS; i++) {
            id = self->shown[0];
            if (i != 0)
                id = self->shown[1];
            if (id == 0)
                continue;
            int column = n % COLUMNS;
            unsigned row = n / COLUMNS;
            if (rows.size() <= row) {
                NumberList cells(1, 0);
                rows.push_back(cells);
            }
            if (rows[row].size() <= column)
                rows[row].push_back(id);
            else
                rows[row][column] = id;
            n++;
        }
    }
    if (rows.size() != 0 && rows[0].size() != 0) {
        {
            NumberList cells(rows[0].size(), 0);
            self->grid.assign(rows.size(), cells);
        }
        for (int row = 0; row < rows.size(); row++) {
            self->grid[row].resize(rows[row].size(), 0);
            for (int column = 0; column < rows[row].size(); column++)
                self->grid[row][column] = rows[row][column];
        }
    }
}
