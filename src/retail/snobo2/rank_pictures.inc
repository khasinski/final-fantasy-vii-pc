#define UV(u, v) (((v) << 8) | (u))
#define UV_CLUT(u, v, clut) (((clut) << 16) | UV(u, v))

// By the rank from SnowGetRank: those of a trial from the best one, then those for the points of a run.
// In the Japanese releases the last one of a trial is also the worst one of a run.
#define PICTURE(x, y, u, v, clut, w, h, page) \
    {SNOW_PAIR(x, y), UV_CLUT(u, v, clut), SNOW_PAIR(w, h), 0xE1000400 | (page)}
SnowPicture g_SnowRankPictures[] = {
#ifdef SNOW_JAPAN
    PICTURE(-136, 32, 0, 0, 0x7A00, 64, 64, 0x1A),
    PICTURE(-136, 32, 64, 0, 0x7A00, 64, 64, 0x1A),
    PICTURE(-136, 32, 128, 0, 0x7A00, 64, 64, 0x1A),
    PICTURE(-136, 32, 0, 128, 0x7A00, 64, 64, 0x1A),
    PICTURE(-136, 32, 64, 128, 0x7A00, 64, 64, 0x1A),
    PICTURE(-136, 32, 128, 64, 0x7A00, 64, 64, 0x1A),
    PICTURE(-136, 32, 128, 128, 0x7A00, 64, 64, 0x1A),
    PICTURE(-136, 32, 0, 64, 0x7A00, 64, 64, 0x1A),
    PICTURE(-136, 32, 64, 64, 0x7A00, 64, 64, 0x1A),
    PICTURE(-154, 14, 80, 0, 0x7A00, 100, 100, 0x1B),
    PICTURE(-144, 24, 0, 0, 0x7A00, 80, 80, 0x1B),
    PICTURE(-134, 34, 192, 0, 0x7A00, 60, 60, 0x1A),
    PICTURE(-144, 24, 0, 80, 0x7A00, 80, 80, 0x1B),
#else
    PICTURE(-148, 40, 96, 144, 0x7A00, 96, 48, 0x1A),
    PICTURE(-148, 40, 96, 96, 0x7A00, 96, 48, 0x1A),
    PICTURE(-148, 40, 96, 48, 0x7A00, 96, 48, 0x1A),
    PICTURE(-148, 40, 96, 0, 0x7A00, 96, 48, 0x1A),
    PICTURE(-148, 40, 0, 144, 0x7A00, 96, 48, 0x1A),
    PICTURE(-148, 40, 0, 96, 0x7A00, 96, 48, 0x1A),
    PICTURE(-148, 40, 0, 48, 0x7A00, 96, 48, 0x1A),
    PICTURE(-148, 40, 0, 0, 0x7A00, 96, 48, 0x1A),
    PICTURE(-159, 16, 92, 0, 0x7A01, 118, 97, 0x1B),
    PICTURE(-146, 28, 0, 0, 0x7A01, 92, 72, 0x1B),
    PICTURE(-144, 28, 0, 72, 0x7A01, 88, 73, 0x1B),
    PICTURE(-144, 28, 92, 97, 0x7A01, 88, 72, 0x1B),
#endif
};
