#include "internal.hpp"

#include <cstddef>

namespace rg {
namespace {

constexpr uint32_t kOpaqueSolid = static_cast<uint32_t>(RG_BF_OPAQUE_CUBE | RG_BF_SOLID);
constexpr uint32_t kSolidOnly   = static_cast<uint32_t>(RG_BF_SOLID);

constexpr rg_block_def make_block(
    uint8_t         id,
    const char*     name_key,
    rg_material_id  material,
    rg_render_shape render_shape,
    rg_step_sound   step_sound,
    uint32_t        flags,
    float           hardness,
    float           blast_resistance,
    int16_t         base_texture,
    rg_tool_kind    preferred_tool   = RG_TOOL_NONE,
    rg_tool_tier    min_harvest_tier = RG_TIER_NONE,
    uint8_t         light_emission   = 0u,
    uint8_t         light_opacity    = 0u,
    uint8_t         fire_enc         = 0u,
    uint8_t         fire_flam        = 0u,
    float           slipperiness     = 0.6f,
    rg_aabb         bounds           = full_box()
) noexcept {
    const uint8_t eff_opacity = (light_opacity != 0u)
        ? light_opacity
        : ((flags & RG_BF_OPAQUE_CUBE) != 0u ? static_cast<uint8_t>(255u) : static_cast<uint8_t>(0u));
    return rg_block_def{
        id,
        name_key,
        material,
        render_shape,
        step_sound,
        flags,
        hardness,
        blast_resistance,
        slipperiness,
        light_emission,
        eff_opacity,
        fire_enc,
        fire_flam,
        base_texture,
        preferred_tool,
        min_harvest_tier,
        bounds
    };
}

static constexpr int16_t kTexNone = static_cast<int16_t>(RG_TEX_NONE);

// All 97 Beta 1.7.3 blocks (0..96) indexed directly by block ID.
static constexpr std::array<rg_block_def, RG_BLOCK_COUNT> kBlocks = {{
    make_block(0,  "tile.air",                RG_MAT_AIR,        RG_SHAPE_NONE,          RG_SOUND_NONE,   RG_BF_REPLACEABLE,                                          0.0f,   0.0f,       kTexNone, RG_TOOL_NONE, RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, empty_box()),
    make_block(1,  "tile.stone",              RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               1.5f,   10.0f,      1,   RG_TOOL_PICKAXE, RG_TIER_WOOD),
    make_block(2,  "tile.grass",              RG_MAT_GRASS,      RG_SHAPE_CUBE,          RG_SOUND_GRASS,  kOpaqueSolid | RG_BF_RANDOM_TICK | RG_BF_BIOME_GRASS_TINT,    0.6f,   0.6f,       3,   RG_TOOL_SHOVEL),
    make_block(3,  "tile.dirt",               RG_MAT_GROUND,     RG_SHAPE_CUBE,          RG_SOUND_GRAVEL, kOpaqueSolid,                                               0.5f,   0.5f,       2,   RG_TOOL_SHOVEL),
    make_block(4,  "tile.stonebrick",         RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               2.0f,   10.0f,      16,  RG_TOOL_PICKAXE, RG_TIER_WOOD),
    make_block(5,  "tile.wood",               RG_MAT_WOOD,       RG_SHAPE_CUBE,          RG_SOUND_WOOD,   kOpaqueSolid,                                               2.0f,   5.0f,       4,   RG_TOOL_AXE,     RG_TIER_NONE, 0u, 0u, 5u, 20u),
    make_block(6,  "tile.sapling",            RG_MAT_PLANTS,     RG_SHAPE_CROSS,         RG_SOUND_GRASS,  RG_BF_RANDOM_TICK,                                          0.0f,   0.0f,       15,  RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(1.6f, 0.0f, 1.6f, 14.4f, 12.8f, 14.4f)),
    make_block(7,  "tile.bedrock",            RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                              -1.0f,   6000000.0f, 17),
    make_block(8,  "tile.water",              RG_MAT_WATER,      RG_SHAPE_FLUID,         RG_SOUND_NONE,   RG_BF_LIQUID | RG_BF_REPLACEABLE | RG_BF_TRANSLUCENT,         100.0f, 500.0f,     205, RG_TOOL_NONE,    RG_TIER_NONE, 0u, 3u),
    make_block(9,  "tile.water_still",        RG_MAT_WATER,      RG_SHAPE_FLUID,         RG_SOUND_NONE,   RG_BF_LIQUID | RG_BF_REPLACEABLE | RG_BF_TRANSLUCENT,         100.0f, 500.0f,     205, RG_TOOL_NONE,    RG_TIER_NONE, 0u, 3u),
    make_block(10, "tile.lava",               RG_MAT_LAVA,       RG_SHAPE_FLUID,         RG_SOUND_NONE,   RG_BF_LIQUID | RG_BF_REPLACEABLE | RG_BF_RANDOM_TICK,         0.0f,   0.0f,       237, RG_TOOL_NONE,    RG_TIER_NONE, 15u),
    make_block(11, "tile.lava_still",         RG_MAT_LAVA,       RG_SHAPE_FLUID,         RG_SOUND_NONE,   RG_BF_LIQUID | RG_BF_REPLACEABLE | RG_BF_RANDOM_TICK,         100.0f, 500.0f,     237, RG_TOOL_NONE,    RG_TIER_NONE, 15u),
    make_block(12, "tile.sand",               RG_MAT_SAND,       RG_SHAPE_CUBE,          RG_SOUND_SAND,   kOpaqueSolid | RG_BF_GRAVITY,                               0.5f,   0.5f,       18,  RG_TOOL_SHOVEL),
    make_block(13, "tile.gravel",             RG_MAT_SAND,       RG_SHAPE_CUBE,          RG_SOUND_GRAVEL, kOpaqueSolid | RG_BF_GRAVITY,                               0.6f,   0.6f,       19,  RG_TOOL_SHOVEL),
    make_block(14, "tile.oreGold",            RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               3.0f,   5.0f,       32,  RG_TOOL_PICKAXE, RG_TIER_IRON),
    make_block(15, "tile.oreIron",            RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               3.0f,   5.0f,       33,  RG_TOOL_PICKAXE, RG_TIER_STONE),
    make_block(16, "tile.oreCoal",            RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               3.0f,   5.0f,       34,  RG_TOOL_PICKAXE, RG_TIER_WOOD),
    make_block(17, "tile.log",                RG_MAT_WOOD,       RG_SHAPE_CUBE,          RG_SOUND_WOOD,   kOpaqueSolid,                                               2.0f,   2.0f,       20,  RG_TOOL_AXE,     RG_TIER_NONE, 0u, 0u, 5u, 5u),
    make_block(18, "tile.leaves",             RG_MAT_LEAVES,     RG_SHAPE_CUBE,          RG_SOUND_GRASS,  kSolidOnly | RG_BF_RANDOM_TICK | RG_BF_BIOME_LEAF_TINT,       0.2f,   0.2f,       52,  RG_TOOL_SHEARS,  RG_TIER_NONE, 0u, 1u, 30u, 60u),
    make_block(19, "tile.sponge",             RG_MAT_SPONGE,     RG_SHAPE_CUBE,          RG_SOUND_GRASS,  kOpaqueSolid,                                               0.6f,   0.6f,       48),
    make_block(20, "tile.glass",              RG_MAT_GLASS,      RG_SHAPE_CUBE,          RG_SOUND_GLASS,  kSolidOnly,                                                 0.3f,   0.3f,       49),
    make_block(21, "tile.oreLapis",           RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               3.0f,   5.0f,       160, RG_TOOL_PICKAXE, RG_TIER_STONE),
    make_block(22, "tile.blockLapis",         RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               3.0f,   5.0f,       144, RG_TOOL_PICKAXE, RG_TIER_STONE),
    make_block(23, "tile.dispenser",          RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid | RG_BF_TILE_ENTITY,                           3.5f,   3.5f,       46,  RG_TOOL_PICKAXE, RG_TIER_WOOD),
    make_block(24, "tile.sandStone",          RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               0.8f,   0.8f,       192, RG_TOOL_PICKAXE, RG_TIER_WOOD),
    make_block(25, "tile.musicBlock",         RG_MAT_WOOD,       RG_SHAPE_CUBE,          RG_SOUND_WOOD,   kOpaqueSolid | RG_BF_TILE_ENTITY,                           0.8f,   0.8f,       74,  RG_TOOL_AXE),
    make_block(26, "tile.bed",                RG_MAT_CLOTH,      RG_SHAPE_BED,           RG_SOUND_WOOD,   kSolidOnly,                                                 0.2f,   0.2f,       134, RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 9.0f, 16.0f)),
    make_block(27, "tile.goldenRail",         RG_MAT_CIRCUITS,   RG_SHAPE_RAIL,          RG_SOUND_METAL,  RG_BF_NONE,                                                 0.7f,   0.7f,       163, RG_TOOL_PICKAXE, RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 2.0f, 16.0f)),
    make_block(28, "tile.detectorRail",       RG_MAT_CIRCUITS,   RG_SHAPE_RAIL,          RG_SOUND_METAL,  RG_BF_REDSTONE_SOURCE,                                      0.7f,   0.7f,       195, RG_TOOL_PICKAXE, RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 2.0f, 16.0f)),
    make_block(29, "tile.pistonStickyBase",   RG_MAT_PISTON,     RG_SHAPE_PISTON_BASE,   RG_SOUND_STONE,  kSolidOnly,                                                 0.5f,   0.5f,       106, RG_TOOL_PICKAXE),
    make_block(30, "tile.web",                RG_MAT_WEB,        RG_SHAPE_CROSS,         RG_SOUND_CLOTH,  RG_BF_SLOW_MOTION,                                          4.0f,   4.0f,       11,  RG_TOOL_SWORD,   RG_TIER_WOOD, 0u, 1u),
    make_block(31, "tile.tallgrass",          RG_MAT_PLANTS,     RG_SHAPE_CROSS,         RG_SOUND_GRASS,  RG_BF_REPLACEABLE | RG_BF_BIOME_GRASS_TINT,                 0.0f,   0.0f,       39,  RG_TOOL_SHEARS,  RG_TIER_NONE, 0u, 0u, 60u, 100u, 0.6f, pixel_box(1.6f, 0.0f, 1.6f, 14.4f, 12.8f, 14.4f)),
    make_block(32, "tile.deadbush",           RG_MAT_PLANTS,     RG_SHAPE_CROSS,         RG_SOUND_GRASS,  RG_BF_REPLACEABLE,                                          0.0f,   0.0f,       55,  RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(1.6f, 0.0f, 1.6f, 14.4f, 12.8f, 14.4f)),
    make_block(33, "tile.pistonBase",         RG_MAT_PISTON,     RG_SHAPE_PISTON_BASE,   RG_SOUND_STONE,  kSolidOnly,                                                 0.5f,   0.5f,       107, RG_TOOL_PICKAXE),
    make_block(34, "tile.pistonHead",         RG_MAT_PISTON,     RG_SHAPE_PISTON_HEAD,   RG_SOUND_STONE,  kSolidOnly,                                                 0.5f,   0.5f,       107, RG_TOOL_PICKAXE),
    make_block(35, "tile.cloth",              RG_MAT_CLOTH,      RG_SHAPE_CUBE,          RG_SOUND_CLOTH,  kOpaqueSolid,                                               0.8f,   0.8f,       64,  RG_TOOL_SHEARS,  RG_TIER_NONE, 0u, 0u, 30u, 60u),
    make_block(36, "tile.pistonMoving",       RG_MAT_PISTON,     RG_SHAPE_NONE,          RG_SOUND_STONE,  RG_BF_TILE_ENTITY,                                         -1.0f,   0.0f,       kTexNone, RG_TOOL_NONE, RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, empty_box()),
    make_block(37, "tile.flower",             RG_MAT_PLANTS,     RG_SHAPE_CROSS,         RG_SOUND_GRASS,  RG_BF_RANDOM_TICK,                                          0.0f,   0.0f,       13,  RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(4.8f, 0.0f, 4.8f, 11.2f, 9.6f, 11.2f)),
    make_block(38, "tile.rose",               RG_MAT_PLANTS,     RG_SHAPE_CROSS,         RG_SOUND_GRASS,  RG_BF_RANDOM_TICK,                                          0.0f,   0.0f,       12,  RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(4.8f, 0.0f, 4.8f, 11.2f, 9.6f, 11.2f)),
    make_block(39, "tile.mushroom",           RG_MAT_PLANTS,     RG_SHAPE_CROSS,         RG_SOUND_GRASS,  RG_BF_RANDOM_TICK,                                          0.0f,   0.0f,       29,  RG_TOOL_NONE,    RG_TIER_NONE, 1u, 0u, 0u, 0u, 0.6f, pixel_box(4.8f, 0.0f, 4.8f, 11.2f, 6.4f, 11.2f)),
    make_block(40, "tile.mushroom_red",       RG_MAT_PLANTS,     RG_SHAPE_CROSS,         RG_SOUND_GRASS,  RG_BF_RANDOM_TICK,                                          0.0f,   0.0f,       28,  RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(4.8f, 0.0f, 4.8f, 11.2f, 6.4f, 11.2f)),
    make_block(41, "tile.blockGold",          RG_MAT_IRON,       RG_SHAPE_CUBE,          RG_SOUND_METAL,  kOpaqueSolid,                                               3.0f,   10.0f,      23,  RG_TOOL_PICKAXE, RG_TIER_IRON),
    make_block(42, "tile.blockIron",          RG_MAT_IRON,       RG_SHAPE_CUBE,          RG_SOUND_METAL,  kOpaqueSolid,                                               5.0f,   10.0f,      22,  RG_TOOL_PICKAXE, RG_TIER_STONE),
    make_block(43, "tile.stoneSlabDouble",    RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               2.0f,   10.0f,      6,   RG_TOOL_PICKAXE, RG_TIER_WOOD),
    make_block(44, "tile.stoneSlab",          RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kSolidOnly,                                                 2.0f,   10.0f,      6,   RG_TOOL_PICKAXE, RG_TIER_WOOD, 0u, 0u, 0u, 0u, 0.6f, make_box(0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 1.0f)),
    make_block(45, "tile.brick",              RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               2.0f,   10.0f,      7,   RG_TOOL_PICKAXE, RG_TIER_WOOD),
    make_block(46, "tile.tnt",                RG_MAT_TNT,        RG_SHAPE_CUBE,          RG_SOUND_GRASS,  kOpaqueSolid,                                               0.0f,   0.0f,       8,   RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 15u, 100u),
    make_block(47, "tile.bookshelf",          RG_MAT_WOOD,       RG_SHAPE_CUBE,          RG_SOUND_WOOD,   kOpaqueSolid,                                               1.5f,   1.5f,       35,  RG_TOOL_AXE,     RG_TIER_NONE, 0u, 0u, 30u, 20u),
    make_block(48, "tile.stoneMoss",          RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               2.0f,   10.0f,      36,  RG_TOOL_PICKAXE, RG_TIER_WOOD),
    make_block(49, "tile.obsidian",           RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                              10.0f,   2000.0f,    37,  RG_TOOL_PICKAXE, RG_TIER_DIAMOND),
    make_block(50, "tile.torch",              RG_MAT_CIRCUITS,   RG_SHAPE_TORCH,         RG_SOUND_WOOD,   RG_BF_NONE,                                                 0.0f,   0.0f,       80,  RG_TOOL_NONE,    RG_TIER_NONE, 14u, 0u, 0u, 0u, 0.6f, make_box(0.4f, 0.0f, 0.4f, 0.6f, 0.6f, 0.6f)),
    make_block(51, "tile.fire",               RG_MAT_FIRE,       RG_SHAPE_FIRE,          RG_SOUND_WOOD,   RG_BF_REPLACEABLE | RG_BF_RANDOM_TICK,                      0.0f,   0.0f,       31,  RG_TOOL_NONE,    RG_TIER_NONE, 15u),
    make_block(52, "tile.mobSpawner",         RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_METAL,  kSolidOnly | RG_BF_TILE_ENTITY,                             5.0f,   5.0f,       65,  RG_TOOL_PICKAXE, RG_TIER_WOOD),
    make_block(53, "tile.stairsWood",         RG_MAT_WOOD,       RG_SHAPE_STAIRS,        RG_SOUND_WOOD,   kSolidOnly,                                                 2.0f,   5.0f,       4,   RG_TOOL_AXE,     RG_TIER_NONE, 0u, 0u, 5u, 20u),
    make_block(54, "tile.chest",              RG_MAT_WOOD,       RG_SHAPE_CUBE,          RG_SOUND_WOOD,   kOpaqueSolid | RG_BF_TILE_ENTITY,                           2.5f,   2.5f,       26,  RG_TOOL_AXE),
    make_block(55, "tile.redstoneDust",       RG_MAT_CIRCUITS,   RG_SHAPE_REDSTONE_WIRE, RG_SOUND_STONE,  RG_BF_REDSTONE_SOURCE,                                      0.0f,   0.0f,       164, RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 1.0f, 16.0f)),
    make_block(56, "tile.oreDiamond",         RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               3.0f,   5.0f,       50,  RG_TOOL_PICKAXE, RG_TIER_IRON),
    make_block(57, "tile.blockDiamond",       RG_MAT_IRON,       RG_SHAPE_CUBE,          RG_SOUND_METAL,  kOpaqueSolid,                                               5.0f,   10.0f,      24,  RG_TOOL_PICKAXE, RG_TIER_IRON),
    make_block(58, "tile.workbench",          RG_MAT_WOOD,       RG_SHAPE_CUBE,          RG_SOUND_WOOD,   kOpaqueSolid,                                               2.5f,   2.5f,       59,  RG_TOOL_AXE),
    make_block(59, "tile.crops",              RG_MAT_PLANTS,     RG_SHAPE_CROPS,         RG_SOUND_GRASS,  RG_BF_RANDOM_TICK,                                          0.0f,   0.0f,       88,  RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 4.0f, 16.0f)),
    make_block(60, "tile.farmland",           RG_MAT_GROUND,     RG_SHAPE_CUBE,          RG_SOUND_GRAVEL, kSolidOnly | RG_BF_RANDOM_TICK,                             0.6f,   0.6f,       87,  RG_TOOL_SHOVEL,  RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 15.0f, 16.0f)),
    make_block(61, "tile.furnace",            RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid | RG_BF_TILE_ENTITY,                           3.5f,   3.5f,       45,  RG_TOOL_PICKAXE, RG_TIER_WOOD),
    make_block(62, "tile.furnace_lit",        RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid | RG_BF_TILE_ENTITY,                           3.5f,   3.5f,       45,  RG_TOOL_PICKAXE, RG_TIER_WOOD, 13u),
    make_block(63, "tile.sign",               RG_MAT_WOOD,       RG_SHAPE_CUBE,          RG_SOUND_WOOD,   RG_BF_TILE_ENTITY,                                          1.0f,   1.0f,       4,   RG_TOOL_AXE,     RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, make_box(0.25f, 0.0f, 0.25f, 0.75f, 1.0f, 0.75f)),
    make_block(64, "tile.doorWood",           RG_MAT_WOOD,       RG_SHAPE_DOOR,          RG_SOUND_WOOD,   kSolidOnly,                                                 3.0f,   3.0f,       97,  RG_TOOL_AXE,     RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 0.0f, 3.0f, 16.0f, 16.0f)),
    make_block(65, "tile.ladder",             RG_MAT_CIRCUITS,   RG_SHAPE_LADDER,        RG_SOUND_WOOD,   kSolidOnly | RG_BF_CLIMBABLE,                               0.4f,   0.4f,       83,  RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 14.0f, 16.0f, 16.0f, 16.0f)),
    make_block(66, "tile.rail",               RG_MAT_CIRCUITS,   RG_SHAPE_RAIL,          RG_SOUND_METAL,  RG_BF_NONE,                                                 0.7f,   0.7f,       128, RG_TOOL_PICKAXE, RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 2.0f, 16.0f)),
    make_block(67, "tile.stairsStone",        RG_MAT_ROCK,       RG_SHAPE_STAIRS,        RG_SOUND_STONE,  kSolidOnly,                                                 2.0f,   10.0f,      16,  RG_TOOL_PICKAXE, RG_TIER_WOOD),
    make_block(68, "tile.sign_wall",          RG_MAT_WOOD,       RG_SHAPE_CUBE,          RG_SOUND_WOOD,   RG_BF_TILE_ENTITY,                                          1.0f,   1.0f,       4,   RG_TOOL_AXE,     RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, make_box(0.0f, 0.28125f, 0.875f, 1.0f, 0.78125f, 1.0f)),
    make_block(69, "tile.lever",              RG_MAT_CIRCUITS,   RG_SHAPE_LEVER,         RG_SOUND_WOOD,   RG_BF_REDSTONE_SOURCE,                                      0.5f,   0.5f,       96,  RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, make_box(0.25f, 0.0f, 0.25f, 0.75f, 0.6f, 0.75f)),
    make_block(70, "tile.pressurePlate",      RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  RG_BF_REDSTONE_SOURCE,                                      0.5f,   0.5f,       1,   RG_TOOL_PICKAXE, RG_TIER_WOOD, 0u, 0u, 0u, 0u, 0.6f, pixel_box(1.0f, 0.0f, 1.0f, 15.0f, 1.0f, 15.0f)),
    make_block(71, "tile.doorIron",           RG_MAT_IRON,       RG_SHAPE_DOOR,          RG_SOUND_METAL,  kSolidOnly,                                                 5.0f,   5.0f,       98,  RG_TOOL_PICKAXE, RG_TIER_WOOD, 0u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 0.0f, 3.0f, 16.0f, 16.0f)),
    make_block(72, "tile.pressurePlate_wood", RG_MAT_WOOD,       RG_SHAPE_CUBE,          RG_SOUND_WOOD,   RG_BF_REDSTONE_SOURCE,                                      0.5f,   0.5f,       4,   RG_TOOL_AXE,     RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(1.0f, 0.0f, 1.0f, 15.0f, 1.0f, 15.0f)),
    make_block(73, "tile.oreRedstone",        RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               3.0f,   5.0f,       51,  RG_TOOL_PICKAXE, RG_TIER_IRON),
    make_block(74, "tile.oreRedstone_lit",    RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid | RG_BF_RANDOM_TICK,                           3.0f,   5.0f,       51,  RG_TOOL_PICKAXE, RG_TIER_IRON, 9u),
    make_block(75, "tile.notGate_off",        RG_MAT_CIRCUITS,   RG_SHAPE_TORCH,         RG_SOUND_WOOD,   RG_BF_RANDOM_TICK | RG_BF_REDSTONE_SOURCE,                  0.0f,   0.0f,       115, RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, make_box(0.4f, 0.0f, 0.4f, 0.6f, 0.6f, 0.6f)),
    make_block(76, "tile.notGate",            RG_MAT_CIRCUITS,   RG_SHAPE_TORCH,         RG_SOUND_WOOD,   RG_BF_RANDOM_TICK | RG_BF_REDSTONE_SOURCE,                  0.0f,   0.0f,       99,  RG_TOOL_NONE,    RG_TIER_NONE, 7u, 0u, 0u, 0u, 0.6f, make_box(0.4f, 0.0f, 0.4f, 0.6f, 0.6f, 0.6f)),
    make_block(77, "tile.button",             RG_MAT_CIRCUITS,   RG_SHAPE_CUBE,          RG_SOUND_STONE,  RG_BF_REDSTONE_SOURCE,                                      0.5f,   0.5f,       1,   RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(5.0f, 6.0f, 0.0f, 11.0f, 10.0f, 2.0f)),
    make_block(78, "tile.snow",               RG_MAT_SNOW_LAYER, RG_SHAPE_CUBE,          RG_SOUND_CLOTH,  RG_BF_REPLACEABLE | RG_BF_RANDOM_TICK,                      0.1f,   0.1f,       66,  RG_TOOL_SHOVEL,  RG_TIER_WOOD, 0u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 2.0f, 16.0f)),
    make_block(79, "tile.ice",                RG_MAT_ICE,        RG_SHAPE_CUBE,          RG_SOUND_GLASS,  kSolidOnly | RG_BF_RANDOM_TICK | RG_BF_TRANSLUCENT,           0.5f,   0.5f,       67,  RG_TOOL_PICKAXE, RG_TIER_NONE, 0u, 3u, 0u, 0u, 0.98f),
    make_block(80, "tile.snowBlock",          RG_MAT_BUILT_SNOW, RG_SHAPE_CUBE,          RG_SOUND_CLOTH,  kOpaqueSolid,                                               0.2f,   0.2f,       66,  RG_TOOL_SHOVEL,  RG_TIER_WOOD),
    make_block(81, "tile.cactus",             RG_MAT_CACTUS,     RG_SHAPE_CACTUS,        RG_SOUND_CLOTH,  kSolidOnly | RG_BF_RANDOM_TICK,                             0.4f,   0.4f,       70,  RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(1.0f, 0.0f, 1.0f, 15.0f, 16.0f, 15.0f)),
    make_block(82, "tile.clay",               RG_MAT_CLAY,       RG_SHAPE_CUBE,          RG_SOUND_GRAVEL, kOpaqueSolid,                                               0.6f,   0.6f,       72,  RG_TOOL_SHOVEL),
    make_block(83, "tile.reeds",              RG_MAT_PLANTS,     RG_SHAPE_CROSS,         RG_SOUND_GRASS,  RG_BF_RANDOM_TICK,                                          0.0f,   0.0f,       73,  RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(2.0f, 0.0f, 2.0f, 14.0f, 16.0f, 14.0f)),
    make_block(84, "tile.jukebox",            RG_MAT_WOOD,       RG_SHAPE_CUBE,          RG_SOUND_WOOD,   kOpaqueSolid | RG_BF_TILE_ENTITY,                           2.0f,   10.0f,      74,  RG_TOOL_AXE),
    make_block(85, "tile.fence",              RG_MAT_WOOD,       RG_SHAPE_FENCE,         RG_SOUND_WOOD,   kSolidOnly,                                                 2.0f,   5.0f,       4,   RG_TOOL_AXE,     RG_TIER_NONE, 0u, 0u, 5u, 20u),
    make_block(86, "tile.pumpkin",            RG_MAT_PUMPKIN,    RG_SHAPE_CUBE,          RG_SOUND_WOOD,   kOpaqueSolid,                                               1.0f,   1.0f,       118, RG_TOOL_AXE),
    make_block(87, "tile.hellrock",           RG_MAT_ROCK,       RG_SHAPE_CUBE,          RG_SOUND_STONE,  kOpaqueSolid,                                               0.4f,   0.4f,       103, RG_TOOL_PICKAXE, RG_TIER_WOOD),
    make_block(88, "tile.hellsand",           RG_MAT_SAND,       RG_SHAPE_CUBE,          RG_SOUND_SAND,   kOpaqueSolid | RG_BF_SLOW_MOTION,                           0.5f,   0.5f,       104, RG_TOOL_SHOVEL),
    make_block(89, "tile.lightgem",           RG_MAT_GLASS,      RG_SHAPE_CUBE,          RG_SOUND_GLASS,  kOpaqueSolid,                                               0.3f,   0.3f,       105, RG_TOOL_NONE,    RG_TIER_NONE, 15u),
    make_block(90, "tile.portal",             RG_MAT_PORTAL,     RG_SHAPE_CUBE,          RG_SOUND_GLASS,  RG_BF_RANDOM_TICK | RG_BF_TRANSLUCENT,                     -1.0f,   0.0f,       14,  RG_TOOL_NONE,    RG_TIER_NONE, 11u, 0u, 0u, 0u, 0.6f, make_box(0.0f, 0.0f, 0.375f, 1.0f, 1.0f, 0.625f)),
    make_block(91, "tile.litpumpkin",         RG_MAT_PUMPKIN,    RG_SHAPE_CUBE,          RG_SOUND_WOOD,   kOpaqueSolid,                                               1.0f,   1.0f,       118, RG_TOOL_AXE,     RG_TIER_NONE, 15u),
    make_block(92, "tile.cake",               RG_MAT_CAKE,       RG_SHAPE_CUBE,          RG_SOUND_CLOTH,  kSolidOnly,                                                 0.5f,   0.5f,       121, RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(1.0f, 0.0f, 1.0f, 15.0f, 8.0f, 15.0f)),
    make_block(93, "tile.diode",              RG_MAT_CIRCUITS,   RG_SHAPE_REPEATER,      RG_SOUND_WOOD,   RG_BF_REDSTONE_SOURCE,                                      0.0f,   0.0f,       131, RG_TOOL_NONE,    RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 2.0f, 16.0f)),
    make_block(94, "tile.diode_on",           RG_MAT_CIRCUITS,   RG_SHAPE_REPEATER,      RG_SOUND_WOOD,   RG_BF_REDSTONE_SOURCE,                                      0.0f,   0.0f,       147, RG_TOOL_NONE,    RG_TIER_NONE, 9u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 2.0f, 16.0f)),
    make_block(95, "tile.lockedchest",        RG_MAT_WOOD,       RG_SHAPE_CUBE,          RG_SOUND_WOOD,   kOpaqueSolid | RG_BF_RANDOM_TICK,                           0.0f,   0.0f,       26,  RG_TOOL_AXE,     RG_TIER_NONE, 15u),
    make_block(96, "tile.trapdoor",           RG_MAT_WOOD,       RG_SHAPE_CUBE,          RG_SOUND_WOOD,   kSolidOnly,                                                 3.0f,   3.0f,       84,  RG_TOOL_AXE,     RG_TIER_NONE, 0u, 0u, 0u, 0u, 0.6f, pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 3.0f, 16.0f)),
}};

static_assert(kBlocks.size() == RG_BLOCK_COUNT, "Blocks table size must equal RG_BLOCK_COUNT");

constexpr bool verify_blocks_table() noexcept {
    for (size_t i = 0; i < kBlocks.size(); ++i) {
        if (kBlocks[i].id != i || kBlocks[i].name_key == nullptr) {
            return false;
        }
        const std::string_view ki{kBlocks[i].name_key};
        if (ki.empty()) {
            return false;
        }
        for (size_t j = i + 1; j < kBlocks.size(); ++j) {
            if (ki == std::string_view{kBlocks[j].name_key}) {
                return false;
            }
        }
    }
    return true;
}

static_assert(verify_blocks_table(), "Block IDs must match indices and name_keys must be unique");

} // namespace

std::span<const rg_block_def, RG_BLOCK_COUNT> blocks_table() noexcept {
    return kBlocks;
}

const rg_block_def* block_get(uint16_t id) noexcept {
    if (!is_valid_block_id(id)) {
        return nullptr;
    }
    return &kBlocks[static_cast<size_t>(id)];
}

int32_t block_find_by_name(std::string_view name_key) noexcept {
    if (name_key.empty()) {
        return -1;
    }
    for (size_t i = 0; i < kBlocks.size(); ++i) {
        if (std::string_view{kBlocks[i].name_key} == name_key) {
            return static_cast<int32_t>(i);
        }
    }
    return -1;
}

bool block_is_solid(uint16_t id) noexcept {
    const rg_block_def* def = block_get(id);
    return def != nullptr && (def->flags & RG_BF_SOLID) != 0u;
}

bool block_is_opaque(uint16_t id) noexcept {
    const rg_block_def* def = block_get(id);
    return def != nullptr && (def->flags & RG_BF_OPAQUE_CUBE) != 0u;
}

bool block_is_flammable(uint16_t id) noexcept {
    const rg_block_def* def = block_get(id);
    if (def == nullptr) {
        return false;
    }
    if (def->fire_encouragement > 0u) {
        return true;
    }
    const rg_material_def* mat = material_get(def->material);
    return mat != nullptr && mat->is_flammable;
}

} // namespace rg
