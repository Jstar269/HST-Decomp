/* HSTMATCH module=hstp_trans_main.prx start=0x002a9b40 end=0x002a9c24 symbol=FUN_002a9b40 lang=c99 */
/* Clone of src/eboot/FUN_0029a8bc_0029a8bc.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: shared the owner-field assignment and the match object is constructed only when its allocation succeeded; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/net_adhoc.h"

extern u8 DAT_003b3130;
extern u32 DAT_003f4668;
extern int FUN_00000bcc();
extern int FUN_00010184();
extern u32 * FUN_0001ec44();
extern MatchState * FUN_002a9c24();

/* Net task constructor: allocates the net context, its match state and work buffers. */
NetTask * FUN_002a9b40(NetTask *self)
{
  NetCtx *ctx;
  int mem;
  u32 buf;
  
  FUN_0001ec44();
  self->vtbl = &DAT_003b3130;
  self->ctx = 0;
  DAT_003f4668 = (unsigned int)(self);
  ctx = (NetCtx *)FUN_00000bcc(0x2c);
  if (ctx != (NetCtx *)0x0) {
    ctx->active = 0;
    ctx->count = 0;
    ctx->mode = 0;
    ctx->match = 0;
    ctx->buf10 = 0;
    ctx->buf14 = 0;
    ctx->buf18 = 0;
    ctx->bundle = 0;
    ctx->bundleSize = 0;
    ctx->unk24 = 0;
    ctx->unk28 = 0;
    mem = FUN_00000bcc(0x1583c);
    if (mem != 0) {
      ctx->match = FUN_002a9c24(mem);
    } else {
      ctx->match = (MatchState *)mem;
    }
    buf = FUN_00000bcc(0x2c4);
    ctx->buf10 = (void *)buf;
    buf = FUN_00000bcc(0x50);
    ctx->buf14 = (void *)buf;
    buf = FUN_00000bcc(100);
    ctx->buf18 = (void *)buf;
    buf = FUN_00010184(0x40,0x216e00);
    ctx->bundle = (void *)buf;
  }
  self->ctx = ctx;
  return self;
}
