// magic_escape (PAL_ES_REV1): written by tools/port/gen_versions.py.
OVERLAY(magic_escape, 0x801B0000, 0xED4, 0xCF51C47E)
ENTRY(0x801B0000, MagicDispatch)
ENTRY(0x801B0020, MagicCopyScreen)
ENTRY(0x801B009C, MagicInitEscape)
STATE(g_MagicEscapeFadePoly, 0x50)
STATE(g_MagicEscapeGrid, 0x2A48)
STATE(g_MagicEscapeTiles, 0x24180)
