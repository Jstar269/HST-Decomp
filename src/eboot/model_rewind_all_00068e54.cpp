/* HSTMATCH module=EBOOT.BIN start=0x00068e54 end=0x00068f94 symbol=FUN_00068e54 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the walk is one loop over the assets, and the step is a function object with its fields in their own order; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the end of the walk is tested before the loop and again by the loop, and the function object is held through a reference to a temporary, which only keeps it in memory. */
/* Sets the animation of every model of the effect manager back to number 0, frame 0, not looping, at normal speed: once
   for each loaded asset. Names provisional. */
#pragma inline_depth(8)

struct Model {
    virtual ~Model();
    virtual void SetAnimation(int animation);
    char pad04[0xc0 - 4];
    unsigned char looping;      /* 0xc0 */
    float speed;                /* 0xc4 */
    char padc8[8];
    float shownSpeed;           /* 0xd0 */
    char padd4[0x1b0 - 0xd4];
};

struct ModelArray {
    int count;
    Model *data;
    Model *begin() { return data; }
    Model *end() { return data + count; }
};

struct AssetNode;

struct AssetTree {
    int unk00;
    AssetNode *root;            /* 0x04 the end node starts here */
    int unk08;
    AssetNode *first;           /* 0x0c */
    AssetNode *end() { return reinterpret_cast<AssetNode *>(&root); }
    bool IsEnd(AssetNode *node) { return node == end(); }
};

struct EffectManager {
    AssetTree assets;           /* 0x00 */
    ModelArray models;          /* 0x10 */
};

extern "C" {
extern EffectManager *DAT_00331c28;
void FUN_0005743c(Model *, int channel, int frame, int unk);
void FUN_00057b58(Model *, int channel, int unk, float time);
void FUN_00058ddc(Model *, int channel, int unk);
void FUN_00058ec4(Model *, int channel, float weight);
void FUN_00059084(Model *, int channel);
void FUN_000643e8(AssetNode **node);        /* next node */
}

struct Rewind {
    int animation;
    int frame;
    Rewind(int a, int f) : animation(a), frame(f) {}
    void operator()(Model *model)
    {
        model->SetAnimation(animation);
        FUN_0005743c(model, 0, frame, 0);
        FUN_00057b58(model, 0, 0, 0.0f);
        FUN_00058ddc(model, 0, -1);
        model->looping = 0;
        FUN_00058ec4(model, -1, 1.0f);
        model->speed = 1.0f;
        FUN_00059084(model, -1);
        model->shownSpeed = model->speed;
    }
};

/* std::for_each */
template <class T, class Function>
inline void ForEach(T first, T last, Function function)
{
    for (; first != last; ++first)
        function(first);
}

template <class Function>
inline void ForAll(ModelArray &models, Function function)
{
    ForEach(models.begin(), models.end(), function);
}

template <class Function>
inline void ForAssets(AssetNode *&at, const Function &function)
{
    for (; !DAT_00331c28->assets.IsEnd(at); FUN_000643e8(&at))
        ForAll(DAT_00331c28->models, function);
}

extern "C" void FUN_00068e54(void)
{
    AssetNode *at = DAT_00331c28->assets.first;
    if (!DAT_00331c28->assets.IsEnd(at)) {
        const Rewind &rewind = Rewind(0, 0);
        ForAssets(at, rewind);
    }
}
