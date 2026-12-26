/* HSTMATCH module=hstp_trans_main.prx start=0x0006f240 end=0x0006f3e0 symbol=FUN_0006f240 lang=c99 */
/* Reconstruction by an AI agent: port of pack_float4_to_bytes_0006dc58.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
typedef unsigned int u32;
typedef unsigned char u8;

extern const char DAT_002cc620[];
extern const char DAT_002cc610[];
extern const char DAT_002cc604[];
extern void FUN_0006f3e0(const char *, ...);

typedef struct Vertex {
    u8 rgba[4];
    u8 pad[24];
} Vertex;

typedef struct Obj {
    u8 pad0[84];
    u32 cur;                     /* 84: current buffer index */
    int maxVertex;               /* 88: max vertex count */
    u8 pad5c[8];                 /* 92..99 */
    Vertex *tbl[1];              /* 100: buffer pointer table */
} Obj;

void FUN_0006f240(Obj *a0, int idx, float *v)
{
    if (!(idx < a0->maxVertex)) {
        FUN_0006f3e0(DAT_002cc620, DAT_002cc610, DAT_002cc604, 154);
        for (;;) {}
    }

    a0->tbl[a0->cur][idx].rgba[0] = (u8)(u32)v[0];
    a0->tbl[a0->cur][idx].rgba[1] = (u8)(u32)v[1];
    a0->tbl[a0->cur][idx].rgba[2] = (u8)(u32)v[2];
    a0->tbl[a0->cur][idx].rgba[3] = (u8)(u32)(v[3] * 1.9921875f);
}
