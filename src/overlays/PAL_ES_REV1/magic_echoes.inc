// magic_echoes (PAL_ES_REV1): written by tools/port/gen_versions.py.
OVERLAY(magic_echoes, 0x801B0000, 0x687C, 0xE8331383)
ENTRY(0x801B0000, MagicDispatch)
ENTRY(0x801B0020, MagicDrawPuff)
ENTRY(0x801B02BC, MagicAttachTarget)
DISC_ASSET(0x00474, g_MagicTexture, 0x6040)
STATE(g_MagicPages, 0x60000)
STATE(g_MagicPrimBuffer, 0x8)
STATE(g_MagicTexture, 0x6040)
