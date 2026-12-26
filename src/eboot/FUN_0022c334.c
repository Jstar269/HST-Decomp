/* HSTMATCH module=EBOOT.BIN start=0x0022c334 end=0x0022c484 symbol=FUN_0022c334 lang=c99 */
/* Reconstruction by an AI agent: port of FUN_0023be14.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
typedef struct Rec { char pad0[16]; unsigned short id; char pad1[29]; signed char lvl; char pad2[6]; short x; short y; } Rec;
extern Rec *FUN_00193118(int a);
extern int FUN_0019319c(void);
extern Rec *FUN_001930c4(int i);
struct Scores { char pad[15621]; unsigned char rows[1025][20]; };
extern struct Scores *DAT_003415a8;
extern int FUN_0022a9a8(int, int);
static inline int Score(int x, int y) {
    int side = FUN_0022a9a8(x, y);
    if (side == 1)
        return DAT_003415a8->rows[x][y + 10];
    return DAT_003415a8->rows[x][y];
}
extern void FUN_0022c308(const char *, ...);
extern const char DAT_002f2b9c[];
int FUN_0022c334(int a)
{
    int ok = 1;
    int i;
    Rec *ref = a ? FUN_00193118(a) : 0;
    for (i = 0; i < FUN_0019319c(); i++) {
        Rec *r = FUN_001930c4(i);
        if (ref && r->id == ref->id)
            continue;
        if (r->lvl > 0 && r->lvl < 11 && Score(r->x, r->y) < 100) {
            FUN_0022c308(DAT_002f2b9c, r->id, r->x, r->y);
            ok = 0;
            break;
        }
    }
    return ok;
}
