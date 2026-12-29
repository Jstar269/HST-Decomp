/* HSTMATCH module=hstp_trans_main.prx start=0x002a2acc end=0x002a2c94 symbol=FUN_002a2acc lang=c99 data=0x003a88b4 */
/* Clone of src/eboot/FUN_002914c0.c (hstclone.py tag c21sn35s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): clear the service creation block, buffers and request through PlayerService members; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x003a88b4-0x003a88c7) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/player_service.h"

extern char DAT_003b309c;
extern char DAT_003b30a8;
extern void *DAT_003f3b4c;
extern ServiceHolder *DAT_003f3b48;
extern PlayerService *DAT_003f3b38;
extern void *FUN_00000bcc(unsigned);
extern void *FUN_000114c0(void *, int, unsigned);
extern void FUN_000518d4(void *);
extern void FUN_002a0dac(PlayerService *, int);
extern int FUN_0004eaf8(int *, int *, int, int, int, int);
extern void FUN_00051b88(void *, const char *, int, int, int);
extern int FUN_00051df0(void *);
extern void FUN_00022da4(int, int, int);
extern void FUN_00051d38(float, void *);

/* The 512x272 (screen-sized) texture the material is created with. */
enum { TEXTURE_WIDTH = 0x200, TEXTURE_HEIGHT = 0x110 };

struct Player {
    unsigned int vtable;
    char pad[0x1c];
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
};

/* Constructor: builds the global holder and its PlayerService, then registers the PsmfPlayerMaterial resource. */
struct Player *FUN_002a2acc(struct Player *self, int init_arg)
{
    ServiceHolder *h;
    int out_a;
    int out_b;

    FUN_000518d4(self);
    self->vtable = (unsigned int)&DAT_003b309c;
    DAT_003f3b4c = self;
    h = (ServiceHolder *)FUN_00000bcc(4);
    if (h != 0) {
        PlayerService *o;
        h->service = 0;
        if ((o = (PlayerService *)FUN_00000bcc(PLAYER_SERVICE_SIZE)) != 0) {
            o->ready = 0;
            o->unk29 = 0;
            o->unk2a = 0;
            o->unk2c = 0;
            o->unk30 = 0;
            o->a.vtable = (unsigned int)&DAT_003b30a8;
            o->a.handle = -1;
            o->b.vtable = (unsigned int)&DAT_003b30a8;
            o->b.handle = -1;
            o->c.vtable = (unsigned int)&DAT_003b30a8;
            o->c.handle = -1;
            o->unkdc = 0;
            o->unke0 = 0;
            o->unke4 = 0;
            o->unke8 = 0;
            DAT_003f3b38 = o;
            /* zero the sub-blocks */
            FUN_000114c0(o, 0, 4);
            FUN_000114c0(&o->create, 0, 12);
            FUN_000114c0(o->pad10, 0, 24);
            FUN_000114c0(o->unkd4, 0, 8);
            FUN_000114c0(&o->req_cmd, 0, SERVICE_REQUEST_SIZE);
            FUN_000114c0(o->padec, 0, 256);
        }
        h->service = o;
        DAT_003f3b48 = h;
    }
    FUN_002a0dac(DAT_003f3b48->service, init_arg);
    out_a = 0;
    out_b = 0;
    FUN_00051b88(self, "PsmfPlayerMaterial", FUN_0004eaf8(&out_a, &out_b, 3, 0, TEXTURE_WIDTH, TEXTURE_HEIGHT), 1, 0x10);
    FUN_00022da4(FUN_00051df0(self), 0, 0x88000);
    FUN_00051d38(9998.0f, self);
    self->unk21 = 0;
    self->unk22 = 0;
    return self;
}
