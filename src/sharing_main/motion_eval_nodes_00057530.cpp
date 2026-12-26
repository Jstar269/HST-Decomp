/* HSTMATCH module=hstp_trans_main.prx start=0x00057530 end=0x000577ec symbol=FUN_00057530 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Write the node matrices of a motion at a frame: from the baked frames when there are any, else by evaluating the
   motion, blended with a second one if given. A mirrored motion then has its x axis flipped. */
struct Vec4 {
    float v[4];
};

struct Mat4 {
    Vec4 row[4];
};

struct MotionData {
    int handle;               /* 0x00 */
    int nodeCount;            /* 0x04 */
    float length;             /* 0x08 */
    Mat4 *frames;             /* 0x0c */
    int GetNumNode() const { return nodeCount; }
    Mat4 *Frame(int i) const { return &frames[i * nodeCount]; }
};

struct NodeMap {
    unsigned short count;     /* 0x00 */
    unsigned short index[1];  /* 0x02, 0xffff: no node */
};

struct Motion {
    MotionData *data;         /* 0x00 */
    NodeMap *map;             /* 0x04 */
    char unk08;
    bool mirrored;            /* 0x09 */
    short left;               /* 0x0a */
    short right;              /* 0x0c */
};

enum { kNoNode = 0xffff, kMotionMaxNode = 512 };

extern "C" {
extern char DAT_003d4640[];           /* node buffer */
extern Mat4 DAT_003d45c0;
extern Mat4 DAT_003d4600;
extern const char DAT_00376b50[];     /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00376bd4[];     /* "motionData && motionData->GetNumNode() <= g_MotionMaxNode" */
extern const char DAT_00376b40[];     /* "motion.cpp" */
void FUN_00056c80(const char *, ...);
void FUN_00030970(int, void *, int, float);
void FUN_00030ef8(int, void *, int, int, float, float);
void FUN_00031158(void *, Mat4 *, NodeMap *);
void FUN_00022598(Mat4 *, const Mat4 *, const Mat4 *);
}

static inline void Mirror(Mat4 *m)
{
    m->row[0].v[1] *= -1.0f;
    m->row[0].v[2] *= -1.0f;
    m->row[1].v[0] *= -1.0f;
    m->row[2].v[0] *= -1.0f;
    m->row[3].v[0] *= -1.0f;
}

extern "C" void FUN_00057530(Motion *self, Mat4 *out, int flags, Motion *other, float frame, float otherFrame)
{
    const MotionData *data = self->data;
    if (self->data->frames) {
        Mat4 *src = data->Frame((int)frame);
        NodeMap *map = self->map;
        for (int i = 0; i < data->nodeCount; i++) {
            if (map->index[i] != kNoNode) {
                Mat4 *dst = &out[map->index[i]];
                dst->row[0] = src[i].row[0];
                dst->row[1] = src[i].row[1];
                dst->row[2] = src[i].row[2];
                dst->row[3] = src[i].row[3];
            }
        }
    } else {
        if (!(data && data->GetNumNode() <= kMotionMaxNode)) {
            FUN_00056c80(DAT_00376b50, DAT_00376bd4, DAT_00376b40, 319);
            for (;;) {
            }
        }
        if (other)
            FUN_00030ef8(other->data->handle, DAT_003d4640, data->handle, flags, otherFrame * 0.033333335f, frame * 0.033333335f);
        else
            FUN_00030970(data->handle, DAT_003d4640, flags, frame * 0.033333335f);
        FUN_00031158(DAT_003d4640, out, self->map);
    }
    if (self->mirrored) {
        int count = self->data->nodeCount;
        for (int i = 0; i < count; i++) {
            int node = self->map->index[i];
            if (node != kNoNode) {
                Mat4 *m = &out[node];
                Mirror(m);
                if (node == self->left)
                    FUN_00022598(m, m, &DAT_003d45c0);
                else if (node == self->right)
                    FUN_00022598(m, m, &DAT_003d4600);
            }
        }
    }
}
