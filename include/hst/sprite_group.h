/* Sprite groups with a shared (virtual) base: the list whose entries pulse, the digits and the frame ("waku") of a progress bar and the
 * bar itself. Read from the vtables at 0x307c80, 0x307cf0, 0x307d40 and 0x307f04 (Sharing 0x3b0f4c, 0x3b0fbc, 0x3b100c and 0x3b11d0) and
 * from the four destructors. SpriteGroup, WakuForProgressBar and DigitForProgressBar are the names the game's own messages use; the
 * other names are provisional, and a virtual function whose purpose is not known carries its place in the vtable. */
#ifndef HST_SPRITE_GROUP_H
#define HST_SPRITE_GROUP_H

extern "C" {
#ifdef HST_SHARING_MAIN
static void FUN_00110f4c(...) {}        /* the empty log function */
extern const char DAT_002d1384[];       /* "assertion ..." */
extern const char DAT_002d1350[];       /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern const char DAT_002d1344[];       /* file name */
#define PrintLog FUN_00110f4c
#define CHECK_SPRITE_INDEX(sprite_index) \
    do { \
        if (!(sprite_index >= 0 && sprite_index < count)) { \
            FUN_00110f4c(DAT_002d1384, DAT_002d1350, DAT_002d1344, 1014); \
            for (;;) {} \
        } \
    } while (0)
#else
void FUN_00112c94(const char *, ...);
#define PrintLog FUN_00112c94
#define CHECK_SPRITE_INDEX(sprite_index)
#endif
}

struct SpriteNode {
    int order;                      /* draw order */
    short x0, y0, x1, y1;           /* 0x04 rectangle */
    short pad0c;
    unsigned short flags;           /* 0x0e bits 0 and 1: not drawn */

    short Width() const { return x1 - x0; }
    short Height() const { return y1 - y0; }
    void ShiftX(short d)
    {
        x0 += d;
        x1 += d;
    }
    void MoveX(short x)
    {
        short d = x - x0;
        x0 = x;
        x1 += d;
    }
    void MoveY(short y)
    {
        short d = y - y0;
        y0 = y;
        y1 += d;
    }
    void MoveTo(short x, short y)
    {
        MoveX(x);
        MoveY(y);
    }
};

class SpriteGroupBase {
public:
    virtual ~SpriteGroupBase();
};

class SpriteGroup : public SpriteGroupBase {
public:
    virtual ~SpriteGroup() {}
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void Virtual5();
    virtual void Virtual6();
    virtual void Virtual7();
    virtual void Virtual8();
    virtual void Virtual9();
    virtual void Setup();
    virtual void Update();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();

    SpriteNode *Sprite(unsigned i) { return sprites[i]; }
    /* sprite_index is checked in the debug module. */
    SpriteNode *GetSprite(int sprite_index)
    {
        CHECK_SPRITE_INDEX(sprite_index);
        return Sprite(sprite_index);
    }

    char pad04[0x10 - 4];
    SpriteNode **sprites;           /* 0x10 */
    int count;                      /* 0x14 */
    char pad18[0xd0 - 0x18];
} __attribute__((aligned(16)));

struct ModeArray {
    int unk00[4];
    ~ModeArray();
};
struct ModeVector : ModeArray {};
struct ModeList : ModeVector {};

/* A sprite group with a list of modes. */
class ListGroup : public SpriteGroup {
public:
    virtual ~ListGroup() {}
    virtual void Virtual1();
    virtual void Setup();
    virtual void Update();
    virtual void Virtual14();
    virtual void Virtual15();
    char padd0[0x120 - 0xd0];
    ModeList modes;                 /* 0x120 */
};

/* A list whose entries pulse. */
class PulseList : public virtual ListGroup {
public:
    virtual ~PulseList();
    virtual void Setup();
    virtual void Update();
    char pad08[0x70 - 8];
};

/* The digits of a progress bar. */
class DigitForProgressBar : public virtual SpriteGroup {
public:
    char pad04[0x7c - 4];
    virtual ~DigitForProgressBar() {}
    void SetNumber(float number, int unk);
};

/* The frame around a progress bar: nine sprites. */
class WakuForProgressBar : public virtual SpriteGroup {
public:
    virtual void Layout(short x, short y, short w, short h, int order, int first, int n);
    virtual ~WakuForProgressBar() {}
    int unk08[2];
};

/* The progress bar: frame, digits and bar share one sprite group. */
class ProgressBar : public virtual WakuForProgressBar, public virtual DigitForProgressBar {
public:
    virtual void Update();
    virtual ~ProgressBar() {}
    int first;                      /* 0x0c its first sprite */
    int width;                      /* 0x10 */
    float value;                    /* 0x14 */
    float goal;                     /* 0x18 */
    float low, high;                /* 0x1c */
};

#endif
