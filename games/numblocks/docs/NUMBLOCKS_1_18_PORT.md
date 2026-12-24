# NumBlocks 1.18 port — engineering plan

This branch is reserved for a standalone NumBlocks upgrade. The upstream project remains unchanged.

## Verified baseline

- Standalone target: `games/numblocks`, built with `NB_DIMS=1`.
- Existing standalone build retains the original Nether, End, villages and structures.
- Current generator is a carefully tested Minecraft 1.8.8 `ChunkProviderGenerate` port.
- The current world cache is 40 x 24 x 40 blocks and the playable world height is 128.
- `gen_slab` documents that it never writes at or above Y=128.
- The NWA build checks a 153676-byte RAM limit.

## Work committed on this branch

- `src/gen118.c` / `src/gen118.h`: experimental deterministic 3D cave-density sampler, isolated from the 1.8 generator.
- `tests/gen/t_gen118.c`: host smoke test for determinism, finite nonnegative density, and vertical boundary behavior.

The cave sampler is not connected to the active world generator. It is not Mojang's exact 1.18 noise router and does not by itself create 1.18 caves.

## Remaining work before a real 1.18 build

1. **World-coordinate and storage redesign**
   - Add signed world Y bounds (-64 through 319) and safe local-Y indexing.
   - Redesign cache windows, lighting, heightmaps, save format/versioning, edit logs and chunk slab interfaces.
   - Preserve old saves with a migration or versioned compatibility layer.
   - Profile memory before choosing storage; the calculator has a strict RAM budget.

2. **1.18 terrain generation**
   - Replace the 1.8 2D biome + density pipeline with deterministic 3D noise and 3D biome placement.
   - Add continentalness, erosion, ridges, temperature and humidity fields.
   - Implement aquifers and the 1.18 cheese/spaghetti/noodle cave density systems.
   - Rework surface rules and ore placement, including the deepslate transition.
   - Make generation incremental and benchmark it on the Cortex-M7.

3. **Blocks, items, entities and assets**
   - Add 1.18 blocks and behavior: deepslate variants, tuff, calcite, amethyst geodes, copper, moss, azalea, dripstone and powder snow.
   - Add lush and dripstone cave decoration.
   - Add axolotl, goat and glow squid only if memory and CPU allow.
   - Use original or properly licensed assets. The repository's GPL license does not grant rights to redistribute Minecraft textures.

4. **Validation and release**
   - Run generator reference tests and deterministic seed fixtures.
   - Build standalone `NumBlocks.nwa`, then run `nwlink nwa-bin --ram-length 153676`.
   - Verify save/load, old-world compatibility, all dimensions and gameplay on a NumWorks device or emulator.
   - Publish a binary only after those checks pass.

## Version accuracy

The target is Java Edition 1.18.2 Overworld content where feasible. Deep Dark and Ancient Cities are 1.19 features, not vanilla 1.18; they are out of scope unless explicitly added as later-version extras.

## Current status

The density sampler is an isolated experiment with smoke tests. No 1.18 world-height migration, production generator integration, complete content port, or rebuilt NWA has been completed yet.
