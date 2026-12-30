// The KAWAI operation that adds a colour to a model, for FIELD and the KAWAI renderer of CHOCOBO, HIGHWAY and WORLD.
// The caller declares the functions, in FIELD the one for a part as static.

// The packet is in an ordering table. Those that are not drawn keep only their length in the top byte of the tag.
#define IS_PACKET_LINKED(packet) (*(u32*)(packet) << 8)

// Adds a colour to the own colours of the model.
s32 KawaiAddColorToModel(FieldModel* model, u8* params) {
    FieldModelPart* parts;
    u32 i, count;
    s16 r, g, b;

    count = model->partCount;
    parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
    r = KAWAI_READ_S16(params, 0);
    g = KAWAI_READ_S16(params, 2);
    b = KAWAI_READ_S16(params, 4);
    KAWAI_PART_FLAGS = params[6];
    for (i = 0; i < count; i++) {
        KawaiAddColorToPart(&parts[i], r, g, b);
    }
    return 1;
}

// Colour of one vertex: MAC = the offsets, IR = the colour of the model, the sum goes into the colour FIFO.
#define ADD_COLOR(color)                                                                                               \
    gte_LoadMAC(rOffset, gOffset, bOffset);                                                                            \
    gte_ldcv(color);                                                                                                   \
    gte_gpl0()

// A packet with one, three or four colours. Its code shares a word with the first colour.
#define ADD_TO_FLAT(packet, polygon)                                                                                   \
    code = getcode(packet);                                                                                            \
    ADD_COLOR(&(polygon)->color);                                                                                      \
    gte_strgb(&(packet)->r0);                                                                                          \
    setcode(packet, code)
#define ADD_THREE_COLORS(packet, polygon)                                                                              \
    ADD_COLOR(&(polygon)->colors[0]);                                                                                  \
    ADD_COLOR(&(polygon)->colors[1]);                                                                                  \
    ADD_COLOR(&(polygon)->colors[2]);                                                                                  \
    gte_stRGB0(&(packet)->r0);                                                                                         \
    gte_stRGB1(&(packet)->r1);                                                                                         \
    gte_strgb(&(packet)->r2)
#define ADD_TO_TRIANGLE(packet, polygon)                                                                               \
    code = getcode(packet);                                                                                            \
    ADD_THREE_COLORS(packet, polygon);                                                                                 \
    setcode(packet, code)
#define ADD_TO_QUAD(packet, polygon)                                                                                   \
    code = getcode(packet);                                                                                            \
    ADD_THREE_COLORS(packet, polygon);                                                                                 \
    ADD_COLOR(&(polygon)->colors[3]);                                                                                  \
    gte_strgb(&(packet)->r3);                                                                                          \
    setcode(packet, code)

// All packets of one kind. Without KAWAI_COLOR_ALL only those that are linked into an ordering table.
#define ADD_TO_PACKETS(count, Packet, Polygon, ADD)                                                                    \
    n = count;                                                                                                         \
    for (i = 0; i < n; i++, packets += sizeof(Packet), polygons += sizeof(Polygon)) {                                  \
        ADD((Packet*)packets, (Polygon*)polygons);                                                                     \
    }
#define ADD_TO_LINKED_PACKETS(count, Packet, Polygon, ADD)                                                             \
    n = count;                                                                                                         \
    for (i = 0; i < n; i++, packets += sizeof(Packet), polygons += sizeof(Polygon)) {                                  \
        if (IS_PACKET_LINKED(packets)) {                                                                               \
            ADD((Packet*)packets, (Polygon*)polygons);                                                                 \
        }                                                                                                              \
    }

// The part has a byte with the number of polygons for each kind. They are read four at a time.
#define ADD_TO_ALL_KINDS(PACKETS)                                                                                      \
    counts = *(u32*)&part->polyGT4Count;                                                                               \
    PACKETS(counts & 0xFF, POLY_GT4, FieldModelPolyGT4, ADD_TO_QUAD);                                                  \
    PACKETS((counts & 0xFF00) >> 8, POLY_GT3, FieldModelPolyGT3, ADD_TO_TRIANGLE);                                     \
    PACKETS((counts >> 16) & 0xFF, POLY_FT4, FieldModelPolyFT4, ADD_TO_FLAT);                                          \
    PACKETS(counts >> 24, POLY_FT3, FieldModelPolyFT3, ADD_TO_FLAT);                                                   \
    counts = *(u32*)&part->polyF3Count;                                                                                \
    PACKETS(counts & 0xFF, POLY_F3, FieldModelPolyF3, ADD_TO_FLAT);                                                    \
    PACKETS((counts & 0xFF00) >> 8, POLY_F4, FieldModelPolyF4, ADD_TO_FLAT);                                           \
    PACKETS((counts >> 16) & 0xFF, POLY_G3, FieldModelPolyG3, ADD_TO_TRIANGLE);                                        \
    PACKETS(counts >> 24, POLY_G4, FieldModelPolyG4, ADD_TO_QUAD)

void KawaiAddColorToPart(FieldModelPart* part, s16 r, s16 g, s16 b) {
    u8* packets;
    u8* polygons;
    u32 counts;
    u32 n;
    u32 i;
    u8 code;
    s32 rOffset;
    s32 gOffset;
    s32 bOffset;

    packets = PART_PACKETS(part);
    polygons = PART_DATA(part) + part->polygonsOffset;
    if (g_KawaiBufferIndex[0]) {
        packets += PART_PACKET_SIZE(part);
    }
    gte_lddp(16);
    rOffset = r << 4;
    gOffset = g << 4;
    bOffset = b << 4;
    if (KAWAI_PART_FLAGS & KAWAI_COLOR_ALL) {
        ADD_TO_ALL_KINDS(ADD_TO_PACKETS);
    } else {
        ADD_TO_ALL_KINDS(ADD_TO_LINKED_PACKETS);
    }
}
