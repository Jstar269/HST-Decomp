/* Picture of a player's character on the match history page: a loaded model with its motion. C++ only. */
#ifndef HST_FACE_VIEW_H
#define HST_FACE_VIEW_H

/* Animated part of a model. */
struct Motion {
    char pad00[0xc4];
    float speed;     /* 0xc4 */
    char padc8[0xd0 - 0xc8];
    float baseSpeed; /* 0xd0 */
};

struct ModelSet {
    virtual void v0();
    virtual void Show();
    char pad04[0x64 - 4];
    Motion *motion;  /* 0x64 */
};

/* Picture of a player's character on the match history page. */
struct FaceView {
    ModelSet *model; /* 0x00 */
    char pad04[0x10 - 4];
    struct HistoryPlayer *player; /* 0x10 */
    int side;        /* 0x14 */
    unsigned char zoomed;       /* 0x18 */
    unsigned char loading;      /* 0x19 */
    unsigned char shown;        /* 0x1a */
    int start;       /* 0x1c */
};

#endif
