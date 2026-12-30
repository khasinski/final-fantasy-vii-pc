#ifndef WORLD_MATH_H
#define WORLD_MATH_H

#include "world_private.h"

#define NUM_ARC_TANGENTS 512 // for the ratios from 0 to 2, in steps of 1 / 256
extern u16 g_WorldArcTangents[NUM_ARC_TANGENTS];

#define NUM_RANDOM 521

s32 g_WorldRandomIndex;
u8 g_WorldRandom[NUM_RANDOM];

void WorldRandomInit(s32 seed);
s32 WorldRandom(void);
s32 WorldGetDistanceBetweenPoints(VECTOR* a, VECTOR* b);
void WorldRotateVectorByYAngle(SVECTOR* vector, s16 angle);
s16 WorldGetRotFromVector(s32 x, s32 z);
s16 WorldGetRotBetweenPoints(VECTOR* from, VECTOR* to);

#endif
