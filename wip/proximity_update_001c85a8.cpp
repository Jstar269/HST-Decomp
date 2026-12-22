/* HSTMATCH module=EBOOT.BIN start=0x001c85a8 end=0x001c8b04 symbol=FUN_001c85a8 lang=c++ */


struct ProximityVector { float x, y, z, w; } __attribute__((aligned(16)));
struct ProximityMatrix { ProximityVector row0, row1, row2, row3; ProximityMatrix() {} ProximityMatrix(const ProximityMatrix &m) : row0(m.row0), row1(m.row1), row2(m.row2), row3(m.row3) {} } __attribute__((aligned(16)));
struct ProximityTarget;
struct ProximityOwner;
struct ProximityCamera;
struct ProximityState;

struct ProximityTarget {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual const ProximityVector *position();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual int kind();
    char unknown_04[76];
    float radius;
};

struct OwnerData {
    char unknown_00[240];
    int index;
};

struct PrimaryProximityOwner {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void readVector(ProximityVector *);
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void activate();
    char unknown_04[84];
    OwnerData *data;
    char unknown_5c[132];
};

struct ProximityOwner : PrimaryProximityOwner, ProximityTarget {};

struct ProximityCamera {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual const ProximityVector *position();
};
struct ProximityFlags { char unknown_00[139]; signed char unknownLow : 2; signed char filter : 2; signed char unknownHigh : 4; };
struct ProximityServices { char unknown_00[0x1324]; void *records; };
struct ProximityList { ProximityTarget **data; unsigned size; unsigned capacity; };
struct ProximityIterator { ProximityTarget **current; };
struct FilterInput { ProximityMatrix matrix; float cutoff; };
struct Filter { char unknown_00[80]; } __attribute__((aligned(16)));
struct RangeTag {};

struct ProximityState {
    char unknown_00[64];
    ProximityList targets;
    char unknown_4c[72];
    ProximityTarget *active;
    char unknown_98[95];
    unsigned char disabled;
    char unknown_f8[28];
    signed char pending;
    char unknown_115[103];
    void *context;
};

extern "C" {
extern ProximityServices *DAT_0033b574;
extern ProximityCamera *DAT_0034a118;
extern ProximityFlags *DAT_002cfc8c;
extern float DAT_002eaa24;
extern const char DAT_002eaa28[];
int FUN_0012d76c(ProximityServices *);
const ProximityMatrix *FUN_00093818(ProximityCamera *);
void FUN_001ce354(ProximityList *, ProximityTarget **, ProximityTarget **, RangeTag);
void FUN_001c8c3c(Filter *, const FilterInput *);
void FUN_001cd9c0(ProximityIterator *, ProximityTarget **, ProximityTarget **, const Filter *);
void FUN_001cd8dc(ProximityList *, ProximityTarget **, ProximityTarget **, RangeTag);
void FUN_001c8c2c(ProximityIterator *, const ProximityIterator *);
int FUN_001c8c14(const ProximityIterator *, const ProximityIterator *);
void FUN_001c8c00(ProximityIterator *);
ProximityTarget **FUN_001c8bf8(const ProximityIterator *);
int FUN_001c8b14(const ProximityVector *, ProximityTarget *, ProximityTarget *);
void FUN_001c8b04(ProximityIterator *, const ProximityIterator *);
void FUN_00022434(ProximityVector *, const ProximityVector *, const ProximityVector *);
float FUN_000224d8(const ProximityVector *, const ProximityVector *);
void FUN_0001dfe8(ProximityFlags *, int);
void FUN_0001e23c(ProximityFlags *, int, int);
int FUN_00127870(int);
void FUN_0012b2b0(float, ProximityOwner *, int, int);
int *FUN_0014c384(void *, int);
void FUN_002869cc(ProximityTarget *, const char *, int);
void FUN_0028ac5c(ProximityTarget *);
void FUN_0028be78(void *, ProximityTarget *);
void FUN_001ce748(ProximityList *, int);
void FUN_001cc830(ProximityState *);
}

extern "C" int FUN_001c85a8(ProximityState *state)
{
    if (!state->disabled && !(DAT_0033b574 && FUN_0012d76c(DAT_0033b574)) &&
        DAT_002cfc8c->filter == 0) {
        ProximityMatrix matrix = *FUN_00093818(DAT_0034a118);
        ProximityList list = {0, 0, 0};
        FUN_001ce354(&list, state->targets.data, state->targets.data + state->targets.size, RangeTag());
        ProximityTarget **end = list.data + list.size;
        FilterInput filterInput;
        filterInput.matrix = matrix;
        filterInput.cutoff = DAT_002eaa24;
        Filter filter;
        FUN_001c8c3c(&filter, &filterInput);
        ProximityIterator removed;
        FUN_001cd9c0(&removed, list.data, end, &filter);
        FUN_001cd8dc(&list, removed.current, end, RangeTag());

        if (list.size != 0) {
            ProximityVector cameraPosition = *DAT_0034a118->position();
            ProximityIterator current = {list.data};
            ProximityIterator last = {list.data + list.size};
            ProximityVector camera = cameraPosition;
            ProximityIterator best;
            FUN_001c8c2c(&best, &current);
            if (FUN_001c8c14(&current, &last)) {
                for (FUN_001c8c00(&current); FUN_001c8c14(&current, &last); FUN_001c8c00(&current)) {
                    ProximityTarget **item = FUN_001c8bf8(&current);
                    ProximityTarget **selected = FUN_001c8bf8(&best);
                    if (FUN_001c8b14(&camera, *item, *selected)) {
                        FUN_001c8b04(&best, &current);
                    }
                }
            }
            ProximityIterator selected;
            FUN_001c8c2c(&selected, &best);
            if (selected.current != list.data + list.size) {
                ProximityTarget *target = *selected.current;
                const ProximityVector *origin = DAT_0034a118->position();
                const ProximityVector *position = target->position();
                ProximityVector difference;
                FUN_00022434(&difference, position, origin);
                float radius = target->radius;
                if (FUN_000224d8(&difference, &difference) < radius * radius) {
                    FUN_0001dfe8(DAT_002cfc8c, 0x2000);
                    FUN_0001e23c(DAT_002cfc8c, 0x2000, 1);
                    if (target->kind() == 3) {
                        state->active = target;
                        ProximityOwner *owner = static_cast<ProximityOwner *>(target);
                        if (FUN_00127870(owner->data ? owner->data->index : -1)) {
                            owner->activate();
                            owner->readVector(&matrix.row3);
                            FUN_0012b2b0(-1.0f, owner, 1, 1);
                        } else {
                            owner->activate();
                        }
                        *FUN_0014c384(DAT_0033b574->records, 11) = 0;
                        FUN_002869cc(target, DAT_002eaa28, 1);
                    } else if (target->kind() == 5) {
                        FUN_0028ac5c(target);
                    } else if (target->kind() == 4) {
                        FUN_0028be78(state->context, target);
                    }
                }
            }
        }
        FUN_001ce748(&list, 0);
    }
    if (state->pending != 0) {
        FUN_001cc830(state);
    }
    return 0;
}



// Recovered the typed proximity list, predicate, virtual calls, and owner adjustment.
// The remaining mismatch includes aggregate-copy scheduling, temporary lifetimes, and iterator control flow.
// Ruled out: POD matrix copy, aggregate filter initialization, and testing the bitfield as a raw mask.
// near miss from lane sol62-med-20261208 (unreviewed)
