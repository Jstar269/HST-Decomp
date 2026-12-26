/* HSTMATCH module=hstp_trans_main.prx start=0x00051e30 end=0x00051f80 symbol=FUN_00051e30 lang=c99 */
/* Reconstruction by an AI agent: port of FUN_00051490.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
typedef struct S { float f; int *pp; int cnt; int a, b, c; } S;
typedef struct Material {
    int m00;
    int m04;
    char pad08[0x10];
    float f18;
    char pad1c[8];
    int pEntry;  /* 0x24 */
    int pPacket; /* 0x28 */
    int m2c;
    int m30;
    int m34;
    int m38;
    int m3c;
    int m40;
    int m44;
} Material;

extern int *DAT_003d44bc;
extern const char DAT_003769d4[];
extern const char DAT_00376a00[];
extern const char DAT_00376a10[];
extern const char DAT_00376a20[];
extern void FUN_00051d0c(const char *, ...);
extern int FUN_0003cca8(int *g, S *s);
extern void FUN_0003ca90(int *g, int v);
extern int FUN_0003cc70(int *g, float f);
extern void FUN_00051f80(Material *self, int v);

void FUN_00051e30(Material *self, int a1, int a2, int a3, int a4, int cnt, int *pp)
{
    int loc;
    if (!(self->pEntry == 0)) {
        FUN_00051d0c(DAT_003769d4, DAT_00376a00, DAT_00376a10, 186);
        for (;;) {
        }
    }
    if (!(self->pPacket == 0)) {
        FUN_00051d0c(DAT_003769d4, DAT_00376a20, DAT_00376a10, 187);
        for (;;) {
        }
    }
    self->m2c = a1;
    self->m30 = a2;
    self->m34 = a3;
    self->m38 = a4;
    loc = self->m04;
    if (cnt <= 0 || pp == 0) {
        pp = &loc;
        cnt = self->m04 >= 0;
    }
    S s = {0};
    s.f = self->f18;
    s.pp = pp;
    s.cnt = cnt;
    s.a = self->m3c;
    s.b = self->m40;
    s.c = self->m44;
    self->pEntry = FUN_0003cca8(DAT_003d44bc, &s);
    FUN_0003ca90(DAT_003d44bc, self->pEntry);
    self->pPacket = FUN_0003cc70(DAT_003d44bc, 0.0f);
    FUN_00051f80(self, -(*pp < 0));
}
