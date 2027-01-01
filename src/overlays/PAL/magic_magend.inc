// magic_magend (PAL): written by tools/port/gen_versions.py.
OVERLAY(magic_magend, 0x801B0000, 0x1174C, 0xD60272E2)
ENTRY(0x801B0000, MagicDispatch)
ENTRY(0x801B0020, MagicFlipPage)
ENTRY(0x801B0174, MagicUpdateDrops)
DISC_ASSET(0x004B4, g_MagicTexture, 0x1220)
STATE(g_MagicPages, 0x30000)
STATE(g_MagicPrimBuffer, 0x8)
STATE(g_MagicTexture, 0x1220)
