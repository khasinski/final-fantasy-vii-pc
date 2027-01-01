// magic_onpa (JP_INT): written by tools/port/gen_versions.py.
OVERLAY(magic_onpa, 0x801B0000, 0x10B20, 0x0EDDD38B)
ENTRY(0x801B0000, MagicDispatch)
ENTRY(0x801B0020, MagicFlipPage)
ENTRY(0x801B02D0, MagicUpdateWaves)
DISC_ASSET(0x00600, g_OnpaRingModel, 0x294)
STATE(g_MagicPages, 0x30000)
STATE(g_MagicPrimBuffer, 0x8)
STATE(g_OnpaRingModel, 0x294)
