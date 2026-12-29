/* HSTMATCH module=hstp_trans_main.prx start=0x00100a38 end=0x00100bb4 symbol=FUN_00100a38 lang=c++ data=0x0037f08c */
/* Clone of src/eboot/map_emoji_mode_000fb2d0.cpp (hstclone.py tag km2): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the position vector in EmojiSource; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x0037f08c-0x0037f098) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
/* Maps the mode of the object at +0x38 to a rank (0..14) and, when the owner at +0x48 is idle,
   reports the rank: the rank is raised by 15 when the length of the vector at the third argument
   times 3.6 reaches the threshold in DAT_0037f080, and the vector at +0x10 of the second argument
   is handed to FUN_00100bb4 (with the rank) once the second threshold DAT_0037f084 is reached;
   the owner flag is then set to DAT_0037f088. While the owner is busy the "EmojiWait" message
   (DAT_002d826c) is logged instead. */
/* Owner of the emoji display; only its wait counter is touched here. */
struct EmojiOwner {
  char pad[0x48];
  int waitTime;           /* 0x48 positive while an emoji is still showing */
};

/* Source object: current mode id at +0x38 and a position vector at +0x10. */
struct EmojiSource {
  char pad00[0x10];
  float position[4];
  char pad20[0x18];
  int mode;               /* 0x38 */
};

extern "C" {
extern float DAT_0037f080;
extern float DAT_0037f084;
extern int DAT_0037f088;
void FUN_000f9728(char *msg);
void FUN_00100bb4(EmojiOwner *owner, int rank, float *pos);
float FUN_00022500(float *a, float *b);
float FUN_00022e6c(float v);
}

/* Show the emoji for the source's mode when the speed passes the thresholds and the owner is idle. */
extern "C" void FUN_00100a38(EmojiOwner *self, EmojiSource *source, float *velocity)
{
  int rank = -1;
  int mode = source->mode;

  if (self->waitTime > 0) {
    FUN_000f9728("EmojiWait!\n");
  } else {
    switch (mode) {
    case 22: rank = 0; break;
    case 2: rank = 1; break;
    case 26: rank = 2; break;
    case 13: rank = 3; break;
    case 32: rank = 4; break;
    case 43: rank = 5; break;
    case 48: rank = 6; break;
    case 25: rank = 7; break;
    case 14: rank = 8; break;
    case 24: rank = 9; break;
    case 21: rank = 10; break;
    case 23: rank = 11; break;
    case 28: rank = 12; break;
    case 31: rank = 14; break;
    }
    if (rank >= 0) {
      float speed = FUN_00022e6c(FUN_00022500(velocity, velocity));
      if (speed * 3.6f >= DAT_0037f080) {
        rank += 15;
      }
      if (speed * 3.6f >= DAT_0037f084) {
        FUN_00100bb4(self, rank, source->position);
        self->waitTime = DAT_0037f088;
      }
    }
  }
}
