// magic_almighty (PAL_ES_REV1): written by tools/port/gen_versions.py.
OVERLAY(magic_almighty, 0x801B0000, 0x5A8, 0x47A65785)
ENTRY(0x801B0000, MagicDispatch)
ENTRY(0x801B0020, MagicDrawSparkle)
STATE(g_MagicPages, 0x60000)
STATE(g_MagicPrimBuffer, 0x8)
STATE(g_MagicSparkleCount, 0x4)
