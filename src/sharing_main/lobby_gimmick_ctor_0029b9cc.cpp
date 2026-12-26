/* HSTMATCH module=hstp_trans_main.prx start=0x0029b9cc end=0x0029baf0 symbol=FUN_0029b9cc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct LobbyGimmickEntry {
  int unk00;
  int unk04;
  void *unk08; /* +0x08 */
};

struct LobbyGimmickInitCfg {
  LobbyGimmickEntry *entry00; /* +0x00 */
  LobbyGimmickEntry *entry04; /* +0x04 */
  LobbyGimmickEntry *entry08; /* +0x08 */
  int unk0c; /* +0x0c */
};

struct LobbyGimmickSub {
  virtual void vfn08();
  virtual void init(LobbyGimmickEntry *); /* +0x0c */
};

struct LobbyGimmickObj {
  void *vtable; /* +0x00 */
  char pad04[0x6c];
  LobbyGimmickEntry *active; /* +0x70 */
  LobbyGimmickSub *sub1; /* +0x74 */
  LobbyGimmickSub *sub2; /* +0x78 */
  int unk7c; /* +0x7c */
  char pad80[0x60];
  int unke0; /* +0xe0 */
  int unke4; /* +0xe4 */
  int unke8; /* +0xe8 */
  unsigned char unkec; /* +0xec */
  char paded[3];
  int unkf0; /* +0xf0 */
};

extern "C" {
extern void *DAT_003b2ff0;
extern char DAT_003a7c6c;
extern char DAT_003a7c98;
extern char DAT_003a7ca0;
extern char DAT_003a7cb8;
extern void FUN_00297ebc(LobbyGimmickObj *);
extern void FUN_0029baf0(const char *, ...);
extern void *FUN_00000bcc(unsigned int);
extern LobbyGimmickSub *FUN_000577ec(void *);
extern int FUN_0002fea8(void *, const char *);
}

extern "C" LobbyGimmickObj *FUN_0029b9cc(LobbyGimmickObj *self, LobbyGimmickInitCfg *cfg)
{
  void *mem;

  FUN_00297ebc(self);
  self->vtable = &DAT_003b2ff0;
  self->active = 0;
  self->sub1 = 0;
  self->sub2 = 0;
  self->unk7c = 0;
  self->unke0 = 0;
  self->unke4 = 0;
  self->unke8 = 0;
  if (cfg == 0) {
    FUN_0029baf0(&DAT_003a7c6c, &DAT_003a7c98, &DAT_003a7ca0, 206);
    for (;;) {
    }
  }
  mem = FUN_00000bcc(432);
  if (mem != 0) {
    mem = FUN_000577ec(mem);
  }
  self->sub1 = (LobbyGimmickSub *)mem;
  mem = FUN_00000bcc(432);
  if (mem != 0) {
    mem = FUN_000577ec(mem);
  }
  self->sub2 = (LobbyGimmickSub *)mem;
  self->active = (cfg->entry08 != 0) ? cfg->entry08 : cfg->entry00;
  self->sub1->init(cfg->entry00);
  self->sub2->init(cfg->entry04);
  self->unk7c = cfg->unk0c;
  self->unkec = 0;
  self->unkf0 = (self->active->unk08 != 0) ? FUN_0002fea8(self->active->unk08, &DAT_003a7cb8) : -1;
  return self;
}
