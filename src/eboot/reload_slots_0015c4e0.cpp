/* HSTMATCH module=EBOOT.BIN start=0x0015c4e0 end=0x0015c854 symbol=FUN_0015c4e0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): typed the three texture slots, state records and name buffers; exact match verified; names and types await human review. */
struct Texture { virtual ~Texture(); };
struct SlotState {
  int unk00, unk04, unk08, unk0c;
};
struct SlotScene {
  char pad00[0x34];
  Texture *slots[3];
  SlotState states[3];
  char names[3][256];
  char scratch[256];
};

extern "C" {
extern char DAT_002de480[];
extern char DAT_002de4a8[];
extern char DAT_002de4c4[];
extern char DAT_002de4dc[];
extern char DAT_002de4f8[];
extern int DAT_0030ebf4;
extern unsigned char DAT_0034179c;
extern Texture *FUN_00000bcc(...);
extern int FUN_00014934(...);
extern void FUN_000143b0(...);
extern void FUN_000149a8(...);
extern void FUN_0001cad0(int *, int, const char *, ...);
extern void FUN_0001cb88(...);
extern Texture *FUN_00050fc0(...);
extern void FUN_000511c4(...);
extern void FUN_00051398(float, ...);
extern void FUN_0015a62c(...);
extern void FUN_001b3378(...);
}

static inline void reload(SlotScene *scene, int index)
{
  Texture *texture;

  if (scene->slots[index] != 0) {
    delete scene->slots[index];
    scene->slots[index] = 0;
  }
  texture = FUN_00000bcc(0x48);
  if (texture != 0) {
    texture = FUN_00050fc0(texture);
  }
  scene->slots[index] = texture;
  FUN_000511c4(texture, scene->scratch, 0);
  FUN_00051398(3000.0f, scene->slots[index]);
  FUN_000149a8(scene->names[index], scene->scratch);
  scene->states[index].unk00 = 0;
  scene->states[index].unk04 = 0;
  scene->states[index].unk08 = 0;
  scene->states[index].unk0c = 0x3f800000;
}

extern "C" void FUN_0015c4e0(SlotScene *scene, int mode)
{
  FUN_000143b0(scene->scratch, DAT_002de480, mode);
  FUN_0001cad0(&DAT_0030ebf4, 1, scene->scratch);
  if (mode == 0) {
    FUN_000143b0(scene->scratch, DAT_002de4a8);
    if (scene->slots[0] == 0 || FUN_00014934(scene->names[0], scene->scratch) != 0) {
      reload(scene, 0);
    }
    FUN_000143b0(scene->scratch, DAT_002de4c4);
    if (scene->slots[1] == 0 || FUN_00014934(scene->names[1], scene->scratch) != 0) {
      reload(scene, 1);
    }
  }
  else {
    FUN_000143b0(scene->scratch, DAT_002de4dc);
    if (scene->slots[0] == 0 || FUN_00014934(scene->names[0], scene->scratch) != 0) {
      reload(scene, 0);
    }
    FUN_000143b0(scene->scratch, DAT_002de4f8);
    if (scene->slots[1] == 0 || FUN_00014934(scene->names[1], scene->scratch) != 0) {
      reload(scene, 1);
    }
    FUN_0015a62c(scene);
    FUN_001b3378(&DAT_0034179c, 0);
  }
  FUN_0001cb88(&DAT_0030ebf4);
}
