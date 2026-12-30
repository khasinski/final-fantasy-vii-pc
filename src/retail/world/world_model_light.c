//! PSYQ=3.3 CC1=2.6.3
// The model engine of the field.
#define KAWAI_PART KAWAI_PART_MODEL
#include "world_model.h"
#include "world_model_part.h"
#include "../../common/field/field_kawai_char_model.c"

#define SET_TRANSPARENCY(number, type)                                                                                 \
    count = number;                                                                                                    \
    for (j = 0; j < count; j++, packet += sizeof(type)) {                                                              \
        setSemiTrans(packet, on);                                                                                      \
        setShadeTex(packet, on);                                                                                       \
    }

void WorldUpdatePartTransparency(FieldModelPart* part, s32 on) {
    u8* packet;
    u32 count;
    u32 i;
    u32 j;

    for (i = 0; i < 2; i++) {
        packet = PART_PACKETS(part);
        if (i) {
            packet += PART_PACKET_SIZE(part);
        }
        SET_TRANSPARENCY(part->polyGT4Count, POLY_GT4);
        SET_TRANSPARENCY(part->polyGT3Count, POLY_GT3);
        SET_TRANSPARENCY(part->polyFT4Count, POLY_FT4);
        SET_TRANSPARENCY(part->polyFT3Count, POLY_FT3);
        SET_TRANSPARENCY(part->polyF3Count, POLY_F3);
        SET_TRANSPARENCY(part->polyF4Count, POLY_F4);
        SET_TRANSPARENCY(part->polyG3Count, POLY_G3);
        SET_TRANSPARENCY(part->polyG4Count, POLY_G4);
    }
}
