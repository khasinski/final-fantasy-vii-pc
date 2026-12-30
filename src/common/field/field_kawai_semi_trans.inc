// The KAWAI operation that switches the transparency of a model, for FIELD and CHOCOBO.
// The caller declares the function, in FIELD as static.

#define SET_PACKET_MODE(kind)                                                                                          \
    count = part->poly##kind##Count;                                                                                   \
    for (k = 0; k < count; packets += sizeof(POLY_##kind), k++) {                                                      \
        setSemiTrans(packets, enabled);                                                                                \
        setShadeTex(packets, enabled);                                                                                 \
    }

// Makes the packets of a model semi-transparent, with textures that ignore the light, or normal when params[0] is 0.
// Both buffers are changed, in the order in which KawaiCreatePartPackets lays out the primitives.
s32 KawaiSetModelTransparency(FieldModel* model, u8* params) {
    FieldModelPart* parts;
    FieldModelPart* part;
    u8* packets;
    u32 i, j, k;
    u32 count, enabled;

    parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
    enabled = params[0];
    for (i = 0; i < model->partCount; i++) {
        part = &parts[i];
        for (j = 0; j < 2; j++) {
            packets = PART_PACKETS(part);
            if (j) {
                packets += PART_PACKET_SIZE(part);
            }
            SET_PACKET_MODE(GT4)
            SET_PACKET_MODE(GT3)
            SET_PACKET_MODE(FT4)
            SET_PACKET_MODE(FT3)
            SET_PACKET_MODE(F3)
            SET_PACKET_MODE(F4)
            SET_PACKET_MODE(G3)
            SET_PACKET_MODE(G4)
        }
    }
    return 1;
}
#undef SET_PACKET_MODE
