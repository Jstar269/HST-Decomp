/* HSTMATCH module=hstp_trans_main.prx start=0x0005fd08 end=0x0005fde8 symbol=FUN_0005fd08 lang=c++ */
/* Reconstruction by an AI agent: port of slots_release_all_0005ef18.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#pragma opt_strength_reduction off

struct Item;
struct ItemOwner;

extern "C" {
void FUN_0005fe20(ItemOwner *owner, int index, float time);
void FUN_0005e634(Item *item, int flag);   /* deleting destructor */
}

struct ItemList {
    Item **data;
    int size;
    int capacity;
    Item *&operator[](unsigned i) { return data[i]; }
    Item *&At(int i) { return data[i]; }
    unsigned Size() const { return size; }
};

struct BitList {
    unsigned *words;
    bool Test(unsigned i) const 
    {
        unsigned word = words[i >> 5];
        return (word & (1u << (i & 31))) != 0;
    }
};

struct ItemOwner {
    char pad00[0xa0];
    int current;        /* 0xa0 */
    int unka4;
    ItemList items;     /* 0xa8 */
    BitList owned;      /* 0xb4: the items this object must delete itself */

    void Release(int index)
    {
        if (index < 0 || index >= items.Size())
            return;
        if (current == index)
            FUN_0005fe20(this, -1, 0.0f);
        Item *&item = items.At(index);
        if (item == 0)
            return;
        if (owned.Test(index)) {
            if (item != 0) {
                FUN_0005e634(item, 1);
                items[index] = 0;
            }
        } else {
            item = 0;
        }
    }
};

extern "C" void FUN_0005fd08(ItemOwner *self)
{
    for (int i = 0; i < self->items.Size(); i++)
        self->Release(i);
}
