/* HSTMATCH module=hstp_trans_main.prx start=0x0006a2a8 end=0x0006a3e8 symbol=FUN_0006a2a8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p7, Gemini 4 Neon, medium); exact match verified; names and types await human review. MATCH-PENDING matching idiom: the walk over the nodes keeps a second copy of the node it stands on, and the inner step takes the frame before the animation. */
/* Walks the scene model tree and resets every model's animation to index 0, frame 0, non-looping, speed 1.0f. */
#pragma inline_depth(8)

struct Model {
    virtual ~Model();
    virtual void SetAnimation(int animation);
    char pad04[0xc0 - 4];
    unsigned char looping;
    char padc1[3];
    float speed;
    char padc8[8];
    float shownSpeed;
    char padd4[0x1b0 - 0xd4];
};

struct ModelArray {
    int count;
    Model *data;
    Model *begin() { return data; }
    Model *end() { return data + count; }
};

struct Node {
    int unk00;
    char head[8];
    Node *first;
    ModelArray models;
};

struct Tree {
    int unk00;
    Node *root;
    int unk08;
    Node *first;
    ModelArray models;
    ModelArray &Models() { return models; }
    Node *end() { return reinterpret_cast<Node *>(&root); }
};

extern "C" {
extern Tree *DAT_003daf68;
void FUN_00058090(Model *, int channel, int frame, int unk);
void FUN_000587ac(Model *, int channel, int unk, float time);
void FUN_00059ac0(Model *, int channel, int unk);
void FUN_00059ba8(Model *, int channel, float weight);
void FUN_00059d68(Model *, int channel);
void FUN_000652ac(Node **);
}

struct Rewind {
    int animation;
    int frame;
    Rewind(int a, int f) : animation(a), frame(f) {}
};

inline void ForEachImpl(Model *first, Model *last, int frame, int animation)
{
    for (; first != last; ++first) {
        first->SetAnimation(animation);
        FUN_00058090(first, 0, frame, 0);
        FUN_000587ac(first, 0, 0, 0.0f);
        FUN_00059ac0(first, 0, -1);
        first->looping = 0;
        FUN_00059ba8(first, -1, 1.0f);
        first->speed = 1.0f;
        FUN_00059d68(first, -1);
        first->shownSpeed = first->speed;
    }
}

template <class Item, class Function>
inline void ForEach(Item *first, Item *last, const Function &original)
{
    ForEachImpl(first, last, original.frame, original.animation);
}

template <class Function>
inline void ForAll(ModelArray &models, Function function)
{
    ForEach(models.begin(), models.end(), function);
}

inline void ForModels(Node *&at, const Rewind &function)
{
    Node *cur = at;
    for (; cur != DAT_003daf68->end(); FUN_000652ac(&at), cur = at)
        ForAll(DAT_003daf68->Models(), function);
}

extern "C" void FUN_0006a2a8(void)
{
    Node *at = DAT_003daf68->first;
    if (at != DAT_003daf68->end()) {
        const Rewind &rewind = Rewind(0, 0);
        ForModels(at, rewind);
    }
}
