/* HSTMATCH module=hstp_trans_main.prx start=0x00151a24 end=0x00151c50 symbol=FUN_00151a24 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): Ground and Vector of hst/ground_load.h, plain double indexing in the loop that deletes, and records of the file with their counts; exact match verified; names and types await human review. */
/* Reloads the groups of points of a ground: deletes the old points and empties the groups, keeps the name of the file
   and, for each group in it, makes the points in a local group that is appended to the list and emptied again. */
#include "hst/ground_load.h"

struct Tag {};
struct Alloc {};

typedef Vector<GroundPoint *> PointGroup;
typedef Vector<PointGroup> PointGroups;

/* The file: a count and the groups, each of them a count and its records. */
struct PointRecord {
    int id;
    float x, y, z;
};

struct GroupRecord {
    int count;
    PointRecord points[1];
};

struct PointFile {
    int count;
    GroupRecord groups[1];
};

extern "C" {
void FUN_000104e0(void *file);
char *FUN_000149a8(char *to, const char *from);
void *FUN_0004cd8c(const char *name, int *size, int align, int mode);
void FUN_00147fbc(PointGroup *, int flag);
void FUN_00151c50(PointGroups *, const PointGroup *);
void FUN_00152534(PointGroups *, int n, Tag);
void FUN_00152ed0(PointGroup *, GroundPoint *const *, Tag);
}

/* The vector functions of the library, for a group. */
static inline void Shrink(PointGroup &v, int n, Alloc)
{
    v.size -= n;
}

static inline void Clear(PointGroup &v)
{
    Shrink(v, v.size, Alloc());
}

static inline void PushBack(PointGroup &v, GroundPoint *const &point)
{
    if (v.size < v.capacity) {
        ++v.size;
        v.data[v.size - 1] = point;
    } else {
        FUN_00152ed0(&v, &point, Tag());
    }
}

struct LocalGroup : PointGroup {
    LocalGroup()
    {
        data = 0;
        size = 0;
        capacity = 0;
    }
    ~LocalGroup() { FUN_00147fbc(this, 0); }
};

extern "C" void FUN_00151a24(Ground *self, const char *name)
{
    for (unsigned g = 0; g < self->pointGroups.size; g++) {
        for (unsigned i = 0; i < self->pointGroups[g].Size(); i++) {
            if (self->pointGroups[g][i] != 0) {
                delete self->pointGroups[g][i];
                self->pointGroups[g][i] = 0;
            }
        }
        Clear(self->pointGroups[g]);
    }
    FUN_00152534(&self->pointGroups, self->pointGroups.size, Tag());

    int size = 0;
    FUN_000149a8(self->pointPath, name);
    PointFile *file = (PointFile *)FUN_0004cd8c(name, &size, 16, 1);
    if (file != 0) {
        int groups = file->count;
        const GroupRecord *group = file->groups;
        LocalGroup points;
        for (int g = 0; g < groups; g++) {
            int count = group->count;
            const PointRecord *record = group->points;
            for (int i = 0; i < count; i++) {
                GroundPoint *point = (GroundPoint *)FUN_00000bcc(sizeof(GroundPoint));
                point->id = record->id;
                point->x = record->x;
                point->y = record->y;
                point->z = record->z;
                point->w = 1.0f;
                record++;
                PushBack(points, point);
            }
            group = (const GroupRecord *)record;    /* the next group follows the last record */
            FUN_00151c50(&self->pointGroups, &points);
            Clear(points);
        }
        FUN_000104e0(file);
    }
}
