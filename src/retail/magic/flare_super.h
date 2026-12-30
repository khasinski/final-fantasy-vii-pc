#ifndef RETAIL_MAGIC_FLARE_SUPER_H
#define RETAIL_MAGIC_FLARE_SUPER_H

#define FLARE_FADE_FRAME 22
#include "flare_spell.h"

ColorFade g_MagicVeil; // color.cd: whether it is drawn

void MagicDrawFlareDisc(void);
void MagicUpdateVeil(void);
void MagicDrawVeil(u8 r, u8 g, u8 b);
void MagicBeginSuperFlare(void);

#endif
