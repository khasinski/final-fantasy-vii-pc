// magic_gravide (PAL_ES_REV1): written by tools/port/gen_versions.py.
OVERLAY(magic_gravide, 0x801B0000, 0x20A64, 0xB116139F)
ENTRY(0x801B0000, MagicDrawOrb)
ENTRY(0x801B00F0, MagicDrawSphere)
ENTRY(0x801B0730, MagicStart)
DISC_ASSET(0x007A0, g_MagicTexture, 0x200C0)
STATE(g_MagicPages, 0x5A000)
STATE(g_MagicPrimBuffer, 0x8)
STATE(g_MagicTexture, 0x200C0)
