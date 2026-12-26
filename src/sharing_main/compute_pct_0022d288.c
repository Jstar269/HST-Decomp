/* HSTMATCH module=hstp_trans_main.prx start=0x0022d288 end=0x0022d3ac symbol=FUN_0022d288 lang=c99 */
/* Clone of src/eboot/compute_pct_0021dd14.c (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
extern int *DAT_003f4914;
extern int FUN_002bf370(int arg);
extern void FUN_002bf498(int *pIdx, void *zero, int val);
extern void FUN_0022d4e0(void *self, int idx);
extern void FUN_0022d604(void *self, float pct);
struct Obj_0022d288 { char pad[0x170]; int f170; char pad2[0x1f0-0x174]; int f1F0; int f1F4; int f1F8; int f1FC; int f200; };
static inline float Val(int i)
{
    int *t = DAT_003f4914;
    float r;
    if (i >= 0 && i < 0x1e) r = (float)(t[i * 2] >> 4);
    else r = 0.0f;
    return r;
}
void FUN_0022d288(struct Obj_0022d288 *self)
{
    float fVar2;
    int idx;
    self->f1F8 = FUN_002bf370(self->f170);
    self->f200 = self->f1F8;
    self->f1FC = self->f1F8;
    FUN_002bf498(&idx, 0, self->f1F8);
    FUN_0022d4e0(self, idx);
    fVar2 = Val(idx);
    self->f1F0 = (int)fVar2;
    fVar2 = Val(idx + 1);
    self->f1F4 = (int)fVar2;
    FUN_0022d604(self, (float)(self->f200 - self->f1F0) * 100.0f / (float)((int)(fVar2) - self->f1F0));
}
