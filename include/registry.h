#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
This header is a source of truth for everything that exists in Minecraft Beta 1.7.3 (we hope so...)
Materials, all 97 blocks (0..96), items (256..359) and music discs (2256..2257), mining math,
crafting recipes, and furnace smelting/fuel live here as read-only static data behind a C11 ABI

No heap allocations, NO disk I/O, NO world state... just fast O(1) lookups that Physics,
World generation, Renderer, World simulation, Entities, and Network can all trust without duplicating a single number

The prefix rg_ stands for "Registry" acting as a uniform namespace to prevent symbol collisions...
We hope you find this file useful, whether in the context of this repository or for the game in general... Thank you
*/

#ifdef __cplusplus
extern "C" {
#endif

enum {
    RG_BLOCK_MAX_ID    = 96,   // 0 (Air) .. 96 (Trapdoor), including Locked Chest (95)
    RG_BLOCK_COUNT     = 97,
    RG_ITEM_FIRST_ID   = 256,  // 256 (Iron Shovel) .. 359 (Shears)
    RG_ITEM_LAST_ID    = 359,
    RG_RECORD_FIRST_ID = 2256, // 2256 (13), 2257 (cat)
    RG_RECORD_LAST_ID  = 2257,
    RG_META_ANY        = -1,   // Wildcard metadata used in crafting/smelting recipes
    RG_TEX_NONE        = -1    // No terrain/item atlas tile (e.g. Air, Moving Piston)
};

typedef enum rg_face {
    RG_FACE_NEG_Y = 0, // Bottom
    RG_FACE_POS_Y = 1, // Top
    RG_FACE_NEG_Z = 2, // North
    RG_FACE_POS_Z = 3, // South
    RG_FACE_NEG_X = 4, // West
    RG_FACE_POS_X = 5  // East
} rg_face;

typedef enum rg_piston_reaction {
    RG_PISTON_PUSH  = 0, // Normal push/pull
    RG_PISTON_BREAK = 1, // Drops as item when pushed
    RG_PISTON_BLOCK = 2  // Immovable
} rg_piston_reaction;

typedef enum rg_material_id {
    RG_MAT_AIR = 0,
    RG_MAT_GRASS,
    RG_MAT_GROUND,
    RG_MAT_WOOD,
    RG_MAT_ROCK,
    RG_MAT_IRON,
    RG_MAT_WATER,
    RG_MAT_LAVA,
    RG_MAT_LEAVES,
    RG_MAT_PLANTS,
    RG_MAT_SPONGE,
    RG_MAT_CLOTH,
    RG_MAT_FIRE,
    RG_MAT_SAND,
    RG_MAT_CIRCUITS,
    RG_MAT_GLASS,
    RG_MAT_TNT,
    RG_MAT_CORAL,
    RG_MAT_ICE,
    RG_MAT_SNOW_LAYER,
    RG_MAT_BUILT_SNOW,
    RG_MAT_CACTUS,
    RG_MAT_CLAY,
    RG_MAT_PUMPKIN,
    RG_MAT_PORTAL,
    RG_MAT_CAKE,
    RG_MAT_WEB,
    RG_MAT_PISTON,
    RG_MAT_COUNT
} rg_material_id;

typedef enum rg_render_shape {
    RG_SHAPE_NONE            = -1, // Invisible 
    RG_SHAPE_CUBE            = 0,  // Standard full or bounded cube
    RG_SHAPE_CROSS           = 1,  // Crossed quads
    RG_SHAPE_TORCH           = 2,  // Torch / Redstone Torch
    RG_SHAPE_FIRE            = 3,  // Fire
    RG_SHAPE_FLUID           = 4,  // Water / Lava
    RG_SHAPE_REDSTONE_WIRE   = 5,  // Redstone Dust
    RG_SHAPE_CROPS           = 6,  // Wheat
    RG_SHAPE_DOOR            = 7,  // Wood / Iron Door
    RG_SHAPE_LADDER          = 8,  // Ladder
    RG_SHAPE_RAIL            = 9,  // Rail / Powered Rail / Detector Rail
    RG_SHAPE_STAIRS          = 10, // Wood / Cobblestone Stairs
    RG_SHAPE_FENCE           = 11, // Fence
    RG_SHAPE_LEVER           = 12, // Lever
    RG_SHAPE_CACTUS          = 13, // Cactus
    RG_SHAPE_BED             = 14, // Bed
    RG_SHAPE_REPEATER        = 15, // Redstone Repeater
    RG_SHAPE_PISTON_BASE     = 16, // Piston / Sticky Piston Base
    RG_SHAPE_PISTON_HEAD     = 17  // Piston Extension Head
} rg_render_shape;

typedef enum rg_step_sound {
    RG_SOUND_NONE = 0,
    RG_SOUND_STONE,
    RG_SOUND_WOOD,
    RG_SOUND_GRAVEL,
    RG_SOUND_GRASS,
    RG_SOUND_METAL,
    RG_SOUND_GLASS,
    RG_SOUND_CLOTH,
    RG_SOUND_SAND
} rg_step_sound;

typedef enum rg_tool_kind {
    RG_TOOL_NONE = 0,
    RG_TOOL_PICKAXE,
    RG_TOOL_SHOVEL,
    RG_TOOL_AXE,
    RG_TOOL_SWORD,
    RG_TOOL_HOE,
    RG_TOOL_SHEARS
} rg_tool_kind;

typedef enum rg_tool_tier {
    RG_TIER_NONE    = 0,
    RG_TIER_WOOD    = 1,
    RG_TIER_STONE   = 2,
    RG_TIER_IRON    = 3,
    RG_TIER_DIAMOND = 4,
    RG_TIER_GOLD    = 5
} rg_tool_tier;

typedef enum rg_armor_slot {
    RG_ARMOR_NONE       = 0,
    RG_ARMOR_HELMET     = 1,
    RG_ARMOR_CHESTPLATE = 2,
    RG_ARMOR_LEGGINGS   = 3,
    RG_ARMOR_BOOTS      = 4
} rg_armor_slot;

typedef enum rg_block_flags {
    RG_BF_NONE             = 0,
    RG_BF_OPAQUE_CUBE      = 1u << 0,  // Full 1x1x1 light-occluding cube
    RG_BF_SOLID            = 1u << 1,  // Has collision / solid support
    RG_BF_LIQUID           = 1u << 2,  // Water or Lava
    RG_BF_REPLACEABLE      = 1u << 3,  // Overwritten when placing another block
    RG_BF_GRAVITY          = 1u << 4,  // Falls when unsupported
    RG_BF_RANDOM_TICK      = 1u << 5,  // Receives random world ticks
    RG_BF_TILE_ENTITY      = 1u << 6,  // Owns a block entity
    RG_BF_REDSTONE_SOURCE  = 1u << 7,  // Can emit redstone power
    RG_BF_BIOME_GRASS_TINT = 1u << 8,  // Tinted by...
    RG_BF_BIOME_LEAF_TINT  = 1u << 9,  // Tinted by... 
    RG_BF_CLIMBABLE        = 1u << 10, // Climbable surface
    RG_BF_SLOW_MOTION      = 1u << 11, // Slows entity movement
    RG_BF_TRANSLUCENT      = 1u << 12  // Alpha-blended render pass
} rg_block_flags;

typedef struct rg_aabb {
    float min_x, min_y, min_z;
    float max_x, max_y, max_z;
} rg_aabb;

typedef struct rg_material_def {
    rg_material_id     id;
    const char*        name;
    bool               is_solid;
    bool               blocks_light;
    bool               blocks_motion;
    bool               is_liquid;
    bool               is_flammable;
    bool               is_replaceable;
    bool               requires_tool;
    rg_piston_reaction piston_reaction;
} rg_material_def;

typedef struct rg_block_def {
    uint8_t         id;
    const char*     name_key;
    rg_material_id  material;
    rg_render_shape render_shape;
    rg_step_sound   step_sound;
    uint32_t        flags;
    float           hardness;
    float           blast_resistance;
    float           slipperiness;
    uint8_t         light_emission;
    uint8_t         light_opacity;
    uint8_t         fire_encouragement;
    uint8_t         fire_flammability;
    int16_t         base_texture;
    rg_tool_kind    preferred_tool;
    rg_tool_tier    min_harvest_tier;
    rg_aabb         bounds;
} rg_block_def;

typedef struct rg_item_def {
    uint16_t      id;
    const char*   name_key;
    uint8_t       max_stack_size;
    uint16_t      max_damage;
    int16_t       base_icon;
    bool          has_subtypes;
    bool          is_full_3d;
    rg_tool_kind  tool_kind;
    rg_tool_tier  tool_tier;
    float         tool_efficiency;
    uint8_t       attack_damage;
    rg_armor_slot armor_slot;
    uint8_t       armor_points;
    uint8_t       heal_amount;
    bool          wolf_favorite;
    uint16_t      container_item_id;
} rg_item_def;

typedef struct rg_stack {
    uint16_t id;     // 0 means empty slot
    int16_t  meta;   // Damage/subtype, or RG_META_ANY (-1) in recipe patterns
    uint8_t  count;  // 0 means empty slot
} rg_stack;

typedef struct rg_craft_grid {
    uint8_t  width;     // 2 or 3
    uint8_t  height;    // 2 or 3
    rg_stack slots[9];
} rg_craft_grid;

typedef struct rg_recipe_view {
    bool     is_shapeless;
    uint8_t  width;
    uint8_t  height;
    uint8_t  input_count;
    rg_stack inputs[9];
    rg_stack output;
} rg_recipe_view;

typedef struct rg_smelt_view {
    uint16_t input_id;
    int16_t  input_meta;
    rg_stack output;
} rg_smelt_view;

const rg_material_def* rg_material_get(rg_material_id id); // <- returns static definition for a material, or NULL if out of range
const char*            rg_material_name(rg_material_id id); // <- returns ASCII name of a material, or "" if invalid

bool                rg_block_exists(uint16_t id); // <- returns true if id is a valid b1.7.3 block (0..96)
const rg_block_def* rg_block_get(uint16_t id); // <- returns static block definition for id (0..96), or NULL if invalid
int32_t             rg_block_find_by_name(const char* name_key); // <- looks up block id by translation key, or -1 if not found
int16_t             rg_block_texture(uint16_t id, uint8_t meta, rg_face face); // <- resolves terrain.png tile index (0..255) for block/meta/face, or RG_TEX_NONE
bool                rg_block_collision_box(uint16_t id, uint8_t meta, rg_aabb* out_box); // <- computes state-dependent physical collision AABB (fence=1.5, soul sand=0.875); false for pass-through blocks
bool                rg_block_selection_box(uint16_t id, uint8_t meta, rg_aabb* out_box); // <- computes state-dependent visual/raycast AABB (slabs, doors, torches, rails...); false for air/liquids
bool                rg_block_drop(uint16_t id, uint8_t meta, uint32_t rng_u32, rg_stack* out_drop); // <- computes loot drop using caller RNG; returns false if block drops nothing
bool                rg_block_is_solid(uint16_t id); // <- fast check for RG_BF_SOLID
bool                rg_block_is_opaque(uint16_t id); // <- fast check for RG_BF_OPAQUE_CUBE
bool                rg_block_is_flammable(uint16_t id); // <- returns true if fire_encouragement > 0 or material is flammable

bool               rg_item_exists(uint16_t id); // <- returns true if id is a valid block-item, tool/item (256..359), or record (2256..2257)
const rg_item_def* rg_item_get(uint16_t id); // <- returns static item definition for any valid item or block-item id, or NULL
int32_t            rg_item_find_by_name(const char* name_key); // <- looks up item id by translation key, or -1 if not found
int16_t            rg_item_icon(uint16_t id, int16_t meta); // <- resolves gui/items.png icon index (0..255) accounting for dye/coal/meta, or RG_TEX_NONE
uint8_t            rg_item_max_stack(uint16_t id); // <- returns max stack size (1, 16, or 64), or 0 if invalid
uint16_t           rg_item_max_damage(uint16_t id); // <- returns max durability (0 if non-damageable or invalid)
bool               rg_item_is_block(uint16_t id); // <- returns true if id corresponds to a placeable block (1..96)

bool    rg_can_harvest(uint16_t block_id, uint16_t tool_id); // <- returns true if breaking block_id with tool_id yields drops under b1.7.3 rules
float   rg_mining_speed(uint16_t block_id, uint16_t tool_id, bool in_water, bool on_ground); // <- computes b1.7.3 dig speed multiplier including tool, water, and airborne penalties
int32_t rg_break_ticks(uint16_t block_id, uint16_t tool_id, bool in_water, bool on_ground); // <- returns exact ticks to break block (0 = instant, -1 = unbreakable)

bool                  rg_craft_match(const rg_craft_grid* grid, rg_stack* out_result, int32_t* out_recipe_idx); // <- matches a 2x2 or 3x3 grid against shaped (with offset/mirror) & shapeless recipes
size_t                rg_recipe_count(void); // <- returns total number of registered b1.7.3 crafting recipes
const rg_recipe_view* rg_recipe_get(size_t index); // <- returns static read-only recipe descriptor at index, or NULL if out of range

bool                 rg_smelt_match(const rg_stack* input, rg_stack* out_result); // <- checks if input stack can be smelted and writes output stack
size_t               rg_smelt_count(void); // <- returns total number of registered smelting recipes
const rg_smelt_view* rg_smelt_get(size_t index); // <- returns static smelting recipe descriptor at index, or NULL if out of range
uint32_t             rg_fuel_burn_ticks(uint16_t item_id); // <- returns furnace burn duration in ticks (0 if not a valid fuel)

#ifdef __cplusplus
}
#endif