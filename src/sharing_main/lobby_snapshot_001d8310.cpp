/* HSTMATCH module=hstp_trans_main.prx start=0x001d8310 end=0x001d86b0 symbol=FUN_001d8310 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Lobby script manager: stores the state of every lobby object, the camera and the selection in the saved game. */
struct Vec4 {
    float x, y, z, w;
    Vec4 &operator=(const Vec4 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

struct SavedObject {
    int kind;                   /* 0x00 */
    int unk4;
    short unk8;
    short unka;
    short count;                /* 0x0c */
    unsigned char unke;
    char padf;
    Vec4 pos;                   /* 0x10 */
    Vec4 dir;                   /* 0x20 */
};

struct SaveData {
    char pad0000[0xa210];
    SavedObject objects[48];    /* 0xa210 */
    char padab10[0xab20 - 0xab10];
    int unkab20;
    int unkab24;
    int object_count;           /* 0xab28 */
    int spot_x;                 /* 0xab2c */
    int spot_y;
    int spot_z;
    char padab38[0xab40 - 0xab38];
    int level;                  /* 0xab40 */
    int unkab44;
    int unkab48;
    unsigned char valid;        /* 0xab4c */
    unsigned char unkab4d;
    SavedObject *Objects() { return objects; }
    SavedObject *Object(unsigned i) { return &objects[i]; }
    SavedObject &Object2(int i) { return objects[i]; }
    void SetObjectCount(int n) { object_count = n; }
    void SetUnkab20(const int &v) { unkab20 = v; }
    void SetUnkab24(const int &v) { unkab24 = v; }
    void SetSpotX(int v) { spot_x = v; }
    void SetSpotY(int v) { spot_y = v; }
    void SetSpotZ(int v) { spot_z = v; }
    void SetLevel(int v) { level = v; }
    void SetUnkab44(int v) { unkab44 = v; }
    void SetUnkab48(int v) { unkab48 = v; }
    void SetValid(bool v) { valid = v; }
    void SetUnkab4d(bool v) { unkab4d = v; }
};

struct LobbyObject {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual Vec4 *GetPos();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual int GetKind();
    char pad04[0x30 - 4];
    int unk30;
    int unk34;
    int unk38;
    char pad3c[0x57 - 0x3c];
    unsigned char unk57;
};

struct ActorBase {
    char pad00[0xe0];
};

struct LobbyActor : ActorBase, LobbyObject {
};

struct ActorPose {
    char pad00[0x20];
    Vec4 dir;                   /* 0x20 */
};

template <class T> struct It {
    T *p_;
    It(T *p) : p_(p) {}
    T &operator*() const { return *p_; }
    It &operator++() { ++p_; return *this; }
};
template <class T> inline bool operator==(const It<T> &a, const It<T> &b) { return a.p_ == b.p_; }
template <class T> inline bool operator!=(const It<T> &a, const It<T> &b) { return !(a == b); }

template <class T> struct Vec {
    T *data_;
    unsigned size_;
    It<T> begin() const { return It<T>(data_); }
    It<T> end() { return It<T>(data_ + size_); }
};

struct Spot {
    char pad00[0x30];
    int x, y, z;                /* 0x30 */
};

struct LobbyManager {
    char pad00[0x40];
    Vec<LobbyObject *> objects; /* 0x40 */
    char pad48[0x94 - 0x48];
    Spot *spot;                 /* 0x94 */
    void *partner;              /* 0x98 */
    char pad9c[0xc0 - 0x9c];
    int partner_level;          /* 0xc0 */
    char padc4[0xcc - 0xc4];
    int unkcc;
    int unkd0;
    char padd4[0xfa - 0xd4];
    bool moved;                 /* 0xfa */
};

extern int DAT_00391f24;
extern int DAT_00391f28;

static inline int Clamp(int v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

struct PlayerCfg {
    char pad00[0x1034];
    unsigned short level;       /* 0x1034 */
    void SetLevel(unsigned short v) { level = Clamp(v, DAT_00391f24, DAT_00391f28); }
    unsigned short GetLevel() const { return level; }
};

struct PlayerData {
    char pad00[0x80];
    PlayerCfg cfg;              /* 0x80 */
};

extern "C" {
SaveData *FUN_00239ea4();
int FUN_0029a588(LobbyObject *obj);
ActorPose *FUN_0009573c(LobbyActor *actor);
}
extern Vec4 DAT_002cc280;
extern PlayerData *DAT_003ea8e8;
extern signed char DAT_003eb0b5;
extern signed char DAT_003eb0b6;

static inline void SetPartnerLevel(int level)
{
    DAT_003eb0b5 = level;
    DAT_003eb0b6 = level;
    DAT_003ea8e8->cfg.SetLevel(level);
}

extern "C" void FUN_001d8310(LobbyManager *self)
{
    unsigned count = 0;

    for (It<LobbyObject *> it = self->objects.begin(); it != self->objects.end(); ++it) {
        LobbyObject *obj = *it;
        SavedObject *out = &FUN_00239ea4()->Objects()[count];
        out->kind = obj->GetKind();
        out->unk4 = obj->unk30;
        out->unk8 = obj->unk34;
        out->unka = obj->unk38;
        out->count = FUN_0029a588(obj);
        out->unke = obj->unk57;
        out->pos = *obj->GetPos();
        out->dir = DAT_002cc280;
        LobbyActor *actor = 0;
        if (out->kind == 2 || out->kind == 3)
            actor = static_cast<LobbyActor *>(obj);
        if (actor)
            out->dir = FUN_0009573c(actor)->dir;
        count++;
        if (count >= 48)
            break;
    }
    FUN_00239ea4()->SetObjectCount(count);
    FUN_00239ea4()->SetUnkab20(self->unkcc);
    FUN_00239ea4()->SetUnkab24(self->unkd0);
    if (self->spot && !self->moved) {
        FUN_00239ea4()->SetSpotX(self->spot->x);
        FUN_00239ea4()->SetSpotY(self->spot->y);
        FUN_00239ea4()->SetSpotZ(self->spot->z);
    } else {
        FUN_00239ea4()->SetSpotX(-1);
        FUN_00239ea4()->SetSpotY(-1);
        FUN_00239ea4()->SetSpotZ(-1);
    }
    FUN_00239ea4()->SetValid(1);
    FUN_00239ea4()->SetUnkab4d(0);
    FUN_00239ea4()->SetUnkab44(0);
    FUN_00239ea4()->SetUnkab48(0);
    if (self->partner) {
        FUN_00239ea4()->SetLevel(DAT_003ea8e8->cfg.GetLevel());
        SetPartnerLevel(self->partner_level);
    } else {
        FUN_00239ea4()->SetLevel(-1);
        DAT_003eb0b5 = -1;
        DAT_003eb0b6 = -1;
    }
    self->moved = false;
}
