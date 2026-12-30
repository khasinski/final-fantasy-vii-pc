// Model renderer of the engine: field models with their bones. WORLD, CHOCOBO and HIGHWAY contain the same code.
// The original is handwritten assembly. The file that includes this one defines:
//   KAWAI_SIN_COS       s16 [256][2], sine and cosine of each angle
//   KAWAI_BUFFER_INDEX  0 or 1, the set of packets to use
//   KAWAI_DRAW_OT       the ordering table
//
// Scratchpad:
//   0x000  flags of KawaiBuildBoneMatrices: KAWAI_MOVE_BONES, KAWAI_PLACE_MODEL
//   0x000  KawaiDrawModel: product of the model and the bone matrix
//   0x008  KawaiDrawPart: screen position and depth of each vertex
//   0x020  KawaiBuildBoneMatrices: matrix of the model, followed by one matrix per bone

#include <host/enhancements.h>

typedef struct {
    u32 xy;
    s32 z;
} KawaiVertex;

#define KAWAI_VERTICES ((KawaiVertex*)PSX_SCRATCHPAD(0x008))
#define KAWAI_BONE_MATRICES ((MATRIX*)PSX_SCRATCHPAD(0x020))

void KawaiDrawPart(FieldModelPart* part);

// IR = rotation * v, the result is kept to 16 bits.
static void KawaiRotate(s32 x, s32 y, s32 z, s16* result) {
    Psyz_GteDataWrite(9, x & 0xFFFF);
    Psyz_GteDataWrite(10, y & 0xFFFF);
    Psyz_GteDataWrite(11, z & 0xFFFF);
    gte_rtir();
    result[0] = Psyz_GteDataRead(9);
    result[1] = Psyz_GteDataRead(10);
    result[2] = Psyz_GteDataRead(11);
}

static void KawaiSetColumn(MATRIX* m, s32 column, const s16* values) {
    m->m[0][column] = values[0];
    m->m[1][column] = values[1];
    m->m[2][column] = values[2];
}

// result = rotation * (x, y, z) + translation
static void KawaiTransform(s32 x, s32 y, s32 z, s32* result) {
    Psyz_GteDataWrite(0, (x & 0xFFFF) | (u32)y << 16);
    Psyz_GteDataWrite(1, z);
    gte_rt();
    result[0] = Psyz_GteDataRead(9);
    result[1] = Psyz_GteDataRead(10);
    result[2] = Psyz_GteDataRead(11);
}

// Loads the matrix of each visible part and draws the part.
void KawaiDrawModel(FieldModel* model) {
    MATRIX* matrices = MODEL_MATRICES(model);
    MATRIX* product = PSX_SCRATCHPAD(0);
    FieldModelPart* part;
    s32 partCount = model->partCount;
    s32 i;

    if (!model->visible) {
        return;
    }
    part = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
    for (i = 0; i < partCount; i++, part++) {
        MATRIX* bone;

        if (!part->visible) {
            continue;
        }
        bone = &matrices[part->boneIndex];
        if (model->kawaiType != KAWAI_NONE) {
            // The first matrix belongs to the model and the others are relative to it.
            s16 columns[3][3];
            s32 j;

            gte_SetRotMatrix(matrices);
            gte_SetTransMatrix(matrices);
            for (j = 0; j < 3; j++) {
                KawaiRotate(bone->m[0][j], bone->m[1][j], bone->m[2][j], columns[j]);
            }
            KawaiTransform(bone->t[0], bone->t[1], bone->t[2], product->t);
            for (j = 0; j < 3; j++) {
                KawaiSetColumn(product, j, columns[j]);
            }
            bone = product;
        }
        gte_SetRotMatrix(bone);
        gte_SetTransMatrix(bone);
        KawaiDrawPart(part);
    }
}

static inline void KawaiSetPosition(s16* xy, const KawaiVertex* vertex) { GteStoreW(xy, vertex->xy); }

// Area of the triangle on the screen; what is seen from behind is not positive.
static inline s32 KawaiGetArea(const KawaiVertex* v0, const KawaiVertex* v1, const KawaiVertex* v2) {
    Psyz_GteDataWrite(12, v0->xy);
    Psyz_GteDataWrite(13, v1->xy);
    Psyz_GteDataWrite(14, v2->xy);
    gte_nclip();
    return Psyz_GteDataRead(24);
}

static inline s32 KawaiGetDepth(const KawaiVertex* v0, const KawaiVertex* v1, const KawaiVertex* v2) {
    Psyz_GteDataWrite(17, v0->z);
    Psyz_GteDataWrite(18, v1->z);
    Psyz_GteDataWrite(19, v2->z);
    gte_avsz3();
    return Psyz_GteDataRead(7);
}

// The packets were prepared in advance: only the positions are missing. The original cuts the address in the tag of a
// hidden packet; the effects that look for the drawn packets test the length here.
#define KAWAI_DRAW_QUADS(type, count)                                                                                  \
    for (i = 0; i < (count);                                                                                           \
         i++, polygon += sizeof(FieldModelPoly##type), packet += sizeof(POLY_##type), other += sizeof(POLY_##type)) {  \
        POLY_##type* poly = (POLY_##type*)packet;                                                                      \
        KawaiVertex* v0 = &vertices[polygon[0]];                                                                       \
        KawaiVertex* v1 = &vertices[polygon[1]];                                                                       \
        KawaiVertex* v2 = &vertices[polygon[2]];                                                                       \
        KawaiVertex* v3 = &vertices[polygon[3]];                                                                       \
        s32 area = KawaiGetArea(v0, v1, v2);                                                                           \
                                                                                                                       \
        KawaiSetPosition(&poly->x0, v0);                                                                               \
        KawaiSetPosition(&poly->x1, v1);                                                                               \
        KawaiSetPosition(&poly->x2, v2);                                                                               \
        if (area > 0) {                                                                                                \
            KawaiSetPosition(&poly->x3, v3);                                                                           \
            setlen(poly, KAWAI_PACKET_WORDS(POLY_##type));                                                             \
            if (interp) {                                                                                              \
                HostInterpolationRegisterPair(&poly->r0, &((POLY_##type*)other)->r0);                                  \
            }                                                                                                          \
            addPrim(&ot[(v0->z + v1->z + v2->z + v3->z) / 16], poly);                                                  \
        } else {                                                                                                       \
            setlen(poly, 0);                                                                                           \
        }                                                                                                              \
    }

#define KAWAI_DRAW_TRIANGLES(type, count)                                                                              \
    for (i = 0; i < (count);                                                                                           \
         i++, polygon += sizeof(FieldModelPoly##type), packet += sizeof(POLY_##type), other += sizeof(POLY_##type)) {  \
        POLY_##type* poly = (POLY_##type*)packet;                                                                      \
        KawaiVertex* v0 = &vertices[polygon[0]];                                                                       \
        KawaiVertex* v1 = &vertices[polygon[1]];                                                                       \
        KawaiVertex* v2 = &vertices[polygon[2]];                                                                       \
        s32 area = KawaiGetArea(v0, v1, v2);                                                                           \
                                                                                                                       \
        KawaiSetPosition(&poly->x0, v0);                                                                               \
        KawaiSetPosition(&poly->x1, v1);                                                                               \
        KawaiSetPosition(&poly->x2, v2);                                                                               \
        if (area > 0) {                                                                                                \
            setlen(poly, KAWAI_PACKET_WORDS(POLY_##type));                                                             \
            if (interp) {                                                                                              \
                HostInterpolationRegisterPair(&poly->r0, &((POLY_##type*)other)->r0);                                  \
            }                                                                                                          \
            addPrim(&ot[KawaiGetDepth(v0, v1, v2)], poly);                                                             \
        } else {                                                                                                       \
            setlen(poly, 0);                                                                                           \
        }                                                                                                              \
    }
#define KAWAI_PACKET_WORDS(type) PACKET_WORDS(type)

// Projects the vertices of the part, then adds its polygons to the ordering table, one type after the other.
void KawaiDrawPart(FieldModelPart* part) {
    KawaiVertex* vertices = KAWAI_VERTICES;
    OT_TYPE* ot = KAWAI_DRAW_OT;
    SVECTOR* vertex = (SVECTOR*)(PART_DATA(part) + 4);
    u8* polygon;
    u8* packet;
    u8* other;
    s32 interp = HostInterpolationEnabled();
    s32 i;

    for (i = 0; i + 3 <= part->vertexCount; i += 3) {
        gte_ldv3(&vertex[i], &vertex[i + 1], &vertex[i + 2]);
        gte_rtpt();
        GteSwc2(12, &vertices[i].xy);
        GteSwc2(13, &vertices[i + 1].xy);
        GteSwc2(14, &vertices[i + 2].xy);
        GteSwc2(17, &vertices[i].z);
        GteSwc2(18, &vertices[i + 1].z);
        GteSwc2(19, &vertices[i + 2].z);
    }
    for (; i < part->vertexCount; i++) {
        gte_ldv0(&vertex[i]);
        gte_rtps();
        GteSwc2(14, &vertices[i].xy);
        GteSwc2(19, &vertices[i].z);
    }

    polygon = (u8*)&vertex[i];
    packet = PART_PACKETS(part);
    other = packet + PART_PACKET_SIZE(part);
    if (KAWAI_BUFFER_INDEX) {
        u8* tmp = packet;
        packet = other;
        other = tmp;
    }
    KAWAI_DRAW_QUADS(GT4, part->polyGT4Count)
    KAWAI_DRAW_TRIANGLES(GT3, part->polyGT3Count)
    KAWAI_DRAW_QUADS(FT4, part->polyFT4Count)
    KAWAI_DRAW_TRIANGLES(FT3, part->polyFT3Count)
    KAWAI_DRAW_TRIANGLES(F3, part->polyF3Count)
    KAWAI_DRAW_QUADS(F4, part->polyF4Count)
    KAWAI_DRAW_TRIANGLES(G3, part->polyG3Count)
    KAWAI_DRAW_QUADS(G4, part->polyG4Count)
}

// The rotation Ry * Rx * Rz, turned by the rotation in the GTE. With s and c for sine and cosine its columns are
//   0: cz * (cy, 0, -sy) + sz * (sx * sy, cx, sx * cy)
//   1: cz * (sx * sy, cx, sx * cy) - sz * (cy, 0, -sy)
//   2: (cx * sy, -sx, cx * cy)
static void KawaiGetRotation(s32 angleX, s32 angleY, s32 angleZ, s16 columns[3][3]) {
    s32 sx = KAWAI_SIN_COS[angleX][0], cx = KAWAI_SIN_COS[angleX][1];
    s32 sy = KAWAI_SIN_COS[angleY][0], cy = KAWAI_SIN_COS[angleY][1];
    s32 sz = KAWAI_SIN_COS[angleZ][0], cz = KAWAI_SIN_COS[angleZ][1];
    s32 sxsy = (sx * sy) >> 12;
    s32 sxcy = (sx * cy) >> 12;

    KawaiRotate((cx * sy) >> 12, -sx, (cx * cy) >> 12, columns[2]);
    KawaiRotate((sz * sxsy + cz * cy) >> 12, (sz * cx) >> 12, (sz * sxcy - cz * sy) >> 12, columns[0]);
    KawaiRotate((cz * sxsy - sz * cy) >> 12, (cz * cx) >> 12, (cz * sxcy + sz * sy) >> 12, columns[1]);
}

// Builds the bone matrices of one animation frame in the scratchpad and copies those of the bones that carry a part
// to the matrices of the model.
void KawaiBuildBoneMatrices(FieldModel* model, MATRIX* matrix, s32 animationId, s32 frame) {
    s32 flags = *(s32*)PSX_SCRATCHPAD(0);
    MATRIX* root = KAWAI_BONE_MATRICES;
    MATRIX* bones = root + 1; // the parent of the first bone is -1
    MATRIX* partMatrices = MODEL_MATRICES(model);
    FieldModelBone* bone = (FieldModelBone*)MODEL_DATA(model);
    FieldModelAnimation* animation;
    s16 columns[3][3];
    s16* translations;       // the animated ones of this frame
    s16* staticTranslations; // the constant ones
    u8* rotations;
    u8* track; // of the bone: flags, three angles, three translations. A flag makes the value the number of a track
               // with one value per frame.
    s32 frameCount;
    s32 i;
    s32 j;

    if (!model->visible) {
        return;
    }
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    if (flags & KAWAI_PLACE_MODEL) {
        KawaiTransform(model->translationX, model->translationY, model->translationZ, root->t);
        // The models stand upright along Y and the field along Z: Y and Z are swapped against the bones.
        KawaiGetRotation(model->rotationX, model->rotationY, model->rotationZ, columns);
        KawaiSetColumn(root, 0, columns[0]);
        KawaiSetColumn(root, 2, columns[1]);
        {
            s32 sx = KAWAI_SIN_COS[model->rotationX][0], cx = KAWAI_SIN_COS[model->rotationX][1];
            s32 sy = KAWAI_SIN_COS[model->rotationY][0], cy = KAWAI_SIN_COS[model->rotationY][1];

            KawaiRotate((-cx * sy) >> 12, sx, (-cx * cy) >> 12, columns[2]);
        }
        KawaiSetColumn(root, 1, columns[2]);
    } else {
        *root = *matrix;
    }

    // A few scripts ask for one animation more than the model has.
    if (animationId >= model->animationCount) {
        animationId = 0;
        frame = 0;
    }
    animation = (FieldModelAnimation*)(MODEL_DATA(model) + model->animationOffset) + animationId;
    translations = (s16*)(PART_DATA(animation) + animation->translationOffset) + frame;
    staticTranslations = (s16*)(PART_DATA(animation) + animation->staticTranslationsOffset);
    rotations = PART_DATA(animation) + animation->rotationOffset + frame;
    frameCount = (s16)animation->frameCount;
    track = PART_DATA(animation) + 4;

    for (i = 0; i < model->boneCount; i++, bone++, track += 8) {
        MATRIX* m = &bones[i];
        MATRIX* parent = &bones[bone->parentIndex];
        s32 angles[3];
        s32 position[3];

        gte_SetRotMatrix(parent);
        gte_SetTransMatrix(parent);
        for (j = 0; j < 3; j++) {
            angles[j] = track[1 + j];
            if (track[0] & (1 << j)) {
                angles[j] = rotations[frameCount * angles[j]];
            }
        }
        KawaiGetRotation(angles[0], angles[1], angles[2], columns);

        position[0] = 0;
        position[1] = 0;
        position[2] = bone->length;
        if (flags & KAWAI_MOVE_BONES) {
            for (j = 0; j < 3; j++) {
                if (track[0] & (0x10 << j)) {
                    position[j] += translations[frameCount * track[4 + j]];
                } else if (track[4 + j] != 0xFF) {
                    position[j] += staticTranslations[track[4 + j]];
                }
            }
        }
        KawaiTransform(position[0], position[1], position[2], m->t);
        for (j = 0; j < 3; j++) {
            KawaiSetColumn(m, j, columns[j]);
        }
        if (bone->hasPart) {
            partMatrices[i] = *m;
        }
    }
}
