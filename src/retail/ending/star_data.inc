#define NUM_STARS 256
// The colour of a star that is near; the farther, the darker
#define STAR_R 0xA0
#define STAR_G 0xDC
#define STAR_B 0xFA
#define STAR_OT_SIZE 256 // the 16 bit screen z / 256

static SVECTOR s_EndingStarVerts[] = {{0, 0, 0, 0}, {0, 0, -512, 0}, {0, 0, 0, 0}};
static u32 s_EndingStarBuf = 0;
// Moved with the pad. Nothing reads them.
static u32 s_EndingCameraZ = 1024;
static s32 s_EndingCameraX = -1536;
static u32 s_EndingCameraY = 1536;

static EndingBody g_EndingCamera;
static EndingBody g_EndingStars[NUM_STARS];
static LINE_G2 g_EndingStarLines[2][NUM_STARS];
static VECTOR g_EndingCamUp;
static SVECTOR g_EndingCamTarget;
static OT_TYPE g_EndingStarOT[2][STAR_OT_SIZE];

static void EndingObjInit(EndingObj* parent, EndingObj* child);
static s32 EndingObjUpdateMatrixYXZ(EndingObj* obj);
static void EndingLookAt(MATRIX* m, SVECTOR* eye, SVECTOR* target, VECTOR* up);
