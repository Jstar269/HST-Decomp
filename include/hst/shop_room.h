/* The shop: its scene object, the articles on sale and the tables they come from. */
#ifndef HST_SHOP_ROOM_H
#define HST_SHOP_ROOM_H

struct Tag {};

inline void *operator new(unsigned, void *p) { return p; }

struct Row4 {
    float x, y, z, w;
    Row4() {}
    Row4(const Row4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Row4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

struct Matrix44 {
    Row4 r0, r1, r2, r3;
    Matrix44() {}
    Matrix44(const Matrix44 &o)
    {
        r0.x = o.r0.x; r0.y = o.r0.y; r0.z = o.r0.z; r0.w = o.r0.w;
        r1.x = o.r1.x; r1.y = o.r1.y; r1.z = o.r1.z; r1.w = o.r1.w;
        r2.x = o.r2.x; r2.y = o.r2.y; r2.z = o.r2.z; r2.w = o.r2.w;
        r3.x = o.r3.x; r3.y = o.r3.y; r3.z = o.r3.z; r3.w = o.r3.w;
    }
};

struct Sprite;

struct PaneTransform {
    Matrix44 matrix;
};

struct PaneBase {
    virtual void v0();
    virtual void SetHidden(int hidden);
    virtual void Update();
    virtual void v3();
    virtual void SetColor(unsigned color);
    virtual void SetPriority(int priority);
    virtual void SetDepth(float depth);
    virtual void v7();
    virtual void SetScissor(int on, short left, short top, short right, short bottom);
    char pad04[0x10 - 4];
    Sprite **sprites;       /* 0x010 */
    int spriteCount;        /* 0x014 */
    Sprite *GetSprite(unsigned i) { return sprites[i]; }
    char pad18[0x30 - 0x18];
};

/* Layout; its matrix is at 0x30. */
struct ShopPane : PaneBase, PaneTransform {
    char pad70[0xd8 - 0x70];
    int cursor;             /* 0x0d8 of a scroll bar: all rows */
    int pos;                /* 0x0dc of a scroll bar: the rows on the screen */
    float scrollPos;        /* 0x0e0 of a scroll bar: the first row on the screen */
    char pade4[0xf8 - 0xe4];
    const char *text;       /* 0x0f8 of a text */
    char padfc[0x114 - 0xfc];
    unsigned char loop;     /* 0x114 */
    char pad115[0x12c - 0x115];
    unsigned char moving;   /* 0x12c */
    char pad12d[0x138 - 0x12d];
    int centered;           /* 0x138 of a text */
    void Rewind()
    {
        cursor = 0;
        loop = 1;
    }
};

/* Named sprite of a layout. */
struct Sprite {
    int unk00;
    short left;             /* 0x04 */
    short top;
    short right;
    short bottom;
    short priority;         /* 0x0c */
    unsigned short flags;   /* 0x0e */
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    ShopPane *pane;         /* 0x20 */
    int frame;              /* 0x24 */
    int firstFrame;         /* 0x28 */
    Sprite();
    Sprite &operator=(const Sprite &other);
};

inline Sprite &Sprite::operator=(const Sprite &other)
{
    unk00 = other.unk00;
    left = other.left;
    top = other.top;
    right = other.right;
    bottom = other.bottom;
    priority = other.priority;
    flags = other.flags;
    unk10 = other.unk10;
    unk14 = other.unk14;
    unk18 = other.unk18;
    unk1c = other.unk1c;
    pane = other.pane;
    frame = other.frame;
    firstFrame = other.firstFrame;
    return *this;
}

/* One article on sale. */
struct ShopEntry {
    bool isNew;             /* 0x00 */
    unsigned char inCart;   /* 0x01 */
    unsigned char sold;     /* 0x02 */
    unsigned char hasPoints; /* 0x03 */
    unsigned char seen;     /* 0x04 */
    int id;                 /* 0x08 */
    int price;              /* 0x0c */
    int unk10;
    int kind;               /* 0x14 ARTICLE_ */
    int unk18;
    float power;            /* 0x1c */
    float technique;
    float speed;
    float impact;
    float stamina;
};

struct ShopList {
    ShopEntry *data;
    unsigned count;
    unsigned capacity;
    ShopEntry &operator[](int i) { return data[i]; }
    void push_back(const ShopEntry &entry) { Append(entry, Tag()); }
    void Append(const ShopEntry &entry, Tag);   /* defined by the source that adds entries */
    void Construct(ShopEntry *p, const ShopEntry &entry, Tag) { new (p) ShopEntry(entry); }
    ShopEntry *begin() { return data; }
    ShopEntry *end() { return data + count; }
};

enum { ARTICLE_RACKET, ARTICLE_HEAD, ARTICLE_BODY, ARTICLE_ACCESSORY };

/* Row of the goods table. */
struct GoodsRow {
    char pad00[0x54];
    int turnX : 9;          /* 0x54 how the shop shows an accessory, in degrees */
    int turnY : 9;
    int turnZ : 9;
    short price;            /* 0x58 */
    short unk5a;            /* 0x5a */
    short unk5c;
    short digits;           /* 0x5e */
    short unk60;
    signed char unk62 : 4;  /* 0x62 */
    signed char hair : 4;   /* bit 0: the own hair stays */
};

/* Row of the racket table (character.csv columns, see char_param_load_00162338.cpp). */
struct RacketParam {
    char pad00[92];
    float powerShop;        /* 0x5c */
    float techniqueShop;
    float speedShop;
    float staminaShop;
    float impactShop;
    char pad70[556 - 0x70];
};

struct RowNumbers {
    short *data;
    unsigned count;
    short operator[](unsigned i) const { return data[i]; }
};

struct RacketTable {
    RacketParam *rows;
    unsigned rowCount;
    unsigned rowCapacity;
    RowNumbers index;       /* 0x0c row of each racket id */
    int Row(int id) const;                 /* both defined by the source that reads the table */
    const RacketParam &Get(int index) const;
};

struct RacketSave {
    unsigned char state, other;
};

enum { GOODS_MAX = 640 };
enum { GOODS_NEW = 2, GOODS_ON_SALE = 3, GOODS_NEW_AGAIN = 6 };

struct SaveData {
    int points;
    char pad04[0x34c - 4];
    RacketSave rackets[GOODS_MAX];
    unsigned char heads[GOODS_MAX];
    unsigned char bodies[GOODS_MAX];
    unsigned char accessories[GOODS_MAX];
};

struct ShopCart {
    ShopEntry **data;
    unsigned count;
    unsigned capacity;
    ShopEntry *&at(unsigned i) { return data[i]; }
    ShopEntry *&back() { return at(count - 1); }
    void clear() { int n = (int)count; count -= n; }
};

struct ShopModel;

/* Sprites that mark one entry of the list. */
struct EntryMark {
    Sprite *select;
    Sprite *lighting;
    int frame;
    int unk0c;
};

/* Number of points on the screen. */
struct DigitPanel {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    char pad04[0x170 - 4];
    SaveData *save;         /* 0x170 */
};

enum { ENTRY_MARKS = 16 };

/* Layouts of the scene, found by name. */
struct ShopStage {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    char pad04[0x50];
};

enum ShopState {
    SHOP_START, SHOP_HEADS, SHOP_BODIES, SHOP_ACCESSORIES, SHOP_RACKETS, SHOP_LEAVE, SHOP_PRESENT, SHOP_MESSAGE
};

enum { SCROLL_NONE, SCROLL_UP, SCROLL_DOWN };

/* The lists of marks: the selected entry, the sold ones, those that are too dear and their pictures. */
enum { MARK_SELECT, MARK_SOLD, MARK_DEAR, MARK_BOX };

/* The shop. hst/shop_scene.h is the C view of the same object, with the camera and the models. */
struct ShopRoom {
    char pad000[0x3c];
    ShopStage pane;         /* 0x03c */
    ShopList rackets;       /* 0x090 */
    char pad9c[0xa8 - 0x9c];
    ShopList bodies;        /* 0x0a8 */
    ShopList heads;         /* 0x0b4 */
    ShopList accessories;   /* 0x0c0 */
    char padcc[0xd8 - 0xcc];
    ShopCart cart;          /* 0x0d8 */
    char pade4[0xf0 - 0xe4];
    ShopModel *model;       /* 0x0f0 the article that is shown */
    ShopModel *hairModel;   /* 0x0f4 */
    unsigned char hideHair; /* 0x0f8 */
    ShopStage *itemPane;    /* 0x0fc */
    ShopStage *help;        /* 0x100 */
    int state;              /* 0x104 SHOP_ */
    int prevState;
    int GetState() const { return state; }
    int scrolling;          /* 0x10c SCROLL_ */
    unsigned char changed;  /* 0x110 */
    int leaveFrames;        /* 0x114 */
    int cursors[4];         /* 0x118 per page; the functions at 0x279138 to 0x2797e8 read and write them */
    int oldCursors[4];
    int scrolls[4];
    int oldScrolls[4];
    unsigned repeat[6];     /* 0x158 key repeat of the directions and the tab buttons */
    unsigned char left;     /* 0x170 */
    unsigned char right;
    unsigned char up;
    unsigned char down;
    unsigned char tabLeft;
    unsigned char tabRight;
    unsigned char decide;   /* 0x176 */
    unsigned char cancel;
    unsigned char pressL;
    unsigned char pressR;
    unsigned char pressLeft;
    unsigned char pressRight;
    unsigned char pressUp;
    unsigned char pressDown;
    char pad17e[0x180 - 0x17e];
    int shownItem;          /* 0x180 */
    char pad184[0x450 - 0x184];
    int cartPrice;          /* 0x450 */
    unsigned char timedOut; /* 0x454 */
    float angle;            /* 0x458 */
    char pad45c[0x460 - 0x45c];
    Row4 modelCenter;       /* 0x460 */
    int points;             /* 0x470 */
    ShopPane *hand;         /* 0x474 */
    ShopPane *boxBack;      /* 0x478 */
    ShopPane *box;          /* 0x47c */
    ShopPane *scroll;       /* 0x480 */
    ShopPane *leftPane;     /* 0x484 */
    ShopPane *rightPane;    /* 0x488 */
    ShopPane *gauge;        /* 0x48c */
    ShopPane *racket;       /* 0x490 */
    ShopPane *court;
    ShopPane *judge;
    ShopPane *parts;
    ShopPane *others;       /* 0x4a0 */
    ShopPane *itemRacket;   /* 0x4a4 */
    ShopPane *itemJudge;
    ShopPane *itemParts;
    ShopPane *itemOthers;
    ShopPane *itemCourt;    /* 0x4b4 */
    EntryMark marks[4][ENTRY_MARKS];    /* 0x4b8 */
    Sprite *key030;         /* 0x8b8 */
    int scrollFrame;        /* 0x8bc */
    unsigned char unk8c0;
    unsigned char locked;   /* 0x8c1 */
    char pad8c2[0x8c4 - 0x8c2];
    unsigned char modelChanged; /* 0x8c4 */
    unsigned char gaugeShown;   /* 0x8c5 */
    int shownCount;         /* 0x8c8 */
    unsigned char scrolled; /* 0x8cc */
    unsigned char unk8cd;
    unsigned char unk8ce;
    int nextCursor;         /* 0x8d0 */
    int cursorFrames;       /* 0x8d4 */
    Matrix44 leftMatrix;    /* 0x8e0 */
    char pad920[0x984 - 0x920];
    unsigned char bought;   /* 0x984 */
    unsigned char noticeShown;  /* 0x985 */
    unsigned char modelLoaded;  /* 0x986 */
    int modelWait;          /* 0x988 */
    int slowScroll;         /* 0x98c */
    int fastScroll;         /* 0x990 */
    unsigned fastAfter;     /* 0x994 */
    int scrollFrames;       /* 0x998 */
    char pad99c[0x9b0 - 0x99c];
    Sprite gaugeLow;        /* 0x9b0 */
    Sprite gaugeHigh;       /* 0x9dc */
    char pada08[0xa0c - 0xa08];
    void *itemWindow;       /* 0xa0c */
    int unka10;
    unsigned char messageWaits; /* 0xa14 */
    char pada15[0xa3c - 0xa15];
    DigitPanel *digits;     /* 0xa3c */
    unsigned char byButton; /* 0xa40 */
    char pada41;
    unsigned char ready;    /* 0xa42 */
};

#endif
