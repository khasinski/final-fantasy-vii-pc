// magic_smkball (PAL_ES_REV1): written by tools/port/gen_versions.py.
OVERLAY(magic_smkball, 0x801B0000, 0x6738, 0x68BA6CE8)
ENTRY(0x801B0000, MagicDispatch)
ENTRY(0x801B0020, MagicDrawPuff)
DISC_ASSET(0x00310, g_MagicTexture, 0x6040)
STATE(g_MagicPages, 0x60000)
STATE(g_MagicPrimBuffer, 0x8)
STATE(g_MagicTexture, 0x6040)
