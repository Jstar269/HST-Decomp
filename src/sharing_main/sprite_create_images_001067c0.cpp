/* HSTMATCH module=hstp_trans_main.prx start=0x001067c0 end=0x00106984 symbol=FUN_001067c0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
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
extern const char DAT_0037f75c[];
extern const char DAT_0037f854[];
extern const char DAT_0037f7a4[];
void FUN_0010532c(const char *, ...);
extern char DAT_003b0e24;
extern char DAT_003b0e78;
void *FUN_00000bcc(unsigned);
void *FUN_000518d4(void *);
void FUN_00051ad8(Sprite *, int, int);
void FUN_00051d38(Sprite *, float);
void *FUN_0004cd8c(const char *, int *, int, int);
void FUN_0010cdb0(SpriteVec *, Sprite *const *, Tag);
void FUN_0010cdf4(SpriteVec *, unsigned);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_0010532c(DAT_0037f75c, txt, DAT_0037f7a4, line); for (;;) {} } } while (0)

static inline void InitSprite(Sprite *s, int id, const char *path)
{
  FUN_00051ad8(s, id, 0);
  FUN_00051d38(s, 100000.0f);
  if (path == 0) {
    s->image = 0;
  } else {
    int size;
    void *image = FUN_0004cd8c(path, &size, 16, 1);
    s->image = image != 0 && size > 0 ? image : 0;
  }
}

static inline void PushBack(SpriteVec *v, Sprite *const &s)
{
  if (v->size < v->cap) {
    v->size++;
    v->data[v->size - 1] = s;
  } else {
    FUN_0010cdb0(v, &s, Tag());
  }
}

extern "C" void FUN_001067c0(SpriteSet *self, int *ids, int n, const char *path)
{
  HST_ASSERT(!self->m_is_sprite_created, DAT_0037f854, 614);
  if (self->m_sprites.size == 0) {
    unsigned need = n + self->m_sprites.size;
    if (self->m_sprites.cap < need) {
      FUN_0010cdf4(&self->m_sprites, need);
    }
  }
  for (int i = 0; i < n; i++) {
    Sprite *mem;
    if ((mem = (Sprite *)FUN_00000bcc(sizeof(Sprite))) != 0) {
      FUN_000518d4(mem);
      mem->vptr = &DAT_003b0e24;
      mem->owner = 0;
      mem->index = -1;
      mem->vptr = &DAT_003b0e78;
      mem->image = 0;
    }
    Sprite *s = mem;
    s->owner = self;
    InitSprite(s, ids[i], path);
    PushBack(&self->m_sprites, s);
  }
}
