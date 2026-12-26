/* HSTMATCH module=hstp_trans_main.prx start=0x0026eb50 end=0x0026ec7c symbol=FUN_0026eb50 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h3, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct Gfx_0026eb50 { char pad_00[72]; int unk_48; };
struct Draw_0026eb50 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void draw(); };
struct Obj_0026eb50 { char pad_00[0x40]; Draw_0026eb50 *child; char pad_44[8]; Gfx_0026eb50 *gfx; };
extern "C" void FUN_00051e30(void *, int, int, int, int, int, int);
extern "C" void FUN_00052354(void *, float, float, float, float, float, float, float, float, unsigned, float);
extern "C" void FUN_000522c0(void *);
extern "C" Draw_0026eb50 *FUN_0008f170(void *);
extern "C" void *DAT_003e1a08;
extern "C" void FUN_0026eb50(Obj_0026eb50 *self)
{
    FUN_00051e30(self->gfx, 0, 0, 480, 272, 0, 0);
    FUN_00052354(self->gfx, 0.0f, 0.0f, 0.0f, 0.0f, 480.0f, 256.0f, 480.0f, 256.0f, 0x80808080, 16.0f);
    FUN_000522c0(self->gfx);
    FUN_00051e30(&self->gfx->unk_48, 0, 0, 480, 272, 0, 0);
    FUN_00052354(&self->gfx->unk_48, 0.0f, 0.0f, 0.0f, 0.0f, 480.0f, 272.0f, 480.0f, 272.0f, 0x80808080, 16.0f);
    FUN_000522c0(&self->gfx->unk_48);
    self->child->draw();
    FUN_0008f170(DAT_003e1a08)->draw();
}
