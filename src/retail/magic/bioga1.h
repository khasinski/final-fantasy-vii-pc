#ifndef MAGIC_BIOGA1_H
#define MAGIC_BIOGA1_H

#include "biora.h" // the lists of the blobs

// A sphere of poison boils around the target, among four blobs that sway, while slime rises from the ground.

#define SPHERE_VERTEX_COUNT 326
#define SHADE_COUNT 15

void MagicDrawBlob(void);
void MagicDrawSphere(void);
void MagicSpawnPoison(s32 target, s32 caster);

#endif
