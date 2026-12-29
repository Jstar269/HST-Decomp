/* HSTMATCH module=hstp_trans_main.prx start=0x00140468 end=0x00140e28 symbol=FUN_00140468 lang=c++ data=0x00382a40 helpers=FUN_001469e0@0x001469e0-0x00146eb4 */
/* Reconstruction by an AI agent: port of spawn_walkers_00134e1c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x001469e0 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
/* Puts one or two walkers of kind 15 beside the court: the places are shuffled, a second walker gets a
   place on the other side of the net. Every walker gets a shadow. Then two area objects and the props of the court are created. */
#define HST_SHARING_MAIN
#include "hst/court_walkers.h"

extern "C" void FUN_001469e0(DimGround *self)
{
    DimStep(self);
}

extern "C" void FUN_00140468(WalkerCourt *self)
{
    int count = self->random.Below(2) + 1;
    int all[PLACES] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17};
    int ends[PLACES] = {0, 1, 2, 15, 16, 17, 0, 1, 2, 15, 16, 17, 0, 1, 2, 15, 16, 17};
    const int *source;
    if (GAME_SETTINGS->allPlaces)
        source = all;
    else
        source = ends;
    PlaceVector places(source, source + PLACES);
    random_shuffle(places.begin(), places.end(), self->random);
    for (int i = 0; i < count; i++) {
        int k = PickPlace(places, i, count);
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
        Walker *walker = NewWalker(0, 15);
        Matrix matrix = UNIT_MATRIX;
        Vec4 position(x, 0.0f, z, 1.0f);
        matrix.row3 = position;
        WalkerPlace(walker, position);
        self->walkers.push_back(walker);
        CourtAdd(self, walker);
        Shadow *shadow = NewShadow();
        shadow->SetModel(walker->model);
        ShadowSetMatrix(shadow, &matrix);
        walker->SetShadow(shadow, self->unk138);
        self->shadows.push_back(shadow);
    }
    Vec4 high, low;
    AreaObj *area = NewArea(1);
    high = Vec4(12.0f, 0.0f, -9.12f, 1.0f);
    low = Vec4(-12.0f, 0.0f, -9.12f, 1.0f);
    AreaSetup(area, high, low);
    SetRange(area, self->unk1350, self->unk1354);
    self->areas.push_back(area);
    CourtAdd(self, area);
    area = NewArea(0);
    high = Vec4(12.0f, -3.0f, -9.12f, 1.0f);
    low = Vec4(-12.0f, -3.0f, -9.12f, 1.0f);
    AreaSetup(area, high, low);
    self->areas.push_back(area);
    CourtAdd(self, area);
    for (int i = 0; i < self->records.size; i++) {
        PropObj *prop = NewProp(self->records, i);
        PropRecord *r = &self->records[i];
        PropSetup(prop, r->unk4, r->unk8, r->unkc, r->unk10, r->unk14, r->unk18, r->unk1c);
        if (self->records[i].flagged)
            prop->SetFlags();
        self->props.push_back(prop);
        CourtAdd(self, prop);
    }
    places.Destroy();
}
