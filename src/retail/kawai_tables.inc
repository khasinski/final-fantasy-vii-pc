// CHOCOBO, HIGHWAY and WORLD carry the same angle and lighting tables as the
// field renderer, down to the pointer to face texture data.
typedef struct {
    s16 sinCos[256][2];
    SVECTOR normals[240];
    void* faceTextures;
} KawaiTables;

KawaiTables KAWAI_TABLES = {
    {
#include "../common/field/field_kawai_sin_cos.inc"
    },
    {
#include "../common/field/field_kawai_normals.inc"
    },
    FACE_TEXTURE_DATA, // where FIELD loads the texture data of the faces, not used by these modules
};
