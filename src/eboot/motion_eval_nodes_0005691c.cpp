/* HSTMATCH module=EBOOT.BIN start=0x0005691c end=0x00056b98 symbol=FUN_0005691c lang=c++ */
/* Reconstruction by an AI agent: port of motion_eval_nodes_00057530.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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

enum { kNoNode = 0xffff };

extern "C" {
extern char DAT_0032b300[];           /* node buffer */
extern Mat4 DAT_0032b280;
extern Mat4 DAT_0032b2c0;
void FUN_00030948(int, void *, int, float);
void FUN_00030ed0(int, void *, int, int, float, float);
void FUN_00031130(void *, Mat4 *, NodeMap *);
void FUN_00022570(Mat4 *, const Mat4 *, const Mat4 *);
}

static inline void Mirror(Mat4 *m)
{
    m->row[0].v[1] *= -1.0f;
    m->row[0].v[2] *= -1.0f;
    m->row[1].v[0] *= -1.0f;
    m->row[2].v[0] *= -1.0f;
    m->row[3].v[0] *= -1.0f;
}

extern "C" void FUN_0005691c(Motion *self, Mat4 *out, int flags, Motion *other, float frame, float otherFrame)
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
        if (other)
            FUN_00030ed0(other->data->handle, DAT_0032b300, data->handle, flags, otherFrame * 0.033333335f, frame * 0.033333335f);
        else
            FUN_00030948(data->handle, DAT_0032b300, flags, frame * 0.033333335f);
        FUN_00031130(DAT_0032b300, out, self->map);
    }
    if (self->mirrored) {
        int count = self->data->nodeCount;
        for (int i = 0; i < count; i++) {
            int node = self->map->index[i];
            if (node != kNoNode) {
                Mat4 *m = &out[node];
                Mirror(m);
                if (node == self->left)
                    FUN_00022570(m, m, &DAT_0032b280);
                else if (node == self->right)
                    FUN_00022570(m, m, &DAT_0032b2c0);
            }
        }
    }
}
