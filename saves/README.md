# Toy Commander Sample Save Files

This folder bundles **11 deduplicated Dreamcast VMU save pairs** (`.VMI` + `.VMS`, ~15 KiB total) verified against this port:

- `v9788.vmi` / `v9788.VMS` — Shared settings & Hall of Fame (`TOY_COMM.___`, 4 KiB)
- 10 unique player progress saves (`00000258`, `00000621`, `00002050`, `00002160`, `00002493`, `v13332`, `v33538`, `v37886`, `v50553`, `v57416`, 1 KiB each; includes full-unlock profiles)

## How to Use Without Overwriting Your Own Save

Pack a fresh isolated 128 KiB VMU card (`vmu_save_A1.bin`) using [tools/pack_vmu.py](../tools/pack_vmu.py):

```powershell
py -3.12 tools/pack_vmu.py -o vmu_test_A1.bin saves/v9788.vmi saves/00000258.VMI
```

Back up your existing `data/vmu_save_A1.bin` before swapping in `vmu_test_A1.bin`, or point `--data-dir` at a separate test directory.
