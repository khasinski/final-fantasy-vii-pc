// GTE macros of the SDK in portable C. Translated from the GTE macros of the decompilation.
#ifndef INLINE_C_H
#define INLINE_C_H
#include <host/gte.h>

#undef gte_ReadRotMatrix
#define gte_ReadRotMatrix(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12, t13, t14; t12 = Psyz_GteCtrlRead(0); t13 = Psyz_GteCtrlRead(1); GteStoreW(GTE_AT(gte_r0, 0), t12); GteStoreW(GTE_AT(gte_r0, 4), t13); t12 = Psyz_GteCtrlRead(2); t13 = Psyz_GteCtrlRead(3); t14 = Psyz_GteCtrlRead(4); GteStoreW(GTE_AT(gte_r0, 8), t12); GteStoreW(GTE_AT(gte_r0, 12), t13); GteStoreW(GTE_AT(gte_r0, 16), t14); t12 = Psyz_GteCtrlRead(5); t13 = Psyz_GteCtrlRead(6); t14 = Psyz_GteCtrlRead(7); GteStoreW(GTE_AT(gte_r0, 20), t12); GteStoreW(GTE_AT(gte_r0, 24), t13); GteStoreW(GTE_AT(gte_r0, 28), t14); } while (0)
#undef gte_stsv
#define gte_stsv(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12, t13, t14; t12 = Psyz_GteDataRead(9); t13 = Psyz_GteDataRead(10); t14 = Psyz_GteDataRead(11); GteStoreH(GTE_AT(gte_r0, 0), t12); GteStoreH(GTE_AT(gte_r0, 2), t13); GteStoreH(GTE_AT(gte_r0, 4), t14); } while (0)
#undef gte_ldsvrtrow0
#define gte_ldsvrtrow0(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12, t13; t12 = GteLoadW(GTE_AT(gte_r0, 0)); t13 = GteLoadW(GTE_AT(gte_r0, 4)); Psyz_GteCtrlWrite(0, t12); Psyz_GteCtrlWrite(1, t13); } while (0)
#undef gte_ldtr
#define gte_ldtr(r0, r1, r2) do { u32 gte_r0 = (u32)(r0); u32 gte_r1 = (u32)(r1); u32 gte_r2 = (u32)(r2); Psyz_GteCtrlWrite(5, gte_r0); Psyz_GteCtrlWrite(6, gte_r1); Psyz_GteCtrlWrite(7, gte_r2); } while (0)
#undef gte_ldsvllrow0
#define gte_ldsvllrow0(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12, t13; t12 = GteLoadW(GTE_AT(gte_r0, 0)); t13 = GteLoadW(GTE_AT(gte_r0, 4)); Psyz_GteCtrlWrite(8, t12); Psyz_GteCtrlWrite(9, t13); } while (0)
#undef gte_ldv0
#define gte_ldv0(r0) do { u8* gte_r0 = (u8*)(r0); GteLwc2(0, GTE_AT(gte_r0, 0)); GteLwc2(1, GTE_AT(gte_r0, 4)); } while (0)
#undef gte_ldrgb
#define gte_ldrgb(r0) do { u8* gte_r0 = (u8*)(r0); GteLwc2(6, GTE_AT(gte_r0, 0)); } while (0)
#undef gte_ldcv
#define gte_ldcv(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12, t13, t14; t12 = GteLoadBu(GTE_AT(gte_r0, 0)); t13 = GteLoadBu(GTE_AT(gte_r0, 1)); t14 = GteLoadBu(GTE_AT(gte_r0, 2)); Psyz_GteDataWrite(9, t12); Psyz_GteDataWrite(10, t13); Psyz_GteDataWrite(11, t14); } while (0)
#undef gte_lddp
#define gte_lddp(r0) do { u32 gte_r0 = (u32)(r0); Psyz_GteDataWrite(8, gte_r0); } while (0)
#undef gte_ldsxy3
#define gte_ldsxy3(r0, r1, r2) do { u32 gte_r0 = (u32)(r0); u32 gte_r1 = (u32)(r1); u32 gte_r2 = (u32)(r2); Psyz_GteDataWrite(12, gte_r0); Psyz_GteDataWrite(14, gte_r2); Psyz_GteDataWrite(13, gte_r1); } while (0)
#undef gte_ldsz3
#define gte_ldsz3(r0, r1, r2) do { u32 gte_r0 = (u32)(r0); u32 gte_r1 = (u32)(r1); u32 gte_r2 = (u32)(r2); Psyz_GteDataWrite(17, gte_r0); Psyz_GteDataWrite(18, gte_r1); Psyz_GteDataWrite(19, gte_r2); } while (0)
#undef gte_strgb
#define gte_strgb(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(22, GTE_AT(gte_r0, 0)); } while (0)
#undef gte_ldv3
#define gte_ldv3(r0, r1, r2) do { u8* gte_r0 = (u8*)(r0); u8* gte_r1 = (u8*)(r1); u8* gte_r2 = (u8*)(r2); GteLwc2(0, GTE_AT(gte_r0, 0)); GteLwc2(1, GTE_AT(gte_r0, 4)); GteLwc2(2, GTE_AT(gte_r1, 0)); GteLwc2(3, GTE_AT(gte_r1, 4)); GteLwc2(4, GTE_AT(gte_r2, 0)); GteLwc2(5, GTE_AT(gte_r2, 4)); } while (0)
#undef gte_ldv3c
#define gte_ldv3c(r0) do { u8* gte_r0 = (u8*)(r0); GteLwc2(0, GTE_AT(gte_r0, 0)); GteLwc2(1, GTE_AT(gte_r0, 4)); GteLwc2(2, GTE_AT(gte_r0, 8)); GteLwc2(3, GTE_AT(gte_r0, 12)); GteLwc2(4, GTE_AT(gte_r0, 16)); GteLwc2(5, GTE_AT(gte_r0, 20)); } while (0)
#undef gte_SetGeomScreen
#define gte_SetGeomScreen(r0) do { u32 gte_r0 = (u32)(r0); Psyz_GteCtrlWrite(26, gte_r0); } while (0)
#undef gte_SetRotMatrix
#define gte_SetRotMatrix(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12, t13, t14; t12 = GteLoadW(GTE_AT(gte_r0, 0)); t13 = GteLoadW(GTE_AT(gte_r0, 4)); Psyz_GteCtrlWrite(0, t12); Psyz_GteCtrlWrite(1, t13); t12 = GteLoadW(GTE_AT(gte_r0, 8)); t13 = GteLoadW(GTE_AT(gte_r0, 12)); t14 = GteLoadW(GTE_AT(gte_r0, 16)); Psyz_GteCtrlWrite(2, t12); Psyz_GteCtrlWrite(3, t13); Psyz_GteCtrlWrite(4, t14); } while (0)
#undef gte_SetTransMatrix
#define gte_SetTransMatrix(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12, t13, t14; t12 = GteLoadW(GTE_AT(gte_r0, 20)); t13 = GteLoadW(GTE_AT(gte_r0, 24)); Psyz_GteCtrlWrite(5, t12); t14 = GteLoadW(GTE_AT(gte_r0, 28)); Psyz_GteCtrlWrite(6, t13); Psyz_GteCtrlWrite(7, t14); } while (0)
#undef gte_SetLightMatrix
#define gte_SetLightMatrix(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12, t13, t14; t12 = GteLoadW(GTE_AT(gte_r0, 0)); t13 = GteLoadW(GTE_AT(gte_r0, 4)); Psyz_GteCtrlWrite(8, t12); Psyz_GteCtrlWrite(9, t13); t12 = GteLoadW(GTE_AT(gte_r0, 8)); t13 = GteLoadW(GTE_AT(gte_r0, 12)); t14 = GteLoadW(GTE_AT(gte_r0, 16)); Psyz_GteCtrlWrite(10, t12); Psyz_GteCtrlWrite(11, t13); Psyz_GteCtrlWrite(12, t14); } while (0)
#undef gte_SetColorMatrix
#define gte_SetColorMatrix(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12, t13, t14; t12 = GteLoadW(GTE_AT(gte_r0, 0)); t13 = GteLoadW(GTE_AT(gte_r0, 4)); Psyz_GteCtrlWrite(16, t12); Psyz_GteCtrlWrite(17, t13); t12 = GteLoadW(GTE_AT(gte_r0, 8)); t13 = GteLoadW(GTE_AT(gte_r0, 12)); t14 = GteLoadW(GTE_AT(gte_r0, 16)); Psyz_GteCtrlWrite(18, t12); Psyz_GteCtrlWrite(19, t13); Psyz_GteCtrlWrite(20, t14); } while (0)
#undef gte_SetBackColor
#define gte_SetBackColor(r0, r1, r2) do { u32 gte_r0 = (u32)(r0); u32 gte_r1 = (u32)(r1); u32 gte_r2 = (u32)(r2); u32 t12, t13, t14; t12 = gte_r0 << 4; t13 = gte_r1 << 4; t14 = gte_r2 << 4; Psyz_GteCtrlWrite(13, t12); Psyz_GteCtrlWrite(14, t13); Psyz_GteCtrlWrite(15, t14); } while (0)
#undef gte_ldv1
#define gte_ldv1(r0) do { u8* gte_r0 = (u8*)(r0); GteLwc2(2, GTE_AT(gte_r0, 0)); GteLwc2(3, GTE_AT(gte_r0, 4)); } while (0)
#undef gte_ldv2
#define gte_ldv2(r0) do { u8* gte_r0 = (u8*)(r0); GteLwc2(4, GTE_AT(gte_r0, 0)); GteLwc2(5, GTE_AT(gte_r0, 4)); } while (0)
#undef gte_ldlvl
#define gte_ldlvl(r0) do { u8* gte_r0 = (u8*)(r0); GteLwc2(9, GTE_AT(gte_r0, 0)); GteLwc2(10, GTE_AT(gte_r0, 4)); GteLwc2(11, GTE_AT(gte_r0, 8)); } while (0)
#undef gte_ldsv
#define gte_ldsv(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12, t13, t14; t12 = GteLoadHu(GTE_AT(gte_r0, 0)); t13 = GteLoadHu(GTE_AT(gte_r0, 2)); t14 = GteLoadHu(GTE_AT(gte_r0, 4)); Psyz_GteDataWrite(9, t12); Psyz_GteDataWrite(10, t13); Psyz_GteDataWrite(11, t14); } while (0)
#undef gte_ldlzc
#define gte_ldlzc(r0) do { u32 gte_r0 = (u32)(r0); Psyz_GteDataWrite(30, gte_r0); } while (0)
#undef gte_ldbkdir
#define gte_ldbkdir(r0, r1, r2) do { u32 gte_r0 = (u32)(r0); u32 gte_r1 = (u32)(r1); u32 gte_r2 = (u32)(r2); Psyz_GteCtrlWrite(13, gte_r0); Psyz_GteCtrlWrite(14, gte_r1); Psyz_GteCtrlWrite(15, gte_r2); } while (0)
#undef gte_ldfcdir
#define gte_ldfcdir(r0, r1, r2) do { u32 gte_r0 = (u32)(r0); u32 gte_r1 = (u32)(r1); u32 gte_r2 = (u32)(r2); Psyz_GteCtrlWrite(21, gte_r0); Psyz_GteCtrlWrite(22, gte_r1); Psyz_GteCtrlWrite(23, gte_r2); } while (0)
#undef gte_SetFarColor
#define gte_SetFarColor(r0, r1, r2) do { u32 gte_r0 = (u32)(r0); u32 gte_r1 = (u32)(r1); u32 gte_r2 = (u32)(r2); u32 t12, t13, t14; t12 = gte_r0 << 4; t13 = gte_r1 << 4; t14 = gte_r2 << 4; Psyz_GteCtrlWrite(21, t12); Psyz_GteCtrlWrite(22, t13); Psyz_GteCtrlWrite(23, t14); } while (0)
#undef gte_rtps
#define gte_rtps() do { Psyz_GteCommand(0x0180001); } while (0)
#undef gte_rtpt
#define gte_rtpt() do { Psyz_GteCommand(0x0280030); } while (0)
#undef gte_rt
#define gte_rt() do { Psyz_GteCommand(0x0480012); } while (0)
#undef gte_rtv0
#define gte_rtv0() do { Psyz_GteCommand(0x0486012); } while (0)
#undef gte_rtv0tr
#define gte_rtv0tr() do { Psyz_GteCommand(0x0480012); } while (0)
#undef gte_nclip
#define gte_nclip() do { Psyz_GteCommand(0x1400006); } while (0)
#undef gte_avsz3
#define gte_avsz3() do { Psyz_GteCommand(0x158002D); } while (0)
#undef gte_nccs
#define gte_nccs() do { Psyz_GteCommand(0x108041B); } while (0)
#undef gte_ncds
#define gte_ncds() do { Psyz_GteCommand(0x0E80413); } while (0)
#undef gte_ll
#define gte_ll() do { Psyz_GteCommand(0x04A6412); } while (0)
#undef gte_sqr12
#define gte_sqr12() do { Psyz_GteCommand(0x0A80428); } while (0)
#undef gte_cc
#define gte_cc() do { Psyz_GteCommand(0x138041C); } while (0)
#undef gte_cdp
#define gte_cdp() do { Psyz_GteCommand(0x1280414); } while (0)
#undef gte_ncct
#define gte_ncct() do { Psyz_GteCommand(0x118043F); } while (0)
#undef gte_ncdt
#define gte_ncdt() do { Psyz_GteCommand(0x0F80416); } while (0)
#undef gte_stsxy3_ft3
#define gte_stsxy3_ft3(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(12, PACKET_AT(gte_r0, 8)); GteSwc2(13, PACKET_AT(gte_r0, 16)); GteSwc2(14, PACKET_AT(gte_r0, 24)); } while (0)
#undef gte_stsxy3_gt3
#define gte_stsxy3_gt3(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(12, PACKET_AT(gte_r0, 8)); GteSwc2(13, PACKET_AT(gte_r0, 20)); GteSwc2(14, PACKET_AT(gte_r0, 32)); } while (0)
#undef gte_strgb3_g3
#define gte_strgb3_g3(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(20, PACKET_AT(gte_r0, 4)); GteSwc2(21, PACKET_AT(gte_r0, 12)); GteSwc2(22, PACKET_AT(gte_r0, 20)); } while (0)
#undef gte_strgb3_gt3
#define gte_strgb3_gt3(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(20, PACKET_AT(gte_r0, 4)); GteSwc2(21, PACKET_AT(gte_r0, 16)); GteSwc2(22, PACKET_AT(gte_r0, 28)); } while (0)
#undef gte_intpl
#define gte_intpl() do { Psyz_GteCommand(0x0980011); } while (0)
#undef gte_gpl0
#define gte_gpl0() do { Psyz_GteCommand(0x1A0003E); } while (0)
#undef gte_llv0
#define gte_llv0() do { Psyz_GteCommand(0x04A6012); } while (0)
#undef gte_sqr0
#define gte_sqr0() do { Psyz_GteCommand(0x0A00428); } while (0)
#undef gte_op12
#define gte_op12() do { Psyz_GteCommand(0x178000C); } while (0)
#undef gte_gpf12
#define gte_gpf12() do { Psyz_GteCommand(0x198003D); } while (0)
#undef gte_rtpt_b
#define gte_rtpt_b() do { Psyz_GteCommand(0x0280030); } while (0)
#undef gte_llv1_b
#define gte_llv1_b() do { Psyz_GteCommand(0x04AE012); } while (0)
#undef gte_llv2_b
#define gte_llv2_b() do { Psyz_GteCommand(0x04B6012); } while (0)
#undef gte_dpcl_b
#define gte_dpcl_b() do { Psyz_GteCommand(0x0680029); } while (0)
#undef gte_nclip_b
#define gte_nclip_b() do { Psyz_GteCommand(0x1400006); } while (0)
#undef gte_avsz3_b
#define gte_avsz3_b() do { Psyz_GteCommand(0x158002D); } while (0)
#undef gte_gpl0_b
#define gte_gpl0_b() do { Psyz_GteCommand(0x1A0003E); } while (0)
#undef gte_gpf0_b
#define gte_gpf0_b() do { Psyz_GteCommand(0x190003D); } while (0)
#undef gte_stsxy
#define gte_stsxy(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(14, GTE_AT(gte_r0, 0)); } while (0)
#undef gte_stsxy3
#define gte_stsxy3(r0, r1, r2) do { u8* gte_r0 = (u8*)(r0); u8* gte_r1 = (u8*)(r1); u8* gte_r2 = (u8*)(r2); GteSwc2(12, GTE_AT(gte_r0, 0)); GteSwc2(13, GTE_AT(gte_r1, 0)); GteSwc2(14, GTE_AT(gte_r2, 0)); } while (0)
#undef gte_stsxy3_g3
#define gte_stsxy3_g3(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(12, PACKET_AT(gte_r0, 8)); GteSwc2(13, PACKET_AT(gte_r0, 16)); GteSwc2(14, PACKET_AT(gte_r0, 24)); } while (0)
#undef gte_stsxy3_f3
#define gte_stsxy3_f3(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(12, PACKET_AT(gte_r0, 8)); GteSwc2(13, PACKET_AT(gte_r0, 12)); GteSwc2(14, PACKET_AT(gte_r0, 16)); } while (0)
#undef gte_stsxy2
#define gte_stsxy2(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(14, GTE_AT(gte_r0, 0)); } while (0)
#undef gte_stsz
#define gte_stsz(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(19, GTE_AT(gte_r0, 0)); } while (0)
#undef gte_stsz3
#define gte_stsz3(r0, r1, r2) do { u8* gte_r0 = (u8*)(r0); u8* gte_r1 = (u8*)(r1); u8* gte_r2 = (u8*)(r2); GteSwc2(17, GTE_AT(gte_r0, 0)); GteSwc2(18, GTE_AT(gte_r1, 0)); GteSwc2(19, GTE_AT(gte_r2, 0)); } while (0)
#undef gte_stsz3c
#define gte_stsz3c(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(17, GTE_AT(gte_r0, 0)); GteSwc2(18, GTE_AT(gte_r0, 4)); GteSwc2(19, GTE_AT(gte_r0, 8)); } while (0)
#undef gte_stsz4c
#define gte_stsz4c(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(16, GTE_AT(gte_r0, 0)); GteSwc2(17, GTE_AT(gte_r0, 4)); GteSwc2(18, GTE_AT(gte_r0, 8)); GteSwc2(19, GTE_AT(gte_r0, 12)); } while (0)
#undef gte_nop
#define gte_nop() do {  } while (0)
#undef gte_stszotz
#define gte_stszotz(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12; t12 = Psyz_GteDataRead(19); t12 = (u32)((s32)t12 >> 2); GteStoreW(GTE_AT(gte_r0, 0), t12); } while (0)
#undef gte_stflg
#define gte_stflg(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12; t12 = Psyz_GteCtrlRead(31); GteStoreW(GTE_AT(gte_r0, 0), t12); } while (0)
#undef gte_readflg
#define gte_readflg(r0) do { r0 = Psyz_GteCtrlRead(31); } while (0)
#undef gte_stopz
#define gte_stopz(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(24, GTE_AT(gte_r0, 0)); } while (0)
#undef gte_stlvnl
#define gte_stlvnl(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(25, GTE_AT(gte_r0, 0)); GteSwc2(26, GTE_AT(gte_r0, 4)); GteSwc2(27, GTE_AT(gte_r0, 8)); } while (0)
#undef gte_ldlv0
#define gte_ldlv0(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12, t13; t13 = GteLoadHu(GTE_AT(gte_r0, 4)); t12 = GteLoadHu(GTE_AT(gte_r0, 0)); t13 = t13 << 16; t12 = t12 | t13; Psyz_GteDataWrite(0, t12); GteLwc2(1, GTE_AT(gte_r0, 8)); } while (0)
#undef gte_ldclmv
#define gte_ldclmv(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12, t13, t14; t12 = GteLoadHu(GTE_AT(gte_r0, 0)); t13 = GteLoadHu(GTE_AT(gte_r0, 6)); t14 = GteLoadHu(GTE_AT(gte_r0, 12)); Psyz_GteDataWrite(9, t12); Psyz_GteDataWrite(10, t13); Psyz_GteDataWrite(11, t14); } while (0)
#undef gte_dpcs
#define gte_dpcs() do { Psyz_GteCommand(0x0780010); } while (0)
#undef gte_rtir
#define gte_rtir() do { Psyz_GteCommand(0x049E012); } while (0)
#undef gte_stlvl
#define gte_stlvl(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(9, GTE_AT(gte_r0, 0)); GteSwc2(10, GTE_AT(gte_r0, 4)); GteSwc2(11, GTE_AT(gte_r0, 8)); } while (0)
#undef gte_stclmv
#define gte_stclmv(r0) do { u8* gte_r0 = (u8*)(r0); u32 t12, t13, t14; t12 = Psyz_GteDataRead(9); t13 = Psyz_GteDataRead(10); t14 = Psyz_GteDataRead(11); GteStoreH(GTE_AT(gte_r0, 0), t12); GteStoreH(GTE_AT(gte_r0, 6), t13); GteStoreH(GTE_AT(gte_r0, 12), t14); } while (0)
#undef gte_avsz4
#define gte_avsz4() do { Psyz_GteCommand(0x168002E); } while (0)
#undef gte_dpct
#define gte_dpct() do { Psyz_GteCommand(0x0F8002A); } while (0)
#undef gte_ldrgb3
#define gte_ldrgb3(r0, r1, r2) do { u8* gte_r0 = (u8*)(r0); u8* gte_r1 = (u8*)(r1); u8* gte_r2 = (u8*)(r2); GteLwc2(20, GTE_AT(gte_r0, 0)); GteLwc2(21, GTE_AT(gte_r1, 0)); GteLwc2(22, GTE_AT(gte_r2, 0)); GteLwc2(6, GTE_AT(gte_r2, 0)); } while (0)
#undef gte_strgb3
#define gte_strgb3(r0, r1, r2) do { u8* gte_r0 = (u8*)(r0); u8* gte_r1 = (u8*)(r1); u8* gte_r2 = (u8*)(r2); GteSwc2(20, GTE_AT(gte_r0, 0)); GteSwc2(21, GTE_AT(gte_r1, 0)); GteSwc2(22, GTE_AT(gte_r2, 0)); } while (0)
#undef gte_stotz
#define gte_stotz(r0) do { u8* gte_r0 = (u8*)(r0); GteSwc2(7, GTE_AT(gte_r0, 0)); } while (0)

#endif
