/* HSTMATCH module=EBOOT.BIN start=0x00101378 end=0x001014e8 symbol=FUN_00101378 lang=c++ */
/* Reconstruction by an AI agent: port of sprite_create_sprites_00101048.cpp from the same module, checked against the disassembly (lane agy1224s6, Claude Opus 5.6); exact match verified; names and types await human review. */
/* sprite.cpp: reserves room for n sprites when the vector is empty, then creates n sprites from full paths, each split into directory and file name. */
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
void FUN_00100a1c(Sprite *, char *, char *, int, int);
char *FUN_000149a8(char *, const char *);
char *FUN_00014cfc(const char *, int);
void FUN_00106ff0(SpriteVec *, Sprite *const *, Tag);
void FUN_00107034(SpriteVec *, unsigned);
}

extern "C" void FUN_00101378(SpriteSet *self, char **paths, int n)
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
    char dir[256];
    char file[256];
    FUN_000149a8(dir, paths[i]);
    char *slash = FUN_00014cfc(dir, '/');
    FUN_000149a8(file, slash + 1);
    slash[1] = 0;
    s->owner = self;
    FUN_00100a1c(s, dir, file, 0, 0);
    if (self->m_sprites.size < self->m_sprites.cap) {
      self->m_sprites.size++;
      self->m_sprites.data[self->m_sprites.size - 1] = s;
    } else {
      FUN_00106ff0(&self->m_sprites, &s, Tag());
    }
  }
}
