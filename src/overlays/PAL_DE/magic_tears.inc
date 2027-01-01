// magic_tears (PAL_DE): written by tools/port/gen_versions.py.
OVERLAY(magic_tears, 0x801B0000, 0x460, 0xC9C0859E)
ENTRY(0x801B0000, MagicDispatch)
ENTRY(0x801B0020, MagicDrawDrop)
ENTRY(0x801B0384, MagicFlipPage)
STATE(g_MagicPages, 0x60000)
STATE(g_MagicPrimBuffer, 0x8)
