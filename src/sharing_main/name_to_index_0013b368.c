/* HSTMATCH module=hstp_trans_main.prx start=0x0013b368 end=0x0013b564 symbol=FUN_0013b368 lang=c99 data=0x00382168 */
/* Clone of src/eboot/name_to_index_0012fdb0.c (hstclone.py tag c064507) corrected by an AI agent (Claude Code, claude-opus-5-6): a plain else-if chain, every arm sets the result; the names as string literals; exact match verified; names and types await human review. */
extern int FUN_00014d64(const char *, const char *);

/* The number of a camera target that the camera table gives by name; no name and an unknown name give the first one. */
int FUN_0013b368(void *self, const char *name)
{
  int target = 0;

  if (name == 0)
    target = 0;
  else if (FUN_00014d64(name, "CENTERCOURT") != 0)
    target = 0;
  else if (FUN_00014d64(name, "BALL_NOW") != 0)
    target = 1;
  else if (FUN_00014d64(name, "BALLSHADOW_NOW") != 0)
    target = 2;
  else if (FUN_00014d64(name, "SHOT_LAST") != 0)
    target = 3;
  else if (FUN_00014d64(name, "BOUND_LAST") != 0)
    target = 4;
  else if (FUN_00014d64(name, "PLAYER_NOW") != 0)
    target = 5;
  else if (FUN_00014d64(name, "RIVAL_NOW") != 0)
    target = 6;
  else if (FUN_00014d64(name, "SERVER_NOW") != 0)
    target = 7;
  else if (FUN_00014d64(name, "RECIEVER_NOW") != 0)
    target = 8;
  else if (FUN_00014d64(name, "LASTSHOTPLAYER") != 0)
    target = 9;
  else if (FUN_00014d64(name, "ONNET") != 0)
    target = 10;
  else if (FUN_00014d64(name, "BASELINE") != 0)
    target = 11;
  else if (FUN_00014d64(name, "BASECENTERLINE") != 0)
    target = 12;
  else if (FUN_00014d64(name, "OPPOSITESIDE") != 0)
    target = 13;
  else if (FUN_00014d64(name, "JUDGE") != 0)
    target = 14;
  else if (FUN_00014d64(name, "HITGIMMICK") != 0)
    target = 15;
  return target;
}
