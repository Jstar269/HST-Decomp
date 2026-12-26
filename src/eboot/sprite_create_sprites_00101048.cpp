/* HSTMATCH module=EBOOT.BIN start=0x00101048 end=0x00101194 symbol=FUN_00101048 lang=c++ */
/* Reconstruction by an AI agent: port of sprite_create_sprites_00106984.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
/* sprite.cpp: assert(!m_is_sprite_created) (line 634), reserve room for n sprites when the vector is empty, then
   create n 0x9c-byte sprites, set their owner, initialise each from ids[i] (0x106324) and push it back (the
   full case goes to the out-of-line grow 0x10cdb0). The vtable stores stand in for the inline ctor chain. */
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

extern "C" void FUN_00101048(SpriteSet *self, void *arg, int *ids, int n)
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
      *(char **)mem = &DAT_00307b58;
      mem->owner = 0;
      mem->index = -1;
      *(char **)mem = &DAT_00307bac;
      mem->f50 = 0;
      *(char **)mem = &DAT_00307b38;
      mem->f54 = 0;
      mem->f58 = 0;
    }
    Sprite *s = mem;
    s->owner = self;
    FUN_00100a1c(s, arg, ids[i], 0, 0);
    if (self->m_sprites.size < self->m_sprites.cap) {
      self->m_sprites.size++;
      self->m_sprites.data[self->m_sprites.size - 1] = s;
    } else {
      FUN_00106ff0(&self->m_sprites, &s, Tag());
    }
  }
}
