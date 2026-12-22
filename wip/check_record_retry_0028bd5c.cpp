/* HSTMATCH module=EBOOT.BIN start=0x0028bd5c end=0x0028be78 symbol=FUN_0028bd5c lang=c++ */
struct Record {
    int first;
    int second;
    int type;
    int number;
    int flag;
    char unk14[0x60 - 0x14];
};
struct Item {
    char unk00[0x30];
    int number;
    int type;
    char unk38[0x5b - 0x38];
    unsigned char flag;
};
struct State {
    char unk00[0xcc];
    int first;
    int second;
};
extern State *DAT_0034a114;
extern "C" unsigned char FUN_0022cb40(int, int, int, int);
struct Iterator {
    Record *p;
    Iterator(Record *p_) : p(p_) {}
    Record &operator*() const { return *p; }
    Iterator &operator++() { ++p; return *this; }
};
inline bool operator==(const Iterator &a, const Iterator &b) { return a.p == b.p; }
inline bool operator!=(const Iterator &a, const Iterator &b) { return !(a == b); }
struct Records {
    Record *data;
    unsigned count;
    Iterator begin() const { return Iterator(data); }
    Iterator end() { return Iterator(data + count); }
};
extern "C" bool FUN_0028bd5c(Records *records, Item *item)
{
    Iterator it = records->begin();
    int first = DAT_0034a114->first;
    int second = DAT_0034a114->second;
    int result = 0;
    for (; it != records->end(); ++it) {
        Record &rec = *it;
        if (rec.first == first + 1 && rec.second == second + 1 &&
            rec.number == item->number && rec.type == item->type) {
            int different = FUN_0022cb40(first, second, rec.number % 100, rec.type) ^ 1;
            if (different)
                result = true;
            else if (rec.flag == 1)
                result = !item->flag;
            break;
        }
    }
    return result;
}
// NEAR 61/71. The fourth FUN_0022cb40 argument is the compared record type;
// its unsigned-byte return is confirmed by src/eboot/read_table_byte_0022cb40.c.
// Iterator end reload, entry scheduling and return control flow remain different.
// Return-via-break, direct returns, alternate iterator constness and disabling
// loop invariants did not reproduce retail. Shared item/state types are provisional.
// near miss from lane terraflex-20261205 (unreviewed)
