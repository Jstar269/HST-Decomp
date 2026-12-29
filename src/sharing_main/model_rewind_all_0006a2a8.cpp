/* HSTMATCH module=hstp_trans_main.prx start=0x0006a2a8 end=0x0006a3e8 symbol=FUN_0006a2a8 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/model_rewind_all_00068e54.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the walk is one loop over the assets, and the step is a function object with its fields in their own order; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the end of the walk is tested before the loop and again by the loop, and the function object is held through a reference to a temporary, which only keeps it in memory. */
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
extern EffectManager *DAT_003daf68;
void FUN_00058090(Model *, int channel, int frame, int unk);
void FUN_000587ac(Model *, int channel, int unk, float time);
void FUN_00059ac0(Model *, int channel, int unk);
void FUN_00059ba8(Model *, int channel, float weight);
void FUN_00059d68(Model *, int channel);
void FUN_000652ac(AssetNode **node);        /* next node */
}

struct Rewind {
    int animation;
    int frame;
    Rewind(int a, int f) : animation(a), frame(f) {}
    void operator()(Model *model)
    {
        model->SetAnimation(animation);
        FUN_00058090(model, 0, frame, 0);
        FUN_000587ac(model, 0, 0, 0.0f);
        FUN_00059ac0(model, 0, -1);
        model->looping = 0;
        FUN_00059ba8(model, -1, 1.0f);
        model->speed = 1.0f;
        FUN_00059d68(model, -1);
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
    for (; !DAT_003daf68->assets.IsEnd(at); FUN_000652ac(&at))
        ForAll(DAT_003daf68->models, function);
}

extern "C" void FUN_0006a2a8(void)
{
    AssetNode *at = DAT_003daf68->assets.first;
    if (!DAT_003daf68->assets.IsEnd(at)) {
        const Rewind &rewind = Rewind(0, 0);
        ForAssets(at, rewind);
    }
}
