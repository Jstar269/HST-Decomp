/* HSTMATCH module=EBOOT.BIN start=0x00101220 end=0x00101378 symbol=FUN_00101220 lang=c++ */
/* Reconstruction by an AI agent: port of sprite_create_sprites_00101048.cpp from the same module, checked against the disassembly (lane agy1224s6, Claude Opus 5.6); exact match verified; names and types await human review. */
/* sprite.cpp: reserves room for n sprites when the vector is empty, then creates n sprites and initialises each from an {image, frame} pair. */
struct Tag {};
struct Sprite;
struct SpriteVec {
  Sprite **data;
  unsigned size;
  unsigned cap;
  Sprite *&at(unsigned i) { return data[i]; }
  Sprite *&back() { return at(size - 1); }
};
struct SpriteSet;
struct SpriteId {
  int image;
  int frame;
};
struct Sprite {
  void *vptr;
  char base[0x44];
  SpriteSet *owner;
  int index;
  void *f50;
  void *f54;
  unsigned char f58;
};
struct SpriteSet {
  int pad0;
  SpriteVec m_sprites;
  char pad10[0xc];
  unsigned char m_is_sprite_created;
};
extern "C" {
extern char DAT_00307b38;
extern char DAT_00307b58;
extern char DAT_00307bac;
void *FUN_00000bcc(unsigned);
void *FUN_00050fc0(void *);
void FUN_00100a1c(Sprite *, void *, int, int, int);
void FUN_00106ff0(SpriteVec *, Sprite *const *, Tag);
void FUN_00107034(SpriteVec *, unsigned);
}

extern "C" void FUN_00101220(SpriteSet *self, void *arg, SpriteId *ids, int n, int flag)
{
  if (self->m_sprites.size == 0) {
    unsigned need = n + self->m_sprites.size;
    if (self->m_sprites.cap < need) {
      FUN_00107034(&self->m_sprites, need);
    }
  }
  for (int i = 0; i < n; i++) {
    Sprite *mem;
    if ((mem = (Sprite *)FUN_00000bcc(0x9c)) != 0) {
      FUN_00050fc0(mem);
      mem->vptr = &DAT_00307b58;
      mem->owner = 0;
      mem->index = -1;
      mem->vptr = &DAT_00307bac;
      mem->f50 = 0;
      mem->vptr = &DAT_00307b38;
      mem->f54 = 0;
      mem->f58 = 0;
    }
    Sprite *s = mem;
    s->owner = self;
    FUN_00100a1c(s, arg, ids[i].image, ids[i].frame, flag);
    if (self->m_sprites.size < self->m_sprites.cap) {
      self->m_sprites.size++;
      self->m_sprites.data[self->m_sprites.size - 1] = s;
    } else {
      FUN_00106ff0(&self->m_sprites, &s, Tag());
    }
  }
}
