/* HSTMATCH module=EBOOT.BIN start=0x0005cc18 end=0x0005ccac symbol=FUN_0005cc18 lang=c99 */
struct Quad0005cc18 { float x, y, z, w; };
struct Item0005cc18 { struct Quad0005cc18 head; struct Quad0005cc18 tail; };
struct Obj0005cc18 { char unk_00[0x10]; unsigned int count; char unk_14[0x6c]; struct Item0005cc18 items[1]; };
void FUN_0005cc18(struct Obj0005cc18 *obj, unsigned int idx, float *out, float *out2)
{
    if (out != 0) {
        struct Item0005cc18 *it = &obj->items[idx];
        float n3;
        out[0] = it->tail.x;
        out[1] = it->tail.y;
        out[2] = it->tail.z;
        out[3] = it->tail.w;
        n3 = -out[3];
        out[0] = -out[0];
        out[2] = -out[2];
        out[1] = -out[1];
        out[3] = n3;
    }
    if (out2 != 0) {
        struct Item0005cc18 *nx = &obj->items[idx + 1];
        out2[0] = nx->head.x;
        out2[1] = nx->head.y;
        out2[2] = nx->head.z;
        out2[3] = nx->head.w;
    }
}
// hstmatch: MISMATCH 38/37 words, 25 differ, first at +0xc: addu operand order (retail addu v1,v1,a0; ours addu v1,a0,v1).
// Layout: item stride 0x20 = head quad (+0) and tail quad (+0x10); out gets items[idx].tail negated in the order 0,2,1 with
// element 3 negated from the register (neg.s $f3,$f0), out2 gets items[idx+1].head. Byte-offset spellings gave 29.
// Ruled out: block-local item pointer (39), byte offsets (29). Compiles used: 7.
// near miss from lane pilot-hst8-haiku (unreviewed)
