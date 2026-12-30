#ifndef RETAIL_SNOW2_RACERS_H
#define RETAIL_SNOW2_RACERS_H

#include "sections.h"
#include "../snobo/draw.h"

// The racer and his board or sleigh each have a callback in the prop list.
void SnowSnowboarderAcross(SnowProp* prop);
void SnowSnowboarderTumble(SnowProp* prop);
void SnowRacerLeave(SnowProp* prop);
void SnowSnowboarderRace(SnowProp* prop);
void SnowSnowboarderSlip(SnowProp* prop);
void SnowSleigherAcross(SnowProp* prop);
void SnowSleigherCrash(SnowProp* prop);
void SnowSleigherRace(SnowProp* prop);
void SnowSleigherSlip(SnowProp* prop);
void SnowLostBoardFall(SnowProp* prop);
void SnowSnowboarderAcrossWait(SnowProp* prop);
void SnowStuckSnowboarder(SnowProp* prop);
void SnowSnowboarderWait(SnowProp* prop);
void SnowSleigherAcrossWait(SnowProp* prop);
void SnowLostSleighFall(SnowProp* prop);
void SnowSleigherWait(SnowProp* prop);
void SnowSleigherTumble(SnowProp* prop);

// An igloo releases a racer or an ambusher and the objects he carries.
void SnowAmbusherMark(SnowProp* prop);
void SnowAmbusherAim(SnowProp* prop);
void SnowAmbusherStand(SnowProp* prop);
void SnowAmbusherLeave(SnowProp* prop);
void SnowAmbusherTable(SnowProp* prop);
void SnowAmbusherCup(SnowProp* prop);
void SnowHiddenRacerRun(SnowProp* prop, SnowDrawWork* work);
void SnowHiddenRacerFly(SnowProp* prop);

#endif
