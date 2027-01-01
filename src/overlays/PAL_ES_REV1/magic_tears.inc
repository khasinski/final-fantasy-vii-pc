// magic_tears (PAL_ES_REV1): written by tools/port/gen_versions.py.
OVERLAY(magic_tears, 0x801B0000, 0x460, 0xC8DBD1C4)
ENTRY(0x801B0000, MagicDispatch)
ENTRY(0x801B0020, MagicDrawDrop)
ENTRY(0x801B0384, MagicFlipPage)
STATE(g_MagicPages, 0x60000)
STATE(g_MagicPrimBuffer, 0x8)
