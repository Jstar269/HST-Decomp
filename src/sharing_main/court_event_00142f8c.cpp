/* HSTMATCH module=hstp_trans_main.prx start=0x00142f8c end=0x0014441c symbol=FUN_00142f8c lang=c++ data=0x00382c44 helpers=FUN_001469e0@0x001469e0-0x00146eb4 */
/* Reconstruction by an AI agent: port of court_event_00137940.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x001469e0 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file; the start frames are read through locals that both loops share. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
/* Messages of the match to the court: puts the gimmicks, their sounds and the light back for the next rally, the next
   game or a new match, and gives the walkers beside the court new places. */
#define HST_SHARING_MAIN
#include "hst/court_walkers.h"
#include "hst/court_event.h"

extern "C" {
extern char DAT_003eaad8[];             /* sound system */
extern struct CourtGame *DAT_003e19f0;
int FUN_001c0010(void *, int);
void FUN_001c0018(void *, int *);
void FUN_00059c1c(float, void *, int);
void FUN_00059ca4(void *, int);
void FUN_0005ff00(void *, float);
void FUN_000d8ff4(NumberList *, const int *, const int *, EmptyTag);
void FUN_000c78a8(NumberList *, unsigned);
void FUN_000ed8d4(PointList *, unsigned, EmptyTag);
void FUN_00147da0(PointList *, const Vec4 *, const Vec4 *, EmptyTag);
void FUN_00137eb8(PointList *, unsigned);
void FUN_000ed9b8(PointList *, int);
int FUN_000e31ec(GameSettings *);
int FUN_000e31a0(GameSettings *);
void FUN_00236534(Walker *, const Vec4 &);
}

extern "C" void FUN_001469e0(DimGround *self)
{
    DimStep(self);
}

inline NumberList::NumberList(const NumberList &v)
{
    EmptyTag tag;
    FUN_000d8ff4(this, v.begin(), v.end(), tag);
}
inline void NumberList::Destroy() { PlacesDestroy((PlaceVector *)this, 0); }
inline void NumberList::reserve(unsigned n)
{
    if (capacity < n)
        FUN_000c78a8(this, n);
}

inline PointList::PointList(const PointList &v)
{
    EmptyTag tag;
    FUN_00147da0(this, v.begin(), v.end(), tag);
}
inline void PointList::Destroy() { FUN_000ed9b8(this, 0); }
inline void PointList::drop(unsigned n) { FUN_000ed8d4(this, n, EmptyTag()); }
inline void PointList::reserve(unsigned n)
{
    if (capacity < n)
        FUN_00137eb8(this, n);
}

static inline void StopSound(int *handle)
{
    if (FUN_001c0010(DAT_003eaad8, *handle))
        FUN_001c0018(DAT_003eaad8, handle);
}

/* Takes some light away, down to a lower limit. */
static inline void Darken(LightColor &color)
{
    color.x -= 0.2f;
    color.y -= 0.2f;
    color.z -= 0.2f;
    if (color.z <= 0.3f) {
        color.x = 0.3f;
        color.y = 0.3f;
        color.z = 0.3f;
    }
}

static inline void SetColor(LightColor &color, float r, float g, float b)
{
    color.x = r;
    color.y = g;
    color.z = b;
}

static inline void Rewind(CourtModel *model)
{
    FUN_00059ca4(model, -1);
    FUN_0005ff00(model, 0.0f);
    model->frame = 0.0f;
}

/* As PickPlace, for the walkers that are there. */
static inline int PickWalkerPlace(PlaceVector &places, int i, const ItemList<Walker *> &walkers)
{
    if (i == 0)
        return i;
    if (i == 1 && walkers.size < 3) {
        int k = 1;
        if (places[0] <= LAST_NEAR_PLACE) {
            for (; k < PLACES; k++) {
                if (places[k] > LAST_NEAR_PLACE)
                    break;
            }
            return k;
        } else {
            for (; k < PLACES; k++) {
                if (places[k] <= LAST_NEAR_PLACE)
                    break;
            }
        }
        return k;
    }
    return i;
}

extern "C" int FUN_00142f8c(CourtState *self, int message)
{
    switch (message) {
    case MESSAGE_4:
        self->unk141d = 0;
        self->active = 1;
        self->phase = 3;
        self->unk141c = 1;
        break;
    case MESSAGE_19:
        self->active = 0;
        break;
    case MESSAGE_16:
    case MESSAGE_18:
        if (message == MESSAGE_18) {
            self->active = 0;
            for (int i = 0; i < self->emitters.size; i++)
                if (FUN_001c0010(DAT_003eaad8, self->emitters[i].handle))
                    FUN_001c0018(DAT_003eaad8, &self->emitters[i].handle);
        }
        StopSound(&self->sound1374);
        StopSound(&self->sound137c);
        StopSound(&self->sound1380);
        self->phase = 0;
        for (int i = 0; i < self->props.size; i++) {
            Matrix place = UNIT_MATRIX;
            CourtProp *prop = self->props[i];
            PropShadow *shadow = self->propShadows[i];
            CourtModel *model = &prop->model;
            if (prop->state == 1 && (prop->kind == 2 || prop->kind == 6 || prop->kind == 8)) {
                place.row3.y = 100.0f;
                ShadowSetMatrix(model, &place);
                ShadowSetMatrix(shadow->model, &place);
                prop->visible = 0;
                prop->state = 2;
            } else if (prop->state == 1 && prop->kind == 3) {
                prop->state = 2;
                prop->visible = 1;
            } else if (prop->state == 1 && prop->kind == 1) {
                prop->state = 2;
                Darken(self->light[0].ambient);
                Darken(self->light[2].ambient);
            } else if (prop->state == 2 && prop->kind == 1) {
                prop->visible = 1;
            }
        }
        self->marks.clear();
        NumberList(self->marks).GiveTo(self->marks);
        self->points.clear();
        PointList(self->points).GiveTo(self->points);
        break;
    case MESSAGE_8:
        self->phase = 0;
        self->unk141c = 0;
        self->unk141d = 0;
        self->unk1440 = 1;
        self->unk142c = 0;
        self->unk14b0 = 0;
        self->dimmed = 0;
        self->unk145c = -1;
        self->unk14b8 = 0;
        self->unk14b9 = 0;
        if (self->unk1444 == 1)
            self->unk1444 = 2;
        self->hits.reset();
        for (int i = 0; i < self->props.size; i++) {
            Matrix place = UNIT_MATRIX;
            CourtProp *prop = self->props[i];
            PropShadow *shadow = self->propShadows[i];
            CourtModel *model = &prop->model;
            if (prop->state == 1 && (prop->kind == 2 || prop->kind == 6 || prop->kind == 8)) {
                place.row3.y = 100.0f;
                ShadowSetMatrix(model, &place);
                ShadowSetMatrix(shadow->model, &place);
                prop->visible = 0;
                prop->state = 2;
            } else if (prop->kind == 7) {
                prop->state = 0;
                prop->visible = 0;
            } else if (prop->kind == 10) {
                prop->unk445 = 0;
                prop->unk446 = 0;
            } else if (prop->state == 2 && (prop->kind == 4 || prop->kind == 5)) {
                place.row3.y = 100.0f;
                ShadowSetMatrix(model, &place);
                ShadowSetMatrix(shadow->model, &place);
                prop->visible = 0;
                prop->state = 3;
            } else if (prop->state == 1 && prop->kind == 3) {
                prop->state = 2;
                prop->visible = 1;
            } else if (prop->state == 1 && prop->kind == 1) {
                prop->state = 2;
                prop->visible = 1;
                Darken(self->light[0].ambient);
                Darken(self->light[2].ambient);
            } else if (prop->state == 2 && prop->kind == 1) {
                prop->visible = 1;
                prop->state = 3;
            }
        }
        StopSound(&self->sound137c);
        StopSound(&self->sound1380);
        break;
    case MESSAGE_12:
        self->unk141d = 0;
        break;
    case MESSAGE_22:
    case MESSAGE_14:
        self->unk141d = 0;
        self->unk1440 = 1;
        int *marks;
        int mark, now;
        for (int i = 0; i < self->props.size; i++) {
            CourtProp *prop = self->props[i];
            CourtModel *model = &prop->model;
            if (prop->loaded) {
                marks = self->marks.data;
                now = DAT_003e19f0->clock->frame;
                mark = marks[(unsigned)i];
                float frame = mark + now;
                FUN_00059c1c(frame, model, -1);
            }
        }
        for (int i = 0; i < self->propShadows.size; i++) {
            if (self->propShadows[i]->loaded) {
                marks = self->marks.data;
                now = DAT_003e19f0->clock->frame;
                mark = marks[(unsigned)i];
                float frame = mark + now;
                FUN_00059c1c(frame, self->propShadows[i]->model, -1);
            }
        }
        self->hits.reset();
        self->phase = 0;
        self->unk141c = 0;
        for (int i = 0; i < self->props.size; i++) {
            CourtProp *prop = self->props[i];
            CourtModel *model = &prop->model;
            if (prop->visible && prop->state != 2 && prop->kind != 1) {
                prop->visible = 0;
            } else if (prop->state == 2 && prop->kind == 1) {
                prop->state = 1;
                prop->visible = 0;
                self->light[0].ambient.x += 0.2f;
                self->light[0].ambient.y += 0.2f;
                self->light[0].ambient.z += 0.2f;
                self->light[2].ambient.x += 0.2f;
                self->light[2].ambient.y += 0.2f;
                self->light[2].ambient.z += 0.2f;
            } else if (self->dimmed && self->unk14b0 && prop->visible && prop->state == 2 && prop->kind == 9) {
                self->light[0] = self->savedLight;
                prop->visible = 0;
                prop->state = 0;
                self->dimmed = 0;
            } else if (self->dimmed && self->unk14b0 && !prop->visible && prop->state == 0 && prop->kind == 9) {
                prop->state = 2;
                prop->visible = 1;
                self->savedLight = self->light[0];
                SetColor(self->light[0].ambient, 0.1f, 0.1f, 0.1f);
                SetColor(self->light[0].suns.sun[0].color, 0.1f, 0.4f, 0.15f);
                SetColor(self->light[0].suns.sun[1].color, 0.0f, 0.0f, 0.0f);
                self->dimmed = 0;
            } else if (prop->unk445 && prop->unk446 && prop->kind == 10) {
                prop->state--;
                float frame = prop->state;
                FUN_00059c1c(frame, model, -1);
                FUN_0005ff00(model, frame);
                prop->unk445 = 0;
            } else if (self->unk1444 == 1 && prop->state == 1 && (prop->kind == 4 || prop->kind == 5)) {
                prop->state = 0;
                Rewind(model);
                StopSound(&self->sound137c);
            } else if (prop->state == 2 && (prop->kind == 4 || prop->kind == 5)) {
                prop->visible = 0;
                if (prop->kind == 5)
                    StopSound(&self->sound1380);
            }
        }
        break;
    case MESSAGE_20:
        if (FUN_000e31ec(GAME_SETTINGS)) {
            self->phase = 0;
            self->unk141c = 0;
        } else if (MatchRules()->unk84 || MatchRules()->unk61 || FUN_000e31a0(GAME_SETTINGS)
                   || MatchRules()->unk85) {
            self->phase = 2;
            self->unk141c = 1;
        } else {
            self->phase = 3;
            self->unk141c = 1;
        }
        break;
    case MESSAGE_24: {
        self->dimmed = 0;
        for (int i = 0; i < self->props.size; i++) {
            CourtProp *prop = self->props[i];
            PropShadow *shadow = self->propShadows[i];
            CourtModel *model = &prop->model;
            ShadowSetMatrix(model, &prop->home);
            ShadowSetMatrix(shadow->model, &prop->home);
            prop->visible = 0;
            prop->state = 0;
            if (prop->kind == 4 || prop->kind == 5)
                Rewind(model);
            if (self->number == 2) {
                SetColor(self->light[0].ambient, 1.0f, 1.0f, 1.0f);
                SetColor(self->light[2].ambient, 0.75f, 0.75f, 0.75f);
            }
        }
        self->unk1444 = 0;
        self->marks.reserve(16);
        self->points.reserve(16);
        int all[PLACES] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17};
        int ends[PLACES] = {0, 1, 2, 15, 16, 17, 0, 1, 2, 15, 16, 17, 0, 1, 2, 15, 16, 17};
        const int *source;
        if (GAME_SETTINGS->allPlaces)
            source = all;
        else
            source = ends;
        PlaceVector places(source, source + PLACES);
        random_shuffle(places.begin(), places.end(), self->random);
        for (int i = 0; i < self->walkers.size; i++) {
            int k = PickWalkerPlace(places, i, self->walkers);
            float x = -COURT_HALF_WIDTH + 2.0f * (COURT_HALF_WIDTH * (places[k] % PLACE_COLUMNS)) / 3.0f
                + self->random.Range(0.0f, PLACE_WIDTH);
            float z = -COURT_HALF_LENGTH + 2.0f * (COURT_HALF_LENGTH * (places[k] / PLACE_COLUMNS)) / 6.0f
                + self->random.Range(0.0f, PLACE_LENGTH);
            if (Abs(z) < NET_CLEARANCE) {
                if (z < 0.0f)
                    z = -NET_CLEARANCE;
                else
                    z = NET_CLEARANCE;
            }
            if (Abs(z) > COURT_HALF_LENGTH - END_CLEARANCE) {
                if (z > 0.0f)
                    z -= END_CLEARANCE;
                else
                    z += END_CLEARANCE;
            }
            Vec4 position(x, 0.0f, z, 1.0f);
            WalkerPlace(self->walkers[i], position);
            FUN_00236534(self->walkers[i], position);
        }
        places.Destroy();
        break;
    }
    }
    return 0;
}
