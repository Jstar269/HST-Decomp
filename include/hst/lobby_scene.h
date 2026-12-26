/* The lobby scene seen by its start and update sources: the challenge record, the pointer vectors and the menu. C++ only. */
#ifndef HST_LOBBY_SCENE_H
#define HST_LOBBY_SCENE_H

struct RecordColor {
    unsigned char r, g, b;
};

struct RecordTriple {
    short x, y, z;
};

struct ChallengeRecord {
    char name[16];          /* 0x00 */
    unsigned short unk10;
    char title[16];         /* 0x12 */
    short unk22, unk24;
    unsigned char side, unk27, kind, unk29, unk2a, unk2b; /* 0x26 */
    char games, unk2d;      /* 0x2c */
    unsigned char unk2e;
    char unk2f;
    unsigned char unk30, unk31;
    char unk32;
    unsigned char unk33, unk34;
    short character;        /* 0x36 */
    short costume;          /* 0x38 */
    short partner;          /* 0x3a */
    short partnerCostume;   /* 0x3c */
    char rival1[16];        /* 0x3e */
    char rival2[16];        /* 0x4e */
    RecordColor color;      /* 0x5e */
    RecordTriple triple;    /* 0x62 */
    short unk68, unk6a;
    ChallengeRecord();
};

template <class T> struct It {
    T *ptr;
    It(T *p) : ptr(p) {}
    T &operator*() const { return *ptr; }
    It &operator++()
    {
        ++ptr;
        return *this;
    }
};
template <class T> inline bool operator==(const It<T> &a, const It<T> &b) { return a.ptr == b.ptr; }
template <class T> inline bool operator!=(const It<T> &a, const It<T> &b) { return !(a == b); }

struct ListTag {};

template <class T> struct Vector {
    void *data;             /* the pointer vectors share one untyped implementation */
    unsigned size;
    unsigned capacity;
    It<T> begin() { return It<T>((T *)data); }
    void shrink(int n, ListTag) { size -= n; }
    void eraseLast(int n) { shrink(n, ListTag()); }
    void clear() { eraseLast(size); }
    It<T> end() { return It<T>((T *)data + size); }
};

struct TalkInfo {
    char pad00[0x30];
    int id;                 /* 0x30 */
    int character;          /* 0x34 */
};

/* Something on the lobby stage that is updated every frame. */
struct StageObject {
    virtual void unk0();
    virtual void Update();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void Place();

    char pad04[0x60 - 4];
    int unk60;              /* 0x60 */
};

struct MenuData;
struct ScriptText;
struct Model;
struct Layout;
struct Prompt;
struct VoiceQueue;
struct VoiceRequest;

/* The menu of the lobby: a state machine whose state 0 is "closed". */
struct LobbyMenu {
    int unk0;
    int state;              /* 0x04 */
    char pad08[0x10 - 0x08];
    int unk10;              /* 0x10 */
    char pad14[0x18 - 0x14];
    ScriptText *text;       /* 0x18 */
    MenuData *data;         /* 0x1c */
    int unk20;              /* 0x20 */
    char pad24[0x28 - 0x24];
    Model *loading;         /* 0x28: the "now loading" model */
    void *messages;         /* 0x2c */
    Layout *itemLayout;     /* 0x30 */
    char pad34[0x54 - 0x34];
    void *unk54;            /* 0x54 */
    Prompt *prompt;         /* 0x58 */
    char pad5c[0x61 - 0x5c];
    bool locked;            /* 0x61 */
    bool lockedVisible;     /* 0x62 */
    char pad63[0x90 - 0x63];
    bool unk90, unk91;      /* 0x90 */
    char pad92[0xe0 - 0x92];
    int unke0;              /* 0xe0 */
    bool unke4;             /* 0xe4 */

    bool IsState(int s) const { return state == s; }
    bool IsLocked() const { return locked && !lockedVisible; }
    void ClearFade()
    {
        unk90 = false;
        unk91 = false;
    }
};

struct EventTable;
struct LobbySound;
struct ItemNames;
struct LobbyCursor;
struct EffectPool;
struct LobbyScreen;

struct LobbyVec4 {
    float x, y, z, w;
};

struct Lobby {
    void *vtable;           /* 0x00 */
    char pad004[0x3c - 0x04];
    EventTable *events;     /* 0x3c */
    Vector<StageObject *> objects; /* 0x40 */
    Vector<TalkInfo *> talkers; /* 0x4c */
    Vector<StageObject *> spoken; /* 0x58 */
    Vector<void *> buffers; /* 0x64 */
    Vector<void *> unk70;   /* 0x70 */
    Vector<void *> unk7c;   /* 0x7c */
    Vector<void *> unk88;   /* 0x88 */
    int unk94;              /* 0x94 */
    int playerKept;         /* 0x98 */
    char pad09c[0xa0 - 0x9c];
    LobbyVec4 unka0;        /* 0xa0 */
    LobbyVec4 unkb0;        /* 0xb0 */
    int unkc0;              /* 0xc0 */
    int step;               /* 0xc4 */
    int frame;              /* 0xc8 */
    int unkcc;              /* 0xcc */
    int unkd0;              /* 0xd0 */
    int unkd4, unkd8, unkdc; /* 0xd4 */
    bool unke0, unke1, unke2; /* 0xe0 */
    int next;               /* 0xe4 */
    int target;             /* 0xe8 */
    int unkec;              /* 0xec */
    bool unkf0, unkf1, unkf2; /* 0xf0 */
    bool unkf3;             /* 0xf3 */
    bool challengeWaiting;  /* 0xf4 */
    bool unkf5;             /* 0xf5 */
    bool eventWaiting;      /* 0xf6 */
    bool unkf7, unkf8, unkf9; /* 0xf7 */
    bool unkfa, unkfb, unkfc; /* 0xfa */
    bool longMatch;         /* 0xfd */
    bool unkfe;             /* 0xfe */
    int unk100;             /* 0x100 */
    char challenge[0x10];   /* 0x104 */
    char unk114[0x10];      /* 0x114 */
    char nextChallenge[0x10]; /* 0x124 */
    int unk134[6];          /* 0x134 */
    VoiceRequest *voice;    /* 0x14c */
    int voiceArg;           /* 0x150 */
    int idleFrames;         /* 0x154 */
    int unk158;             /* 0x158 */
    LobbyMenu *menu;        /* 0x15c */
    LobbySound *sound;      /* 0x160 */
    LobbyCursor *cursor;    /* 0x164 */
    int scene;              /* 0x168: scene to change to, 89 for none */
    LobbyScreen *screen;    /* 0x16c: the screen that covers the lobby */
    EffectPool *effects;    /* 0x170 */
    void *unk174;           /* 0x174 */
    ItemNames *itemNames;   /* 0x178 */
    VoiceQueue *voices;     /* 0x17c */
    int items[3];           /* 0x180 */
    bool unk18c, unk18d, unk18e; /* 0x18c */
};

#endif
