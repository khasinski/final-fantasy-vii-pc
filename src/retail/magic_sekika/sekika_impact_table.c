//! PSYQ=3.3 CC1=2.6.3
// The animations of the spark at the end of a beam, at the start of the overlay.
#include "../magic/sekika.h"

extern SpriteAnim g_SekikaBeamImpactAnim0;
extern SpriteAnim g_SekikaBeamImpactAnim1;

const SpriteAnimPair g_MagicBeamImpactAnims = {{&g_SekikaBeamImpactAnim0, &g_SekikaBeamImpactAnim1}};
