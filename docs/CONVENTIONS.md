# Conventions

Follow the style around the change. `.clang-format` of the decompilation applies: four
spaces, 120 columns. Comments say why, not what.

## Pointers and sizes

- A pointer has 8 bytes. Never keep one in an `s32` or `u32`; the build treats such casts as
  errors. For records and files that must stay 32-bit use `HostWord` and `HostPtr`.
- Records of files keep their widths and offsets. A record in memory that holds pointers may
  grow, so do not count its size or offsets by hand.
- Types of effect slots in a battle end with `HOST_SLOT`: effects of different types share
  the same array and must agree on its stride.
- `long` of the original is `s32` here.

## Packets

- Use `OT_TYPE` for tags and entries of ordering tables, `setlen` and `addPrim` for links.
- `PACKET_WORDS(type)` is the length of a primitive. `sizeof` is not: it can include padding.
- A packet of several commands in 32-bit words has to contain `PSYZ_MERGED_PRIM_NOP`, unless
  it starts with a primitive.

## Two names for one place

The PS1 sources sometimes reach data by a second name: the vertices inside of a model, the
end of a table that goes on in the next one. Two names are two variables here. Make the second
one a macro onto the first:

```c
extern s32 g_RivaTidalWaveModel[];
#undef g_MagicTidalVertices
#define g_MagicTidalVertices ((SVECTOR*)(g_RivaTidalWaveModel + 1)) // those in the model
```

`tools/port/hidden_data.py` finds names that would have a value on the disc and have none here.

## Out of bounds

The original reads one element too far in many places and never notices. Correct the loop or
the test instead of adding room, and say what the original did when it can be seen in
the game. AddressSanitizer has to stay silent; `tools/port/guard_commons.py` lets it see the
variables that are only declared.

Assembly that does real work becomes C. Do not replace anything with a stub that does nothing.
