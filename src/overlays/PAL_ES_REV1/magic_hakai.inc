// magic_hakai (PAL_ES_REV1): written by tools/port/gen_versions.py.
OVERLAY(magic_hakai, 0x801B0000, 0x1E76C, 0x8F0102A9)
ENTRY(0x801B0000, MagicDispatch)
ENTRY(0x801B0020, MagicFlipPage)
ENTRY(0x801B008C, MagicDrawBurst)
DISC_ASSET(0x004C4, g_MagicTexture, 0x6040)
STATE(g_MagicPages, 0x48000)
STATE(g_MagicPrimBuffer, 0x8)
STATE(g_MagicTexture, 0x6040)
