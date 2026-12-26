/* HSTMATCH module=EBOOT.BIN start=0x00068e54 end=0x00068f94 symbol=FUN_00068e54 lang=c++ */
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
struct ModelArray { int count; Model *data; Model *begin() { return data; } Model *end() { return data + count; } };
struct Node { int unk00; char head[8]; Node *first; ModelArray models; };
struct Tree { int unk00; Node *root; int unk08; Node *first; ModelArray models; ModelArray &Models() { return models; } Node *end() { return reinterpret_cast<Node *>(&root); } };
struct Position { Node *node; Node *operator->() const { return node; } };
extern "C" {
extern Tree *DAT_00331c28;
void FUN_0005743c(Model *, int channel, int frame, int unk);
void FUN_00057b58(Model *, int channel, int unk, float time);
void FUN_00058ddc(Model *, int channel, int unk);
void FUN_00058ec4(Model *, int channel, float weight);
void FUN_00059084(Model *, int channel);
void FUN_000643e8(Node **);
}
struct Rewind {
    int animation;
    int frame;
    Rewind(int a, int f) : animation(a), frame(f) {}
    void operator()(Model &model) const
    {
        model.SetAnimation(animation);
        FUN_0005743c(&model, 0, frame, 0);
        FUN_00057b58(&model, 0, 0, 0.0f);
        FUN_00058ddc(&model, 0, -1);
        FUN_00058ec4(&model, -1, 1.0f);
        model.looping = 0;
        model.speed = 1.0f;
        FUN_00059084(&model, -1);
        model.shownSpeed = model.speed;
    }
};
template <class Item, class Function> inline void ForEach(Item *first, Item *last, Function function) { for (; first != last; ++first) function(*first); }
inline void ForModels(Rewind function) { for (Node *at = DAT_00331c28->first; at != DAT_00331c28->end(); FUN_000643e8(&at)) ForEach(DAT_00331c28->Models().begin(), DAT_00331c28->Models().end(), function); }
extern "C" void FUN_00068e54(void)
{
     ForModels(Rewind(0, 0));
}
