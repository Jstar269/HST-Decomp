/* HSTMATCH module=hstp_trans_main.prx start=0x00168a88 end=0x00168dfc symbol=FUN_00168a88 lang=c++ */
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
extern char DAT_00385a3c[];
extern char DAT_00385a64[];
extern char DAT_00385a80[];
extern char DAT_00385a98[];
extern char DAT_00385ab4[];
extern int DAT_003b7ebc;
extern unsigned char DAT_003eaad8;
extern Texture *FUN_00000bcc(...);
extern int FUN_00014934(...);
extern void FUN_000143b0(...);
extern void FUN_000149a8(...);
extern void FUN_0001c684(int *, int, const char *, ...);
extern void FUN_0001c73c(...);
extern Texture *FUN_000518d4(...);
extern void FUN_00051ad8(...);
extern void FUN_00051d38(float, ...);
extern void FUN_00166c04(...);
extern void FUN_001c16b4(...);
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
    texture = FUN_000518d4(texture);
  }
  scene->slots[index] = texture;
  FUN_00051ad8(texture, scene->scratch, 0);
  FUN_00051d38(3000.0f, scene->slots[index]);
  FUN_000149a8(scene->names[index], scene->scratch);
  scene->states[index].unk00 = 0;
  scene->states[index].unk04 = 0;
  scene->states[index].unk08 = 0;
  scene->states[index].unk0c = 0x3f800000;
}

extern "C" void FUN_00168a88(SlotScene *scene, int mode)
{
  FUN_000143b0(scene->scratch, DAT_00385a3c, mode);
  FUN_0001c684(&DAT_003b7ebc, 1, scene->scratch);
  if (mode == 0) {
    FUN_000143b0(scene->scratch, DAT_00385a64);
    if (scene->slots[0] == 0 || FUN_00014934(scene->names[0], scene->scratch) != 0) {
      reload(scene, 0);
    }
    FUN_000143b0(scene->scratch, DAT_00385a80);
    if (scene->slots[1] == 0 || FUN_00014934(scene->names[1], scene->scratch) != 0) {
      reload(scene, 1);
    }
  }
  else {
    FUN_000143b0(scene->scratch, DAT_00385a98);
    if (scene->slots[0] == 0 || FUN_00014934(scene->names[0], scene->scratch) != 0) {
      reload(scene, 0);
    }
    FUN_000143b0(scene->scratch, DAT_00385ab4);
    if (scene->slots[1] == 0 || FUN_00014934(scene->names[1], scene->scratch) != 0) {
      reload(scene, 1);
    }
    FUN_00166c04(scene);
    FUN_001c16b4(&DAT_003eaad8, 0);
  }
  FUN_0001c73c(&DAT_003b7ebc);
}
