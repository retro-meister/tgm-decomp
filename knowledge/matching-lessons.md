# Matching lessons (GCC 2.7.2-cdk + maspsx, TGM MAIN.BIN)

These are patterns that turned near-misses into 100% matches in this project. Check them before reaching for odd hacks. Each one names the function where it was found, so you can look at `src/<func>.c` for the real example.

## Spelling patterns

### A constant reused from a register means the original had a variable
- **Symptom:** the target loads `0`, `0x1000` or similar into a register once, then stores that register several times. Ours uses `$zero` or a fresh `li` for each store, and the registers or schedule differ.
- **Fix:** add a named local holding the value, set just before the loop or block, and use it in the stores.
- **Examples:**
  - `func_8003AC14`: `black = 0; ... setRGB0(p, black, 0, 0);`. Only red came from the local; using it for all three components dropped to 96.7%.
  - `func_80031558`: diagonal stores of `0x1000` via a variable went from 98.30% to 98.64%. Not fully solved yet.

### Copy a parameter into a local before a loop
- **Symptom:** a parameter is re-read inside a loop (for example, resetting x on each newline) and the registers or saved registers come out wrong.
- **Fix:** add `left = x;` before the loop and use `cx = left;` inside it.
- **Example:** `func_80028518`.

### Chained assignment
- `a = b = 0;` gives a different store order and register reuse than two separate stores. Try it when two stores of the same value come out in the wrong order or with an extra instruction between them.
- **Example:** `func_8001AC1C`: `D_801C0068.unk_06 = D_80172300.unk_0C = 0;`.

### Array element written through a pointer
- `(buf + i)->field = ...` and `buf[i].field = ...` compute the address differently, especially for struct copies into an array.
- **Example:** `func_80039548`: `(buf + i)->name = ((RomName *)0x1FBFFFC0)[i];`.

### Width of a local
- A `u16` or `s16` local adds `andi 0xFFFF` or `sll`/`sra` sign-extension pairs. If the target has no masking, widen the local to `u32`/`s32`. If the target masks, narrow it.
- **Example:** `func_80051EB4`: `u16 grade` to `u32 grade` went from 91.4% to 98.25%.

## Structure and types

### Frame size
- If the frame size differs from the target, a stack local (usually a struct) probably has the wrong size, even when the extra bytes are never touched.
- **Example:** `func_800155B4`: the `Piece` local had to be 16 bytes, even though only the first 8 are used.

### Relocations name the real symbol
- `%hi(D_X)` / `%lo(D_X)` in the target tell you which symbol the original code named. If the target uses a single `%hi(D_80172394)` and then accesses `base - 0x1C`, the real struct starts earlier.
- Separate per-player symbols versus `arr[1]` indexing also shows up in the relocations. Match whatever the target names (as in `func_800155B4`).

### Splat-invented interior symbols
- Symbols like `D_801C006A` really point into a struct (in that case `D_801C0068.unk_02`). Fix the data side instead of working around it in C:
  1. Add a size to the base symbol in `config/symbols.txt`.
  2. Rewrite the users as struct field accesses.
- Subagents should report the symbol to the coordinator rather than change config themselves.
- **Known pending case:** `D_80172300` (scene state), which blocks `func_80029BD4`.

### `volatile` is usually not needed
- Before keeping `volatile`, remove it and re-run `match.py`.
- **Example:** `func_800417C8` matched without it.

### Inlined `strcpy` of a short rodata label
- This can compile to a small struct copy, as in `func_8001DE14`: `*(Label *)D_801711F8 = D_8006E1BC;` with a 6-byte `Label`.
- String literals relocate differently from labels in the shared rodata block.

### GTE
- Use `include/gtemac.h`. It is updated to the forms this game uses:
  - `gte_ldv3` moves to `$12`/`$13`/`$14` first.
  - `gte_stszotz` uses `move $12` and `$13`.
  - `gte_stsxy3_ft4` stores to offsets 8/16/24.
- If a GTE block mismatches only in register moves, the macro form is the likely cause, not your C. Report it.

## Hand-written assembly signs
- `break` instructions, a `lui ra` trampoline, stack-depth checks, or register use GCC would never produce mean the function is hand-written assembly. Log it with `promote.py --asm`; don't force it into C.
- **Examples:** `func_80051890`; also `func_80054074`, `func_80054158` and `func_80054228`, which contain `break`.

## Cleaning up permuter output
- Throw away the noise it adds: `if (1) {}`, `--7` (which equals `+7`), redundant parentheses, and expanded GTE macros (which are only preprocessing output).
- Rename `new_var` to something meaningful.
- Re-test the cleaned version with `variants.py`/`match.py`. Often a more natural spelling matches too, for example `(buf + i)->` instead of `(*(buf + i)).`.
