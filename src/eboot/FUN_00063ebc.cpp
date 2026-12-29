/* HSTMATCH module=EBOOT.BIN start=0x00063ebc end=0x00064194 symbol=FUN_00063ebc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the render handle and its float field; exact match verified; names and types await human review. */

struct RenderHandle {
    char pad00[0x18];
    float unk18;
};

extern "C" void FUN_000513a0(RenderHandle *, int);
extern "C" void FUN_00051490(RenderHandle *, int, int, int, int, int, int);
extern "C" void FUN_00051714(RenderHandle *);
extern "C" void FUN_00051478(RenderHandle *, int);
extern "C" RenderHandle *FUN_00050534(void *);
extern "C" void FUN_00051398(RenderHandle *, float);
extern "C" void FUN_00051894(RenderHandle *, int, float, float, float, float, float, float, float, float, float);
extern "C" void FUN_0005185c(RenderHandle *);
extern "C" void FUN_000503d0(void *, float);

extern "C" unsigned int DAT_002d11c0, DAT_002d11c4;
extern "C" char DAT_00311170[];

static inline unsigned int Clamp(const unsigned int &v, const unsigned int &lo, const unsigned int &hi) {
    return v < lo ? lo : (hi < v ? hi : v);
}


struct Obj { RenderHandle *h; float f4, f8, f12, f16, f20, f24, f28; };

extern "C" void FUN_00063ebc(Obj *o, float a, float b)
{
  float f20 = b;
  float f28 = a;
  RenderHandle *handle;
  if (f20 > 0.0f) {
    if (o->f4 < 0.0f) {
      handle = o->h;
      FUN_000513a0(handle, 0);
      FUN_00051490(handle, 0, 0, 480, 272, 0, 0);
      FUN_00051714(handle);
      FUN_00051478(handle, 0xdf000032);
    } else {
      handle = FUN_00050534(DAT_00311170);
      FUN_00051398(handle, o->h->unk18);
      FUN_000513a0(handle, 0);
      FUN_00051490(handle, 0, 0, 480, 272, 0, 0);
    }
    float f27 = (o->f8 + o->f16) - o->f8 * o->f24;
    float f26 = (o->f12 + o->f20) - o->f12 * o->f28;
    float f25 = 128.0f * o->f24;
    float f1 = 128.0f * f20;
    float f24 = 16.0f * o->f28;
    unsigned int v1 = (unsigned int)f1;
    unsigned int cl = Clamp(v1, DAT_002d11c0, DAT_002d11c4);
    int s2 = (cl << 24) | 0x00808080;
    for (int i = 0; i < 4; i++) {
      float fi = (float)i;
      float f23 = 128.0f * fi;
      float f22 = f27 + f25 * fi;
      float f21 = f22 + f25;
      float g20 = 128.0f + f23;
      for (int j = 0; j < 17; j++) {
        float fj = (float)j;
        float f13 = 16.0f * fj;
        float f15 = f26 + f24 * fj;
        float f17 = 16.0f + f13;
        float f19 = f15 + f24;
        FUN_00051894(handle, s2, f23, f13, f22, f15, g20, f17, f21, f19, f28);
      }
    }
    FUN_0005185c(handle);
  }
  if (o->f4 >= 0.0f) FUN_000503d0(DAT_00311170, o->f4);
}
