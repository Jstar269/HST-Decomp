/* HSTMATCH module=hstp_trans_main.prx start=0x002b07a4 end=0x002b0a08 symbol=FUN_002b07a4 lang=c++ helpers=FUN_002aff58@0x002aff58-0x002aff84 */
/* Clone of src/eboot/motion_change_002a1398.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Changes the motion of one track: motions on the same skeleton are blended over a few frames, others are cut. */
enum { TRACK_BODY = 0, TRACK_UPPER = 1, MOTION_NONE = -1 };

struct Motion {
    int unk00;
    int skeleton;           /* 0x04 */
    float start;            /* 0x08 */
};
struct MotionSlot {
    Motion *motion;
};
struct Track {
    int current;            /* 0x00 */
    MotionSlot *slot;       /* 0x04 */
    unsigned char playing;  /* 0x08 */
    char pad09[0x14 - 0x09];
    float time;             /* 0x14 */
    char pad18[0x20 - 0x18];
    int next;               /* 0x20 */
    char pad24[0x34 - 0x24];
    float StartTime() const { return slot != 0 ? slot->motion->start : 0.0f; }
    float Elapsed() const { return time - StartTime(); }
};
struct MotionPlayer {
    char pad00[0xf0];
    Track track[2];         /* 0xf0 */
};
extern "C" {
extern const char DAT_003a9728[]; /* "%s %d(%d) - %d(%d)\n" */
extern const char DAT_003a973c[]; /* "OK! blend motion success" */
extern const char DAT_003a9758[]; /* "Error! cant blend motion" */
static void FUN_002aff58(...) {}
Motion *FUN_000584d0(MotionPlayer *player, int index);
void FUN_000587ac(MotionPlayer *player, int track, int motion, float time);
void FUN_00058814(MotionPlayer *player, int track, int motion, float from, float to, float time);
void FUN_002b0a08(MotionPlayer *player, int track, int motion);
}

inline void LogChange(bool blend, int from, int fromSkeleton, int to, int toSkeleton)
{
    FUN_002aff58(DAT_003a9728, blend ? DAT_003a973c : DAT_003a9758, from, fromSkeleton, to, toSkeleton);
}

extern "C" void FUN_002b07a4(MotionPlayer *player, int index, int motion)
{
    float frames = 3.0f;
    if (index == TRACK_UPPER)
        frames = 10.0f;
    float time = player->track[index].time;
    float from = time - player->track[index].StartTime();
    float to = from + frames;
    Motion *before = FUN_000584d0(player, player->track[index].current);
    Motion *after = FUN_000584d0(player, motion);
    bool blend = false;
    bool valid = before != 0 && after != 0;
    if (valid && before->skeleton == after->skeleton)
        blend = true;
    if (before != 0 && after != 0 && before->skeleton != after->skeleton)
        LogChange(blend, player->track[index].current, before->skeleton, motion, after->skeleton);
    if (index == TRACK_BODY) {
        FUN_00058814(player, index, MOTION_NONE, 0.0f, 0.0f, 0.0f);
        FUN_000587ac(player, index, motion, 0.0f);
    } else if (!blend) {
        FUN_00058814(player, index, MOTION_NONE, 0.0f, 0.0f, 0.0f);
        FUN_002b0a08(player, index, motion);
    } else {
        int current = player->track[index].current;
        int next = player->track[index].next;
        if (next != motion && next >= 0) {
            FUN_00058814(player, index, MOTION_NONE, 0.0f, 0.0f, 0.0f);
            FUN_002b0a08(player, index, next);
            from = player->track[0].Elapsed();
            to = from + frames;
            current = next;
        }
        unsigned char playing = player->track[index].playing;
        if (current != motion || !playing)
            FUN_00058814(player, index, motion, from, to, from);
    }
}
