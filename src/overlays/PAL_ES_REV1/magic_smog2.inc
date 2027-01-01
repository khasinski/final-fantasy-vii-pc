// magic_smog2 (PAL_ES_REV1): written by tools/port/gen_versions.py.
OVERLAY(magic_smog2, 0x801B0000, 0x39A1C, 0x10AE7A4F)
ENTRY(0x801B0000, MagicDispatch)
ENTRY(0x801B0020, MagicFlipPage)
ENTRY(0x801B008C, MagicDrawBurst)
DISC_ASSET(0x00F00, g_MagicTexture, 0x200C0)
STATE(g_MagicPages, 0x48000)
STATE(g_MagicPrimBuffer, 0x8)
STATE(g_MagicTexture, 0x200C0)
