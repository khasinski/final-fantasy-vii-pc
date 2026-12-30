#ifndef HOST_SDK_H
#define HOST_SDK_H

// The tag at the start of a packet that is initialized in the source: no next packet, and the length in words.
#define PACKET_TAG(words) 0, (words)
// Word `n` of a packet of the PS1, counted from the tag, which is word 0.
#define PACKET_WORD(packet, n) (((u32*)((u8*)(packet) + sizeof(OT_TYPE)))[(n) - 1])

// Library functions of the game that PsyZ does not have or declares in another way. See src/host/sdk.c.

#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include <libcd.h>
#include <libpress.h>

// The u_long of PsyZ is as wide as a pointer, a word of the game is a u32. Pictures and sectors are words.
#define LoadImage(rect, p) LoadImage(rect, (u_long*)(p))
#define StoreImage(rect, p) StoreImage(rect, (u_long*)(p))
#define OpenTIM(p) OpenTIM((u_long*)(p))
#define LoadClut(p, x, y) LoadClut((u_long*)(p), x, y)
#define LoadClut2(p, x, y) LoadClut2((u_long*)(p), x, y)
#define LoadTPage(p, tp, abr, x, y, w, h) LoadTPage((u_long*)(p), tp, abr, x, y, w, h)
#define BreakDraw() ((OT_TYPE*)BreakDraw())
#define ContinueDraw(ot, rest) ContinueDraw((u_long*)(ot), (u_long*)(rest))
#define CdRead(sectors, buf, mode) CdRead(sectors, (u_long*)(buf), mode)

// Gives the squared length, which many effects need. PsyZ declares it without a result.
s32 HostVectorNormal(VECTOR* v0, VECTOR* v1);
#define VectorNormal HostVectorNormal

VECTOR* ApplyMatrixLV(MATRIX* m, VECTOR* v0, VECTOR* v1);
SVECTOR* ApplyMatrixSV(MATRIX* m, SVECTOR* v0, SVECTOR* v1);
MATRIX* MulMatrix2(MATRIX* m0, MATRIX* m1); // the result goes to m1
void DpqColor(CVECTOR* v0, s32 p, CVECTOR* v1);
void DpqColor3(CVECTOR* v0, CVECTOR* v1, CVECTOR* v2, s32 p, CVECTOR* v3, CVECTOR* v4, CVECTOR* v5);
void LoadAverageShort12(SVECTOR* v0, SVECTOR* v1, s32 p0, s32 p1, SVECTOR* v2);
void gteMIMefunc(SVECTOR* otp, SVECTOR* dfp, s32 n, s32 p); // otp += dfp * p

// PsyZ declares these two with other parameters.
#define ReadTMD HostReadTMD
#define OpenTMD HostOpenTMD

// Triangle or quad of a TMD model, as ReadTMD returns it.
typedef struct {
    u32 id;
    u8 r0, g0, b0, p0;
    u8 r1, g1, b1, p1;
    u8 r2, g2, b2, p2;
    u8 r3, g3, b3, p3;
    u16 tpage, clut;
    u8 u0, v0, u1, v1;
    u8 u2, v2, u3, v3;
    SVECTOR x0, x1, x2, x3; // vertices
    SVECTOR n0, n1, n2, n3; // normals
    SVECTOR* v_ofs;
    SVECTOR* n_ofs;
    u16 vert0, vert1;
    u16 vert2, vert3;
    u16 norm0, norm1;
    u16 norm2, norm3;
} TMD_PRIM;

int HostOpenTMD(u32* tmd, int obj_no);
TMD_PRIM* ReadTMD(TMD_PRIM* tmdprim);

void StRingStatus(s16* free, s16* filled);
void StCdInterrupt(void);
extern s32 StCdIntrFlag; // a sector came in while MDEC was sending a slice

// Movies: the sectors of the disc come from src/host/stream.c. The data is in words.
#define StSetRing(ring, sectors) HostStSetRing(ring, sectors)
#define StUnSetRing HostStUnSetRing
#define StSetStream HostStSetStream
#define StSetMask HostStSetMask
#define StGetBackloc HostStGetBackloc
#define CdRead2 HostCdRead2
#define StGetNext(data, header) HostStGetNext(data, (void**)(header))
#define StFreeRing(data) HostStFreeRing(data)
s32 HostStGetNext(u32** data, void** header);
s32 HostStFreeRing(u32* data);
void HostStSetRing(u32* ring, u32 sectors);
void HostStUnSetRing(void);
void HostStSetStream(u32 rgb24, u32 start, u32 end, void (*first)(), void (*second)());
void HostStSetMask(u32 mask, u32 start, u32 end);
s32 HostStGetBackloc(CdlLOC* loc);
s32 HostCdRead2(s32 mode);
s32 HostDecDCTvlc(const void* picture, u32* output);
#define DecDCTvlc(bs, buf) HostDecDCTvlc(bs, (u32*)(buf))
#define DecDCTin(buf, mode) DecDCTin((u_long*)(buf), mode)
#define DecDCTout(buf, words) DecDCTout((u_long*)(buf), words)

int CdDiskReady(int mode);
int CdGetDiskType(void);

// The result of BreakDraw while the GPU is in the middle of a packet.
#define BREAK_DRAW_BUSY ((OT_TYPE*)-1)

// What the original had in the 24 address bits of an ordering table entry: the packet that was added last.
#define OT_LAST_PACKET(entry) ((OT_TYPE*)nextPrim(&(entry)))

// Which field of the interlaced picture is on the screen. It changes with every VSync.
#define GetODE HostGetODE
s32 HostGetODE(void);

#endif
