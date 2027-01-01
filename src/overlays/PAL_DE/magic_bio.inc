// magic_bio (PAL_DE): written by tools/port/gen_versions.py.
OVERLAY(magic_bio, 0x801B0000, 0x7888, 0x40CE7A61)
ENTRY(0x801B0000, MagicDrawSlime)
ENTRY(0x801B0640, MagicStart)
DISC_ASSET(0x006C8, g_MagicTexture, 0x7060)
STATE(g_MagicPages, 0x60000)
STATE(g_MagicPrimBuffer, 0x8)
STATE(g_MagicTexture, 0x7060)
