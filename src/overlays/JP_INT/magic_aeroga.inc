// magic_aeroga (JP_INT): written by tools/port/gen_versions.py.
OVERLAY(magic_aeroga, 0x801B0000, 0x19A4C, 0x6037522C)
ENTRY(0x801B0000, MagicDispatch)
ENTRY(0x801B0020, MagicFlipPage)
ENTRY(0x801B008C, MagicDrawStrip)
STATE(g_MagicPages, 0x48000)
STATE(g_MagicPrimBuffer, 0x8)
STATE(g_MagicStrips, 0xFA0)
