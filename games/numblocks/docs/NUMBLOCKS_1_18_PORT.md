# NumBlocks 1.18 port — engineering plan

This branch is reserved for a standalone NumBlocks upgrade. The upstream project remains unchanged.

## Baseline verified from source

The standalone target is `games/numblocks`, built by its Makefile with `NB_DIMS=1`. The current README explicitly describes the game as Minecraft 1.8.8. The standalone build includes `src/dims.c`, `src/end.c`, and `src/data_dims.c` for the Nether and End; the NumPlay-integrated module omits those.

The generator in `src/gen.c` is a careful C port of Minecraft 1.8.8 `ChunkProviderGenerate`, including 1.8 biome layers, density terrain, caves, ravines and population. `src/gen.h` documents a hard output range below Y=128. The world cache in `src/nb.h` is currently `VCY=24`, `WORLD_H=128`, with the cache and lighting arrays sized around that fixed range. The existing ARM target checks an NWA RAM length of 153676 bytes.

## Target

Aim for Minecraft Java 1.18.2 Overworld generation/content where feasible on NumWorks, with the original standalone Nether and End retained. Do not describe the result as a full 1.18 port until the generation, blocks, assets, save compatibility and device build have all been validated.

Important distinction: 1.18 terrain generation is a major change from 1.17. It includes the expanded build range (Y=-64 through 319), new noise-based terrain, aquifers, noodle/cave cheese/small cave systems, and biome placement in 3D. Deep Dark and Ancient Cities are 1.19 content, not vanilla 1.18; do not silently label them 1.18 features. Deepslate, lush caves and dripstone caves are 1.18 features.

## Required engineering stages

1. **Compatibility inventory**
   - Enumerate all fixed-height assumptions in `nb.h`, `world.c`, `save.c`, `render.c`, `player.c`, `phys.c`, `tick.c`, structure and dimension generators.
   - Map all block IDs and block metadata dependencies in `blocks.h`, `items.h`, `data.c`, `data_dims.c`, and tools.
   - Preserve the standalone-only build target; do not alter NumPlay's module target by accident.

2. **World-coordinate and storage redesign**
   - Introduce explicit minimum and maximum Y bounds and safe signed-Y indexing.
   - Rework cache windows, lighting, heightmaps, save format/versioning, edit logs and chunk slab interfaces.
   - Keep old saves readable or provide an explicit migration path.
   - Measure RAM before choosing a chunk/cache strategy; the existing target has a strict device RAM limit.

3. **1.18 terrain generator**
   - Replace the 1.8 2D biome + 1.8 density pipeline with a deterministic 3D biome/noise pipeline.
   - Implement 1.18 continentalness, erosion, ridges, temperature, humidity and 3D biome selection to the extent supported by available memory/CPU.
   - Add aquifers and the 1.18 cave density functions (cheese, spaghetti, noodle) with deterministic seeded sampling.
   - Rework surface rules and ore placement, including deepslate transition and 1.18 ore distribution.
   - Keep generation incremental and benchmark worst-case latency on the Cortex-M7.

4. **Blocks, items, entities and textures**
   - Add 1.18 block/item IDs and behavior, including deepslate variants, tuff, calcite, amethyst geodes, copper, moss, azalea, dripstone, powder snow and sculk-free 1.18-compatible content.
   - Add lush cave and dripstone cave vegetation/decoration.
   - Add axolotl, goat and glow squid only if their entity behavior fits the memory/CPU budget.
   - Use original or properly licensed assets. Existing Minecraft 1.8.8 textures are Mojang property and are not covered by this repository's GPL license; do not copy later Minecraft assets into a distributable build without permission.

5. **Validation and release**
   - Run host unit tests and generator reference tests.
   - Add deterministic seed fixtures for surface height, cave samples, biome samples and ore layers.
   - Build the standalone NWA and run `nwlink nwa-bin --ram-length 153676`.
   - Check the resulting file size, RAM use, startup, save/load, all dimensions and gameplay on a NumWorks device or emulator.
   - Only publish a release artifact after these checks pass.

## Current status

This commit only records the verified baseline and implementation plan. It does not claim that any 1.18 gameplay code or NWA binary has been produced.
