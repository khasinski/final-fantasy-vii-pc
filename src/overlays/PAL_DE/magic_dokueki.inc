// magic_dokueki (PAL_DE): written by tools/port/gen_versions.py.
OVERLAY(magic_dokueki, 0x801B0000, 0x28D38, 0xBE6D5964)
ENTRY(0x801B0000, MagicDispatch)
ENTRY(0x801B0020, MagicFlipPage)
ENTRY(0x801B008C, MagicDrawCloud)
DISC_ASSET(0x008DC, g_MagicTexture, 0x10060)
STATE(g_MagicPages, 0x48000)
STATE(g_MagicPrimBuffer, 0x8)
STATE(g_MagicTexture, 0x10060)
