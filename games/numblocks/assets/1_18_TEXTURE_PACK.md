# NumBlocks 1.18 texture integration

This folder defines the texture-pack interface for the standalone NumBlocks target. It intentionally contains no Mojang-owned texture pixels.

## Asset policy

Minecraft Java resource-pack textures are copyrighted assets. The NumBlocks repository's GPL license does not grant permission to redistribute Mojang's textures. The build should therefore:
- accept a resource pack supplied by the user, where the user has the rights to use it;
- use original replacement artwork for any assets committed to this repository;
- never scrape or commit Minecraft client JAR assets or unofficial ripped texture bundles.

## Proposed compact atlas

Use nearest-neighbour sampling and a single indexed/RGB565 atlas to reduce flash and RAM use. Keep the atlas dimensions power-of-two where the renderer benefits, and generate a C header from the source atlas during the asset build.

Logical groups needed for an 1.18-inspired pack:

- terrain: stone, deepslate, cobbled deepslate, tuff, calcite, dirt, grass, gravel, sand, clay, ores, bedrock;
- cave decoration: moss, rooted dirt, azalea, flowering azalea, spore blossom, glow lichen, dripstone, pointed dripstone;
- geodes: amethyst blocks, budding amethyst, all crystal growth stages, calcite and smooth basalt;
- overworld: logs, leaves, planks, flowers, crops, water and lava;
- items: raw/cooked metals, copper ingots, spyglass, amethyst shard, glow ink sac;
- entities: axolotl, goat, glow squid, existing animals.

## Runtime fallback

Missing pack entries must map to the existing NumBlocks texture for the nearest equivalent block. Unknown entries must never index outside the atlas. The pack loader should validate dimensions, entry count and byte length before exposing the atlas to the renderer.

## Status

This is an integration specification only. No Minecraft textures are included. User-supplied licensed resource-pack assets still need conversion into the game's atlas format and device-size testing.
