/* HSTMATCH module=hstp_trans_main.prx start=0x001c5224 end=0x001c5324 symbol=FUN_001c5224 lang=c++ */
/* Reconstruction by an AI agent: port of slot_update_001b7564.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct Vec4 {
  float x, y, z, w;
} __attribute__((aligned(16)));

struct Mat4 {
  Vec4 r0, r1, r2, r3;
};

struct Sub {
  char pad[0x58];
  void *f58;
};

struct Player {
  char pad[0x5bc];
  Sub *f5bc;
};

struct Game {
  char pad[0x70];
  Player *players[4];
};

struct Obj {
  char pad[0x5c];
  int *handles;
  unsigned char *flags;
};

extern "C" {
extern Game *DAT_003e19f0;
extern char DAT_003915b4[];
extern char DAT_003eaad8;
void FUN_00056008(Mat4 *, void *, const char *);
void FUN_001c02ac(void *, int *, Vec4 *, int, int);
void FUN_001c04cc(void *, int *);
}

extern "C" void FUN_001c5224(Obj *self)
{
  for (int i = 0; i < 4; i++) {
    if (self->handles[i] >= 0) {
      if (self->flags[i] != 0) {
        Player *pl = DAT_003e19f0 ? DAT_003e19f0->players[i] : 0;
        if (pl != 0 && pl->f5bc != 0) {
          Vec4 pos;
          Mat4 mat;
          FUN_00056008(&mat, pl->f5bc->f58, DAT_003915b4);
          pos = mat.r3;
          FUN_001c02ac(&DAT_003eaad8, &self->handles[i], &pos, 0, 1);
        }
      } else {
        FUN_001c04cc(&DAT_003eaad8, &self->handles[i]);
      }
    }
  }
}
