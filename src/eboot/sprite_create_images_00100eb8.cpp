/* HSTMATCH module=EBOOT.BIN start=0x00100eb8 end=0x00101048 symbol=FUN_00100eb8 lang=c++ */
/* Reconstruction by an AI agent: port of sprite_create_sprites_00101048.cpp from the same module, checked against the disassembly (lane agy1224s6, Claude Opus 5.6); exact match verified; names and types await human review. */
/* sprite.cpp: reserves room for n sprites when the vector is empty, then creates n plain sprites with one shared image file. */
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
  void *image;
};
struct SpriteSet {
  int pad0;
  SpriteVec m_sprites;
  char pad10[0xc];
  unsigned char m_is_sprite_created;
};
extern "C" {
extern char DAT_00307b58;
extern char DAT_00307bac;
void *FUN_00000bcc(unsigned);
void *FUN_00050fc0(void *);
void FUN_000511c4(Sprite *, int, int);
void FUN_00051398(Sprite *, float);
void *FUN_0004cad0(const char *, int *, int, int);
void FUN_00106ff0(SpriteVec *, Sprite *const *, Tag);
void FUN_00107034(SpriteVec *, unsigned);
}

static inline void InitSprite(Sprite *s, int id, const char *path)
{
  FUN_000511c4(s, id, 0);
  FUN_00051398(s, 100000.0f);
  if (path == 0) {
    s->image = 0;
  } else {
    int size;
    void *image = FUN_0004cad0(path, &size, 16, 1);
    s->image = image != 0 && size > 0 ? image : 0;
  }
}

static inline void PushBack(SpriteVec *v, Sprite *const &s)
{
  if (v->size < v->cap) {
    v->size++;
    v->data[v->size - 1] = s;
  } else {
    FUN_00106ff0(v, &s, Tag());
  }
}

extern "C" void FUN_00100eb8(SpriteSet *self, int *ids, int n, const char *path)
{
  if (self->m_sprites.size == 0) {
    unsigned need = n + self->m_sprites.size;
    if (self->m_sprites.cap < need) {
      FUN_00107034(&self->m_sprites, need);
    }
  }
  for (int i = 0; i < n; i++) {
    Sprite *mem;
    if ((mem = (Sprite *)FUN_00000bcc(sizeof(Sprite))) != 0) {
      FUN_00050fc0(mem);
      mem->vptr = &DAT_00307b58;
      mem->owner = 0;
      mem->index = -1;
      mem->vptr = &DAT_00307bac;
      mem->image = 0;
    }
    Sprite *s = mem;
    s->owner = self;
    InitSprite(s, ids[i], path);
    PushBack(&self->m_sprites, s);
  }
}
