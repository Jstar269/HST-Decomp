#ifndef HST_EVENT_CAM_H
#define HST_EVENT_CAM_H

/* Event camera driver (once-per-update step, 0x001b9834). */

struct EvCamTarget {
    char pad0[8];
    float value;
};

struct EvCamTargetRef {
    EvCamTarget *target;
};

struct EvCamEntry {
    EvCamTargetRef *ref;
    char pad4[0x10 - 4];
    float limit;
    char pad14[4];
    float rate;
    char pad1c[0x34 - 0x1c];
};

struct EvCamData {
    char pad0[0xf4];
    EvCamEntry ents[1];
    char pad128[0x158 - 0xf4 - sizeof(EvCamEntry)];
    int first;
    int last;
    int First() const { return first; }
    int Last() const { return last; }
};

struct EvCamVec4 {
    float x, y, z, w;
};

struct EvCamMat4 {
    EvCamVec4 r[4];
};

struct EvCam {
    EvCamData *data;
};

struct EvCamFlags {
    char pad0[0xe];
    unsigned short flags;
};

struct EvCamHost {
    char pad0[0x54];
    struct EvCamHost2 *sub;
};

struct EvCamHost2 {
    char pad0[0x10];
    EvCamFlags **item;
    int count;
};

struct EvCamState {
    char pad0[0x3c];
    EvCam *cam;
    unsigned char done;
    unsigned char hold;
    char pad42[2];
    float clock;
};

struct EvCamOut {
    char pad0[0x1d0];
    EvCamVec4 m0;
    EvCamVec4 m1;
    EvCamVec4 m2;
    float angle;
    float f204;
    float f208;
    char pad20c[0x214 - 0x20c];
    float f214;
};

struct EvCamPanel {
    char pad0[0xc];
    int slot0c;
    char pad10[0x52 - 0x10];
    unsigned char flag52;
};

#endif
