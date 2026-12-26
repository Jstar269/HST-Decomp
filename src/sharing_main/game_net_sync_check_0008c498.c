/* HSTMATCH module=hstp_trans_main.prx start=0x0008c498 end=0x0008c5d4 symbol=FUN_0008c498 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

typedef struct GameNetPeer {
  int pad00;
  int seq[4]; /* +0x04 */
} GameNetPeer;

typedef struct GameNetCfg {
  char pad00[0x45];
  unsigned char is_singles; /* +0x45 */
} GameNetCfg;

typedef struct GameSyncObj {
  char pad00[0x4c];
  unsigned char flag4c; /* +0x4c */
  char pad4d[3];
  int timer; /* +0x50 */
  char pad54[8];
  int slot; /* +0x5c */
  int next_seq; /* +0x60 */
  int cur_seq; /* +0x64 */
} GameSyncObj;

extern unsigned char DAT_003e19f8;
extern void *DAT_003e1e30;
extern GameNetCfg *DAT_003e1e84;
extern char DAT_0037826c;
extern char DAT_003782a8;
extern char DAT_003784cc;
extern char DAT_003784e4;
extern void FUN_00089ab4(const char *, ...);
extern void FUN_000c8b50(void *);
extern GameNetPeer *FUN_000c8538(void *, int);

int FUN_0008c498(GameSyncObj *self)
{
  if (DAT_003e19f8 != 0) {
    if (DAT_003e1e30 != 0) {
      int count;
      int i;

      if (self->timer <= 0) {
        return 0;
      }
      if (self->flag4c == 0) {
        FUN_00089ab4(&DAT_0037826c, &DAT_003784cc, &DAT_003782a8, 1575);
        for (;;) {
        }
      }
      if (self->timer > 0) {
        self->timer--;
        if (self->timer == 0) {
          FUN_000c8b50(DAT_003e1e30);
          return 0;
        }
      }
      count = (DAT_003e1e84->is_singles != 0) ? 2 : 4;
      for (i = 0; i < count; ++i) {
        GameNetPeer *peer = FUN_000c8538(DAT_003e1e30, i);
        if (self->cur_seq != peer->seq[self->slot]) {
          return 0;
        }
      }
      FUN_00089ab4(&DAT_003784e4, self->cur_seq, self->slot);
      self->next_seq = self->cur_seq + 1;
    }
  }
  return 1;
}
