// magic_refrec (PAL_ES_REV1): written by tools/port/gen_versions.py.
OVERLAY(magic_refrec, 0x801B0000, 0xC10, 0xEA0E548C)
ENTRY(0x801B0000, MAGIC_Refrec)
DISC_ASSET(0x00584, g_RefrecRingModel, 0x67C)
STATE(g_RefrecBaseFade, 0x4)
STATE(g_RefrecBaseScale, 0x4)
STATE(g_RefrecBufferPtr, 0x8)
STATE(g_RefrecPrimBuffer, 0x20000)
STATE(g_RefrecRingModel, 0x67C)
