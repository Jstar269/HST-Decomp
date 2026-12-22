/* HSTMATCH module=EBOOT.BIN start=0x0004d7dc end=0x0004e780 symbol=FUN_0004d7dc lang=c++ */

#pragma inline_depth(8)

struct SweepVector {
    float x, y, z, w;
    SweepVector() {}
    SweepVector(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    SweepVector(const SweepVector &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
    SweepVector &operator=(const SweepVector &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
    }
} __attribute__((aligned(16)));

struct SweptSphere {
    SweepVector origin;
    SweepVector velocity;
};

struct TriangleContact {
    SweepVector center;
    SweepVector point;
    SweepVector normal;
    float time;
    float separation;
};

extern "C" void FUN_00022418(SweepVector *, const SweepVector *, const SweepVector *);
extern "C" void FUN_00022434(SweepVector *, const SweepVector *, const SweepVector *);
extern "C" SweepVector FUN_00022498(const SweepVector &, float);
extern "C" float FUN_000224d8(const SweepVector &, const SweepVector &);
extern "C" SweepVector FUN_000224f8(const SweepVector &, const SweepVector &);
extern "C" void FUN_00022518(SweepVector *, const SweepVector *);
extern "C" void FUN_0002246c(float, SweepVector *, const SweepVector *, const SweepVector *);
extern "C" float FUN_00022e44(float);
extern "C" float sqrtf(float);

static inline SweepVector add(const SweepVector &left, const SweepVector &right)
{
    SweepVector result;
    FUN_00022418(&result, &left, &right);
    return result;
}

static inline SweepVector subtract(const SweepVector &left, const SweepVector &right)
{
    SweepVector result;
    FUN_00022434(&result, &left, &right);
    return result;
}

static inline SweepVector advance(SweepVector center, const SweepVector &displacement)
{
    FUN_00022418(&center, &center, &displacement);
    center.w = 1.0f;
    return center;
}

static inline void normalize(SweepVector &v)
{
    FUN_00022518(&v, &v);
    v.w = 0.0f;
}

static inline float projectedDistance(const SweepVector &axis,
                                      const SweepVector &point, const SweepVector &origin)
{
    SweepVector difference;
    difference = subtract(point, origin);
    return FUN_000224d8(axis, difference);
}

static inline SweepVector sphereCenter(const SweptSphere &sphere, float t)
{
    SweepVector displacement;
    displacement = FUN_00022498(sphere.velocity, t);
    SweepVector center;
    center = add(sphere.origin, displacement);
    center.w = 1.0f;
    return center;
}

static inline SweepVector faceNormal(const SweepVector *v)
{
    return FUN_000224f8(subtract(v[1], v[0]), subtract(v[2], v[1]));
}

static inline bool insideFace(const SweepVector *vertices, const SweepVector &center,
                              const SweepVector &normal)
{
    const SweepVector *previous = vertices + 2;
    for (int left = 3; left != 0; --left) {
        const SweepVector edge = subtract(*vertices, *previous);
        const SweepVector outward = FUN_000224f8(normal, edge);
        if (projectedDistance(outward, *previous, center) < -0.0005f)
            return false;
        previous = vertices++;
    }
    return true;
}

extern "C" int FUN_0004d7dc(const SweepVector *vertices, TriangleContact *contact,
                             const SweptSphere *sphere)
{
    int found;
    SweepVector normal;
    normal = faceNormal(vertices);
    normalize(normal);
    float radius = sphere->origin.w;
    float expanded = radius * 1.005f;
    SweepVector end;
    end = advance(sphere->origin, sphere->velocity);
    float farPlane = projectedDistance(normal, end, vertices[0]);
    if (farPlane > expanded)
        return 0;
    const SweepVector start(sphere->origin.x, sphere->origin.y, sphere->origin.z, 1.0f);
    float nearPlane = projectedDistance(normal, start, vertices[0]);
    if (nearPlane < -expanded)
        return 0;
    if (farPlane - nearPlane > 0.005f * radius)
        return 0;
    if (radius < farPlane && radius < nearPlane)
        return 0;
    float negativeRadius = -radius;
    if (negativeRadius > farPlane && negativeRadius > nearPlane)
        return 0;

    if (nearPlane >= 0.98f * radius) {
        float time;
        if (radius < nearPlane) {
            time = (radius - nearPlane) / (farPlane - nearPlane);
            if (time <= 0.0f)
                time = 0.0f;
            else if (time > 1.0f)
                time = 1.0f;
        } else {
            time = -1.0f;
        }
        if (time < contact->time) {
            SweepVector center;
            if (time > 0.0f) {
                center = sphereCenter(*sphere, time);
            } else if (time < 0.0f) {
                const SweepVector shift = FUN_00022498(normal, radius - nearPlane);
                center = add(start, shift);
            } else {
                center = start;
            }
            const SweepVector inward(-normal.x, -normal.y, -normal.z, -normal.w);
            if (insideFace(vertices, center, inward)) {
                if (time < 0.0f || nearPlane < expanded) {
                    contact->separation = -(expanded - nearPlane) / radius;
                    contact->time = 0.0f;
                } else {
                    contact->time = time;
                }
                contact->normal = normal;
                center.w = 1.0f;
                contact->center = center;
                const SweepVector shift = FUN_00022498(contact->normal, radius);
                contact->point = subtract(center, shift);
                contact->point.w = 1.0f;
                return 1;
            }
        }
    }

    SweepVector velocity = sphere->velocity;
    found = 0;
    const SweepVector *corners[4] = {};
    corners[1] = vertices + 1;
    corners[2] = vertices + 2;
    float radiusSquared = radius * radius;
    corners[0] = vertices;
    corners[3] = vertices;
    float nudge = 0.005f * radius;
    const SweepVector *const *corner = corners;
    for (int index = 0; index < 3; ++index, ++corner) {
        SweepVector edge;
        edge = subtract(*corner[1], *corner[0]);
        SweepVector crossAxis = FUN_000224f8(velocity, edge);
        normalize(crossAxis);
        float lateral = projectedDistance(crossAxis, start, *corner[0]);
        if (!(negativeRadius <= lateral && lateral <= radius))
            continue;
        float radial = sqrtf(radiusSquared - lateral * lateral);
        SweepVector edgeNormal = FUN_000224f8(crossAxis, edge);
        normalize(edgeNormal);
        float exit = projectedDistance(edgeNormal, end, *corner[0]);
        if (!(exit <= radial))
            continue;
        float entry = projectedDistance(edgeNormal, start, *corner[0]);
        if (!(radial * 0.98f <= entry))
            continue;
        float time;
        if (exit == entry || (time = (radial - entry) / (exit - entry)) > 1.0f)
            time = 1.0f;
        if (!(time < contact->time))
            continue;

        const SweepVector radialOffset = FUN_00022498(edgeNormal, radial);
        const SweepVector lateralOffset = FUN_00022498(crossAxis, lateral);
        SweepVector contactNormal;
        contactNormal = add(lateralOffset, radialOffset);
        normalize(contactNormal);
        SweepVector center;
        if (time <= 0.0f) {
            const SweepVector shift = FUN_00022498(contactNormal, nudge);
            center = add(start, shift);
        } else {
            center = sphereCenter(*sphere, time);
        }
        if (!(0.0f <= projectedDistance(edge, center, *corner[0])))
            continue;
        if (!(projectedDistance(edge, center, *corner[1]) <= 0.0f))
            continue;
        found = 1;
        if (time <= 0.0f) {
            time = 0.0f;
            contact->separation = -0.005f;
        }
        contact->time = time;
        contact->normal = contactNormal;
        center.w = 1.0f;
        contact->center = center;
        SweepVector tangent;
        FUN_00022518(&tangent, &edge);
        tangent.w = 0.0f;
        float length = projectedDistance(tangent, *corner[1], *corner[0]);
        float along = projectedDistance(tangent, center, *corner[0]);
        FUN_0002246c(along / length, &contact->point, corner[0], corner[1]);
        contact->point.w = 1.0f;
    }
    if (found)
        return 1;

    normalize(velocity);
    float minDistance = radiusSquared * 0.96040004f;
    for (int i = 0; i < 3; ++i, ++vertices) {
        float exit = projectedDistance(velocity, end, *vertices);
        if (!(negativeRadius <= exit))
            continue;
        float entry = projectedDistance(velocity, start, *vertices);
        if (!(entry <= 0.0f))
            continue;
        SweepVector fromVertex;
        fromVertex = subtract(start, *vertices);
        fromVertex.w = 0.0f;
        if (!(minDistance <= FUN_000224d8(fromVertex, fromVertex)))
            continue;
        float maxOffset = radius;
        if (exit < 0.0f)
            maxOffset = sqrtf(radiusSquared - exit * exit);
        SweepVector perpendicular;
        perpendicular = subtract(*vertices, start);
        const SweepVector shift = FUN_00022498(velocity, FUN_000224d8(perpendicular, velocity));
        FUN_00022434(&perpendicular, &perpendicular, &shift);
        perpendicular.w = 0.0f;
        float offset = FUN_00022e44(FUN_000224d8(perpendicular, perpendicular));
        if (!(offset <= maxOffset))
            continue;
        float time;
        if (exit == entry ||
            (time = (-sqrtf(radiusSquared - offset * offset) - entry) / (exit - entry)) > 1.0f)
            time = 1.0f;
        if (!(time < contact->time))
            continue;
        contact->point = *vertices;
        contact->point.w = 1.0f;
        found = 1;
        contact->center = sphereCenter(*sphere, time);
        contact->normal = subtract(contact->center, contact->point);
        normalize(contact->normal);
        contact->normal.w = 0.0f;
        if (time <= 0.0f) {
            const SweepVector shift = FUN_00022498(contact->normal, nudge);
            contact->center = add(start, shift);
            contact->center.w = 1.0f;
            contact->separation = -0.005f;
            time = 0.0f;
        }
        contact->time = time;
    }
    return found;
}
// Independent reconstruction from the retail disassembly. The face, edge, and
// vertex paths compile, but stack offsets, float registers, and branch layout
// remain different. Initializing the shared result immediately kept an extra
// saved register. The advance helper and moving the float declarations did
// not reduce the differing-word count.
// near miss from lane sol62-med-20261208 (unreviewed)
