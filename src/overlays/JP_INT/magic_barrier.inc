// magic_barrier (JP_INT): written by tools/port/gen_versions.py.
OVERLAY(magic_barrier, 0x801B0000, 0xCC0, 0xB3D365A9)
ENTRY(0x801B0000, MAGIC_Barrier)
STATE(g_BarrierBaseScale, 0x4)
STATE(g_BarrierBufferPtr, 0x8)
STATE(g_BarrierPrimBuffer, 0x20000)
