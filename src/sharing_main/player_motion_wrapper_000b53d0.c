/* HSTMATCH module=hstp_trans_main.prx start=0x000b53d0 end=0x000b5760 symbol=FUN_000b53d0 lang=c99 */
/* Reconstruction by an AI agent (port of src/eboot/player_motion_wrapper_000b237c.c, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): types of hst/player_record.h, a for loop that indexes the ids, the tracks and the motions of the slot; exact match verified; names and types await human review. */
#include "hst/player_record.h"

enum {
    MOTION_NONE = 0x7fff,   /* motion id meaning "leave this slot alone" */
    MOTION_ROW_COUNT = 0x115 /* rows of the motion table */
};

typedef struct Row {
    signed char track;
    char pad1[11];
    short effectIndex;
    char pad0e[2];
} Row;

extern unsigned char DAT_003e19f8;
extern SlotWorld *DAT_003e1e30;
extern Row DAT_002ceb64[];
extern char DAT_0037aa74[];
void FUN_00095448(float, SlotModel *);
void FUN_000b5760(SlotPlayer *, int, unsigned char, float, int, unsigned char, float, unsigned char, int, int, float);
SlotRow *FUN_000c8538(SlotWorld *, int);
int FUN_0005848c(void *, int);
void FUN_000587ac(void *, int, int, float);
void FUN_00059c1c(float, void *, int);
void FUN_00059d68(void *, int);
void FUN_00055c0c(float, void *);
void FUN_00056008(Float4 *, ModelTracks *, char *);
float FUN_00022500(Float4 *, Float4 *);
float FUN_00022e6c(float);
void FUN_000224c0(Float4 *, Float4 *, float);
void FUN_00055b64(void *, Float4 *);

/* Copies a matrix element by element. */
static inline void CopyMatrix(Mat4 *to, const Mat4 *from)
{
    to->row[0].x = from->row[0].x;
    to->row[0].y = from->row[0].y;
    to->row[0].z = from->row[0].z;
    to->row[0].w = from->row[0].w;
    to->row[1].x = from->row[1].x;
    to->row[1].y = from->row[1].y;
    to->row[1].z = from->row[1].z;
    to->row[1].w = from->row[1].w;
    to->row[2].x = from->row[2].x;
    to->row[2].y = from->row[2].y;
    to->row[2].z = from->row[2].z;
    to->row[2].w = from->row[2].w;
    to->row[3].x = from->row[3].x;
    to->row[3].y = from->row[3].y;
    to->row[3].z = from->row[3].z;
    to->row[3].w = from->row[3].w;
}

/* Start the motions through the player setter, then record the track state per slot and, for a table row
   with an effect index, restart the effect with a scaled copy of the player matrix. */
void FUN_000b53d0(SlotPlayer *pl, float speed1, int id1, unsigned char c1, int id2, unsigned char c2, float speed2,
                  unsigned char extra, int flag1, int flag2, float add)
{
    FUN_00095448(1.0f, pl->model);
    FUN_000b5760(pl, id1, c1, speed1, id2, c2, speed2, extra, flag1, flag2, add);
    int row = -1;
    int ch = 0;
    int ids[2] = { id1, id2 };
    for (int k = 0; k < 2; k++) {
        int id = ids[k];
        if (id >= 0 && id < MOTION_ROW_COUNT) {
            if (DAT_002ceb64[id].effectIndex >= 0) {
                ch = DAT_002ceb64[id].track;
                row = DAT_002ceb64[id].effectIndex;
            }
        }
        if (id != MOTION_NONE) {
            int b = DAT_003e19f8 != 0;
            if (b) {
                b = !pl->unk1b4;
            }
            if (b && DAT_003e1e30 != 0) {
                SlotRow *slot = FUN_000c8538(DAT_003e1e30, pl->index);
                slot->motion[k].unk08 = DAT_003e1e30->unk780;
                ModelTracks *me = pl->model->effect;
                float f = me ? me->tracks[k].time : 0.0f;
                unsigned char a = me ? me->tracks[k].flag : 0;
                int v = me ? me->tracks[k].id : -1;
                slot->motion[k].id = v;
                slot->motion[k].flag = a;
                slot->motion[k].time = f;
            }
        }
    }
    if (row >= 0) {
        int idx = row - 248;
        if (FUN_0005848c(pl->effect, idx) != 0) {
            FUN_000587ac(pl->effect, 0, idx, 0.0f);
            ModelTracks *me = pl->model->effect;
            float f = me ? me->tracks[ch].time : 0.0f;
            FUN_00059c1c(f, pl->effect, -1);
            FUN_00059d68(pl->effect, -1);
            FUN_00055c0c(1.0f, pl->effect);
            Mat4 m __attribute__((aligned(16)));
            CopyMatrix(&m, &pl->matrix);
            Mat4 tmpm __attribute__((aligned(16)));
            FUN_00056008(tmpm.row, pl->model->effect, DAT_0037aa74);
            float len = 100.0f * FUN_00022e6c(FUN_00022500(&tmpm.row[0], &tmpm.row[0]));
            FUN_000224c0(&m.row[0], &m.row[0], len);
            FUN_000224c0(&m.row[1], &m.row[1], len);
            FUN_000224c0(&m.row[2], &m.row[2], len);
            FUN_00055b64(pl->effect, &m.row[0]);
        }
    }
}
