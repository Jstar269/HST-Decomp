/* HSTMATCH module=hstp_trans_main.prx start=0x000dd1e8 end=0x000dd818 symbol=FUN_000dd1e8 lang=c++ data=0x0037d654 */
/* Reconstruction by an AI agent: port of etc_offset_load_000d9358.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Loads the accessory offset table (etc_offset.csv): the first line maps part names to columns, every further line
   maps a character model to one x/y/z offset (in tenths) per part. */
#pragma inline_depth(8)
#pragma exceptions off

#define OFFSET_UNSET 0x7fff
#define OFFSET_AXIS_COUNT 3
#define OFFSET_SCALE 10.0
#define FIRST_PART_COLUMN 2
#define BYTES_TO_KB(n) (((n) + 1023) / 1024)

struct Tag {};
struct Alloc {};
struct FwdTag : Tag {};
struct CellList;
struct OffsetList;
inline void *operator new(unsigned, void *p) { return p; }

struct EtcOffset {
    short v[OFFSET_AXIS_COUNT];
    EtcOffset() { v[0] = OFFSET_UNSET; v[1] = OFFSET_UNSET; v[2] = OFFSET_UNSET; }
    EtcOffset(const EtcOffset &o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; }

};

class V_0005da44;
class B_000d9f40;
struct EtcName;
struct EtcRow;
struct HeapInfo {
    int arena, ordblks, smblks, hblks, hblkhd, usmblks, fsmblks, uordblks, fordblks, keepcost;
};
struct InsertResult { void *node; bool inserted; };
struct EtcMap;

extern "C" {
extern const char DAT_002d08e0[];       /* line separator */
extern const char DAT_002d08e4[];       /* separator inside a cell */
extern EtcMap DAT_003e1e58;             /* part name to column */
extern EtcMap DAT_003e1e74;             /* character model to offsets */
char *FUN_0004cd8c(const char *, int *, int, int);
char *FUN_00015ea0(char *, const char *);
int FUN_00014934(const char *, const char *);
int FUN_0000d644(const char *);
HeapInfo FUN_0001298c();
double FUN_0000d628(const char *);
void FUN_000104e0(void *);
void FUN_000dd96c(const char *, ...);
void FUN_0005e81c(V_0005da44 *, char *const *, Tag);
void FUN_000dd998(V_0005da44 *, char *);
void FUN_000ddf6c(V_0005da44 *, unsigned, Tag);
void FUN_000dddfc(B_000d9f40 *, unsigned);
void FUN_000dddb8(B_000d9f40 *, const EtcOffset *, Tag);
void FUN_000ddc8c(B_000d9f40 *, const EtcOffset *, const EtcOffset *, FwdTag);
InsertResult FUN_000de000(EtcMap *, const EtcName &);
InsertResult FUN_000de0b8(EtcMap *, const EtcRow &);
}

/* Growable array of text cells. */
struct CellBlock {
    char **data;
    unsigned size;
    unsigned capacity;
    CellBlock(const Alloc &a = Alloc()) : data(0), size(0), capacity(0) {}
};
struct CellStore : CellBlock {
    CellStore() {}
};
class V_0005da44 : public CellStore {
public:
    V_0005da44() {}
    ~V_0005da44();
    void Shrink(unsigned n) { size -= n; }
    void PushBack(char *const &x)
    {
        if (size < capacity) {
            size++;
            data[size - 1] = x;
        } else {
            FUN_0005e81c(this, &x, Tag());
        }
    }
    void Resize(unsigned n) { DoResize(n, Tag()); }
    void DoResize(unsigned n, Tag t)
    {
        if (size < n)
            FUN_000ddf6c(this, n - size, t);
        else if (n < size)
            Shrink(size - n);
    }
    const char *At(unsigned i) const { return i < size ? data[i] : 0; }
};
struct CellList : V_0005da44 {
    char *&operator[](unsigned i) { return data[i]; }
};

/* Growable array of offsets. */
class B_000d9f40 {
public:
    EtcOffset *data;
    unsigned size;
    unsigned capacity;
    B_000d9f40() : data(0), size(0), capacity(0) {}
    B_000d9f40(const B_000d9f40 &o) : data(0), size(0), capacity(0)
    {
        FUN_000ddc8c(this, o.data, o.data + o.size, FwdTag());
    }
    ~B_000d9f40();
    bool IsEmpty() const { return size == 0; }
    unsigned Size() const { return size; }
    void Reserve(unsigned n)
    {
        if (capacity < n)
            FUN_000dddfc(this, n);
    }
    void PushBack(const EtcOffset &x)
    {
        if (size < capacity) {
            new (data + size) EtcOffset(x);
            size++;
        } else {
            FUN_000dddb8(this, &x, Tag());
        }
    }
};
struct OffsetList : B_000d9f40 {
    OffsetList() {}
    OffsetList(const OffsetList &o) { FUN_000ddc8c(this, o.data, o.data + o.size, FwdTag()); }
};

class S_00004138 {
public:
    int rep[3];
    S_00004138(const char *s);
    ~S_00004138();
};

struct EtcName {
    S_00004138 name;
    short column;
    EtcName(const char *s, int c) : name(s), column(c) {}
};

class P_000d99b8 {
public:
    short id;
    OffsetList offsets;
    P_000d99b8(const short id, const OffsetList &o);
};

struct EtcRow {
    short id;
    OffsetList offsets;
    EtcRow(const P_000d99b8 &p) : id(p.id), offsets(p.offsets) {}
};




extern "C" void FUN_000dd1e8(const char *path)
{
    HeapInfo before = FUN_0001298c();
    int total = 0;
    int length;
    char *text = FUN_0004cd8c(path, &length, 16, 1);
    text[length - 1] = 0;
    {
        CellList lines;
        for (char *line = FUN_00015ea0(text, DAT_002d08e0); line != 0; line = FUN_00015ea0(0, DAT_002d08e0)) {
            if (line[0] != '/' || line[1] != '/')
                lines.PushBack(line);
        }
        CellList head;
        FUN_000dd998(&head, lines.data[0]);
        for (int i = FIRST_PART_COLUMN; i < head.size; i++) {
            if (*head[i] == 0 || FUN_00014934(head[i], ",") == 0) {
                head.Resize(i);
                break;
            }
            bool inserted = FUN_000de000(&DAT_003e1e58, EtcName(head[i], i - FIRST_PART_COLUMN)).inserted;
            if (!inserted) {
                FUN_000dd96c("can't insert %d %s. %s %d\n", i, head[i], "EtcOffset.cpp", 93);
                for (;;) {}
            }
        }
        for (int row = 1; row < lines.size; row++) {
            CellList cells;
            FUN_000dd998(&cells, lines[row]);
            OffsetList offsets;
            offsets.Reserve(head.size - FIRST_PART_COLUMN);
            short id = FUN_0000d644(cells.data[0]);
            bool any = false;
            for (int i = FIRST_PART_COLUMN; i < head.size; i++) {
                EtcOffset offset;
                char *cell = (char *)cells.At(i);
                if (cell && *cell) {
                    if (!(cell[0] != ',')) {
                        FUN_000dd96c("assertion \"%s\" failed: file \"%s\", line %d\n", "pOffset[0] !=','", "EtcOffset.cpp", 117);
                        for (;;) {}
                    }
                    char *value = FUN_00015ea0(cell, DAT_002d08e4);
                    for (int k = 0; k < OFFSET_AXIS_COUNT && value; k++) {
                        offset.v[k] = OFFSET_SCALE * FUN_0000d628(value);
                        value = FUN_00015ea0(0, DAT_002d08e4);
                    }
                    if (offset.v[0] != 0 || offset.v[1] != 0 || offset.v[2] != 0) {
                        offset.v[0] = -offset.v[0];
                        offset.v[1] = -offset.v[1];
                        any = true;
                    }
                }
                offsets.PushBack(offset);
            }
            if (!offsets.IsEmpty() && any) {
                total += offsets.Size();
                bool inserted = FUN_000de0b8(&DAT_003e1e74, P_000d99b8(id, OffsetList(offsets))).inserted;
                if (!inserted) {
                    FUN_000dd96c("can't insert %d. %s %d\n", id, "EtcOffset.cpp", 149);
                    for (;;) {}
                }
            }
        }
    }
    FUN_000104e0(text);

    FUN_000dd96c("etcoffset %dKB num %d\n", BYTES_TO_KB(FUN_0001298c().uordblks - before.uordblks), total);
}
