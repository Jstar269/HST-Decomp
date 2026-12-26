/* Item boxes of a court and the actor that opens one. C++ only; needs ModelHolder (hst/model_holder.h). */
#ifndef HST_ITEM_BOX_H
#define HST_ITEM_BOX_H

/* An item box that is placed on a court. */
struct ItemBox {
    int stage;              /* 0x00 */
    int round;              /* 0x04 */
    int index;              /* 0x08 */
    int code;               /* 0x0c */
    int once;               /* 0x10 */
    char pad14[0x2e - 0x14];
    char sound[0x60 - 0x2e]; /* 0x2e */
};
struct ItemBoxes {
    ItemBox *begin;
    int count;
};
struct ItemGame {
    char pad[0xcc];
    int stage;              /* 0xcc */
    int round;              /* 0xd0 */
    char padd4[0x17c - 0xd4];
    int itemLog;            /* 0x17c */
};
struct ItemActor {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8(int, int);
    char pad4[0x30 - 4];
    int code;               /* 0x30 */
    int index;              /* 0x34 */
    char pad38[0x5b - 0x38];
    bool opened;            /* 0x5b */
    char pad5c[0x70 - 0x5c];
    ModelHolder *holder;
    char pad74[0x1fc - 0x74];
    int effect;
};
struct Tag {};
static inline bool IsNotEnd(ItemBox *p, ItemBox *end, Tag)
{
    return !(p == end);
}

#endif
