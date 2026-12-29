/* HSTMATCH module=hstp_trans_main.prx start=0x0015fd14 end=0x0015fe00 symbol=FUN_0015fd14 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): use the EventMatch command and context from the release twin; exact match verified; names and types await human review. */
extern unsigned char DAT_003e9630;
extern unsigned char DAT_003eb0b8;
extern char DAT_00383cb0[];
extern char DAT_00383cd0[];
extern char DAT_00383918[];
extern char DAT_00383928[];
extern int DAT_003f344c;
extern void FUN_000143b0(char *, char *, int);
extern void FUN_00158b2c(void *);
extern void FUN_0015bb68(char *, int, char *);
extern void FUN_001daeb8(int, char *);
extern void FUN_001db0d0(int, int, int, int, int);

#define MATCH_OPTION_PAIR 2 /* option value that selects the paired match */

/* Actor the command flags; only one byte is written. */
typedef struct MatchActor {
  char pad00[0x59];
  unsigned char unk59;   /* 0x59 */
} MatchActor;

/* Running context: the actor is at 0x0c and a done flag at 0x10. */
typedef struct MatchCtx {
  char pad00[0xc];
  MatchActor *actor;     /* 0x0c */
  unsigned char done;    /* 0x10 */
} MatchCtx;

/* Command record of "EventMatch": stage id, option and region flag. */
typedef struct MatchCmd {
  char pad00[8];
  int stage;             /* 0x08 */
  int option;            /* 0x0c */
  int region;            /* 0x10 */
  int unk14;             /* 0x14 */
} MatchCmd;

/* Script command "EventMatch": announce the stage and start the match with the given options. */
int FUN_0015fd14(MatchCmd *cmd, MatchCtx *ctx)
{
  char name[32];
  int region;

  FUN_000143b0(name, DAT_00383cb0, cmd->stage);
  FUN_001daeb8(DAT_003f344c, name);
  DAT_003eb0b8 = cmd->option == 1;
  region = cmd->region == 1;
  if (DAT_003e9630 != 0) {
    FUN_00158b2c(ctx);
    FUN_0015bb68(DAT_00383cd0, cmd->option, region ? DAT_00383918 : DAT_00383928);
  }
  FUN_001db0d0(DAT_003f344c, cmd->option == MATCH_OPTION_PAIR, 1, cmd->unk14, region);
  ctx->actor->unk59 = 1;
  ctx->done = 1;
  return 0;
}
