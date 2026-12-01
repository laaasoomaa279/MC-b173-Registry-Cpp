#pragma once

#include "registry.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

/*
This internal file is the common backbone of everything within src/
No heap allocations, No mutable global state, No disk I/O... 
Exposes canonical b173 IDs, dense item slot mapping, constexpr builders,
read-only table accessors, and internal C++20 entry points wrapped by src/api.cpp 
We hope that what we have done is correct... and free of any hidden errors that might otherwise surface... 
We also hope that the code is clear and understandable to you...
*/

namespace rg {

inline constexpr size_t kBlockDefCount     = static_cast<size_t>(RG_BLOCK_COUNT);
inline constexpr size_t kNonBlockItemCount = static_cast<size_t>(RG_ITEM_LAST_ID - RG_ITEM_FIRST_ID + 1);
inline constexpr size_t kRecordItemCount   = static_cast<size_t>(RG_RECORD_LAST_ID - RG_RECORD_FIRST_ID + 1);
inline constexpr size_t kTotalItemDefCount = kBlockDefCount + kNonBlockItemCount + kRecordItemCount;

static_assert(RG_BLOCK_MAX_ID == 96,      "Beta 1.7.3 ends at block ID 96 (Trapdoor)");
static_assert(RG_BLOCK_COUNT == 97,       "Expected 97 block slots (0..96)");
static_assert(RG_MAT_COUNT == 28,         "Expected 28 Beta 1.7.3 materials");
static_assert(kNonBlockItemCount == 104,  "Expected 104 non-block items (256..359)");
static_assert(kRecordItemCount == 2,      "Expected 2 music discs (2256..2257)");
static_assert(kTotalItemDefCount == 203,  "Expected 203 dense item definitions total");

[[nodiscard]] constexpr bool is_valid_block_id(uint16_t id) noexcept {
    return id <= static_cast<uint16_t>(RG_BLOCK_MAX_ID);
}

[[nodiscard]] constexpr bool is_placeable_block_id(uint16_t id) noexcept {
    return id >= 1u && id <= static_cast<uint16_t>(RG_BLOCK_MAX_ID);
}

[[nodiscard]] constexpr int32_t item_id_to_slot(uint16_t id) noexcept {
    if (id <= static_cast<uint16_t>(RG_BLOCK_MAX_ID)) {
        return static_cast<int32_t>(id);
    }
    if (id >= static_cast<uint16_t>(RG_ITEM_FIRST_ID) && id <= static_cast<uint16_t>(RG_ITEM_LAST_ID)) {
        return static_cast<int32_t>(kBlockDefCount + (id - static_cast<uint16_t>(RG_ITEM_FIRST_ID)));
    }
    if (id >= static_cast<uint16_t>(RG_RECORD_FIRST_ID) && id <= static_cast<uint16_t>(RG_RECORD_LAST_ID)) {
        return static_cast<int32_t>(
            kBlockDefCount + kNonBlockItemCount + (id - static_cast<uint16_t>(RG_RECORD_FIRST_ID))
        );
    }
    return -1;
}

[[nodiscard]] constexpr bool is_valid_item_id(uint16_t id) noexcept {
    return item_id_to_slot(id) >= 0;
}

namespace id {

inline constexpr uint16_t kAir                 = 0;
inline constexpr uint16_t kStone               = 1;
inline constexpr uint16_t kGrass               = 2;
inline constexpr uint16_t kDirt                = 3;
inline constexpr uint16_t kCobblestone         = 4;
inline constexpr uint16_t kPlanks              = 5;
inline constexpr uint16_t kSapling             = 6;
inline constexpr uint16_t kBedrock             = 7;
inline constexpr uint16_t kWaterFlowing        = 8;
inline constexpr uint16_t kWaterStill          = 9;
inline constexpr uint16_t kLavaFlowing         = 10;
inline constexpr uint16_t kLavaStill           = 11;
inline constexpr uint16_t kSand                = 12;
inline constexpr uint16_t kGravel              = 13;
inline constexpr uint16_t kGoldOre             = 14;
inline constexpr uint16_t kIronOre             = 15;
inline constexpr uint16_t kCoalOre             = 16;
inline constexpr uint16_t kLog                 = 17;
inline constexpr uint16_t kLeaves              = 18;
inline constexpr uint16_t kSponge              = 19;
inline constexpr uint16_t kGlass               = 20;
inline constexpr uint16_t kLapisOre            = 21;
inline constexpr uint16_t kLapisBlock          = 22;
inline constexpr uint16_t kDispenser           = 23;
inline constexpr uint16_t kSandstone           = 24;
inline constexpr uint16_t kNoteBlock           = 25;
inline constexpr uint16_t kBedBlock            = 26;
inline constexpr uint16_t kPoweredRail         = 27;
inline constexpr uint16_t kDetectorRail        = 28;
inline constexpr uint16_t kStickyPiston        = 29;
inline constexpr uint16_t kWeb                 = 30;
inline constexpr uint16_t kTallGrass           = 31;
inline constexpr uint16_t kDeadBush            = 32;
inline constexpr uint16_t kPiston              = 33;
inline constexpr uint16_t kPistonHead          = 34;
inline constexpr uint16_t kWool                = 35;
inline constexpr uint16_t kPistonMoving        = 36;
inline constexpr uint16_t kDandelion           = 37;
inline constexpr uint16_t kRose                = 38;
inline constexpr uint16_t kBrownMushroom       = 39;
inline constexpr uint16_t kRedMushroom         = 40;
inline constexpr uint16_t kGoldBlock           = 41;
inline constexpr uint16_t kIronBlock           = 42;
inline constexpr uint16_t kDoubleSlab          = 43;
inline constexpr uint16_t kSlab                = 44;
inline constexpr uint16_t kBrickBlock          = 45;
inline constexpr uint16_t kTnt                 = 46;
inline constexpr uint16_t kBookshelf           = 47;
inline constexpr uint16_t kMossyCobblestone    = 48;
inline constexpr uint16_t kObsidian            = 49;
inline constexpr uint16_t kTorch               = 50;
inline constexpr uint16_t kFire                = 51;
inline constexpr uint16_t kMobSpawner          = 52;
inline constexpr uint16_t kWoodStairs          = 53;
inline constexpr uint16_t kChest               = 54;
inline constexpr uint16_t kRedstoneWire        = 55;
inline constexpr uint16_t kDiamondOre          = 56;
inline constexpr uint16_t kDiamondBlock        = 57;
inline constexpr uint16_t kCraftingTable       = 58;
inline constexpr uint16_t kCrops               = 59;
inline constexpr uint16_t kFarmland            = 60;
inline constexpr uint16_t kFurnace             = 61;
inline constexpr uint16_t kFurnaceLit          = 62;
inline constexpr uint16_t kStandingSign        = 63;
inline constexpr uint16_t kWoodDoorBlock       = 64;
inline constexpr uint16_t kLadder              = 65;
inline constexpr uint16_t kRail                = 66;
inline constexpr uint16_t kCobbleStairs        = 67;
inline constexpr uint16_t kWallSign            = 68;
inline constexpr uint16_t kLever               = 69;
inline constexpr uint16_t kStonePressurePlate  = 70;
inline constexpr uint16_t kIronDoorBlock       = 71;
inline constexpr uint16_t kWoodPressurePlate   = 72;
inline constexpr uint16_t kRedstoneOre         = 73;
inline constexpr uint16_t kRedstoneOreLit      = 74;
inline constexpr uint16_t kRedstoneTorchOff    = 75;
inline constexpr uint16_t kRedstoneTorchOn     = 76;
inline constexpr uint16_t kStoneButton         = 77;
inline constexpr uint16_t kSnowLayer           = 78;
inline constexpr uint16_t kIce                 = 79;
inline constexpr uint16_t kSnowBlock           = 80;
inline constexpr uint16_t kCactus              = 81;
inline constexpr uint16_t kClayBlock           = 82;
inline constexpr uint16_t kSugarCaneBlock      = 83;
inline constexpr uint16_t kJukebox             = 84;
inline constexpr uint16_t kFence               = 85;
inline constexpr uint16_t kPumpkin             = 86;
inline constexpr uint16_t kNetherrack          = 87;
inline constexpr uint16_t kSoulSand            = 88;
inline constexpr uint16_t kGlowstone           = 89;
inline constexpr uint16_t kPortal              = 90;
inline constexpr uint16_t kJackOLantern        = 91;
inline constexpr uint16_t kCakeBlock           = 92;
inline constexpr uint16_t kRepeaterOff         = 93;
inline constexpr uint16_t kRepeaterOn          = 94;
inline constexpr uint16_t kLockedChest         = 95;
inline constexpr uint16_t kTrapdoor            = 96;
inline constexpr uint16_t kIronShovel          = 256;
inline constexpr uint16_t kIronPickaxe         = 257;
inline constexpr uint16_t kIronAxe             = 258;
inline constexpr uint16_t kFlintAndSteel       = 259;
inline constexpr uint16_t kApple               = 260;
inline constexpr uint16_t kBow                 = 261;
inline constexpr uint16_t kArrow               = 262;
inline constexpr uint16_t kCoal                = 263;
inline constexpr uint16_t kDiamond             = 264;
inline constexpr uint16_t kIronIngot           = 265;
inline constexpr uint16_t kGoldIngot           = 266;
inline constexpr uint16_t kIronSword           = 267;
inline constexpr uint16_t kWoodSword           = 268;
inline constexpr uint16_t kWoodShovel          = 269;
inline constexpr uint16_t kWoodPickaxe         = 270;
inline constexpr uint16_t kWoodAxe             = 271;
inline constexpr uint16_t kStoneSword          = 272;
inline constexpr uint16_t kStoneShovel         = 273;
inline constexpr uint16_t kStonePickaxe        = 274;
inline constexpr uint16_t kStoneAxe            = 275;
inline constexpr uint16_t kDiamondSword        = 276;
inline constexpr uint16_t kDiamondShovel       = 277;
inline constexpr uint16_t kDiamondPickaxe      = 278;
inline constexpr uint16_t kDiamondAxe          = 279;
inline constexpr uint16_t kStick               = 280;
inline constexpr uint16_t kBowl                = 281;
inline constexpr uint16_t kMushroomStew        = 282;
inline constexpr uint16_t kGoldSword           = 283;
inline constexpr uint16_t kGoldShovel          = 284;
inline constexpr uint16_t kGoldPickaxe         = 285;
inline constexpr uint16_t kGoldAxe             = 286;
inline constexpr uint16_t kString              = 287;
inline constexpr uint16_t kFeather             = 288;
inline constexpr uint16_t kGunpowder           = 289;
inline constexpr uint16_t kWoodHoe             = 290;
inline constexpr uint16_t kStoneHoe            = 291;
inline constexpr uint16_t kIronHoe             = 292;
inline constexpr uint16_t kDiamondHoe          = 293;
inline constexpr uint16_t kGoldHoe             = 294;
inline constexpr uint16_t kWheatSeeds          = 295;
inline constexpr uint16_t kWheat               = 296;
inline constexpr uint16_t kBread               = 297;
inline constexpr uint16_t kLeatherHelmet       = 298;
inline constexpr uint16_t kLeatherChestplate   = 299;
inline constexpr uint16_t kLeatherLeggings     = 300;
inline constexpr uint16_t kLeatherBoots        = 301;
inline constexpr uint16_t kChainHelmet         = 302;
inline constexpr uint16_t kChainChestplate     = 303;
inline constexpr uint16_t kChainLeggings       = 304;
inline constexpr uint16_t kChainBoots          = 305;
inline constexpr uint16_t kIronHelmet          = 306;
inline constexpr uint16_t kIronChestplate      = 307;
inline constexpr uint16_t kIronLeggings        = 308;
inline constexpr uint16_t kIronBoots           = 309;
inline constexpr uint16_t kDiamondHelmet       = 310;
inline constexpr uint16_t kDiamondChestplate   = 311;
inline constexpr uint16_t kDiamondLeggings     = 312;
inline constexpr uint16_t kDiamondBoots        = 313;
inline constexpr uint16_t kGoldHelmet          = 314;
inline constexpr uint16_t kGoldChestplate      = 315;
inline constexpr uint16_t kGoldLeggings        = 316;
inline constexpr uint16_t kGoldBoots           = 317;
inline constexpr uint16_t kFlint               = 318;
inline constexpr uint16_t kRawPorkchop         = 319;
inline constexpr uint16_t kCookedPorkchop      = 320;
inline constexpr uint16_t kPainting            = 321;
inline constexpr uint16_t kGoldenApple         = 322;
inline constexpr uint16_t kSignItem            = 323;
inline constexpr uint16_t kWoodDoorItem        = 324;
inline constexpr uint16_t kBucket              = 325;
inline constexpr uint16_t kWaterBucket         = 326;
inline constexpr uint16_t kLavaBucket          = 327;
inline constexpr uint16_t kMinecart            = 328;
inline constexpr uint16_t kSaddle              = 329;
inline constexpr uint16_t kIronDoorItem        = 330;
inline constexpr uint16_t kRedstoneDust        = 331;
inline constexpr uint16_t kSnowball            = 332;
inline constexpr uint16_t kBoat                = 333;
inline constexpr uint16_t kLeather             = 334;
inline constexpr uint16_t kMilkBucket          = 335;
inline constexpr uint16_t kBrickItem           = 336;
inline constexpr uint16_t kClayBall            = 337;
inline constexpr uint16_t kSugarCaneItem       = 338;
inline constexpr uint16_t kPaper               = 339;
inline constexpr uint16_t kBook                = 340;
inline constexpr uint16_t kSlimeball           = 341;
inline constexpr uint16_t kChestMinecart       = 342;
inline constexpr uint16_t kFurnaceMinecart     = 343;
inline constexpr uint16_t kEgg                 = 344;
inline constexpr uint16_t kCompass             = 345;
inline constexpr uint16_t kFishingRod          = 346;
inline constexpr uint16_t kClock               = 347;
inline constexpr uint16_t kGlowstoneDust       = 348;
inline constexpr uint16_t kRawFish             = 349;
inline constexpr uint16_t kCookedFish          = 350;
inline constexpr uint16_t kDye                 = 351;
inline constexpr uint16_t kBone                = 352;
inline constexpr uint16_t kSugar               = 353;
inline constexpr uint16_t kCakeItem            = 354;
inline constexpr uint16_t kBedItem             = 355;
inline constexpr uint16_t kRepeaterItem        = 356;
inline constexpr uint16_t kCookie              = 357;
inline constexpr uint16_t kMap                 = 358;
inline constexpr uint16_t kShears              = 359;
inline constexpr uint16_t kRecord13            = 2256;
inline constexpr uint16_t kRecordCat           = 2257;

}

[[nodiscard]] constexpr rg_aabb make_box(
    float min_x, float min_y, float min_z,
    float max_x, float max_y, float max_z
) noexcept {
    return rg_aabb{min_x, min_y, min_z, max_x, max_y, max_z};
}

[[nodiscard]] constexpr rg_aabb full_box() noexcept {
    return make_box(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
}

[[nodiscard]] constexpr rg_aabb empty_box() noexcept {
    return make_box(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
}

[[nodiscard]] constexpr rg_aabb pixel_box(
    float x0, float y0, float z0,
    float x1, float y1, float z1
) noexcept {
    constexpr float kInv16 = 1.0f / 16.0f;
    return make_box(x0 * kInv16, y0 * kInv16, z0 * kInv16, x1 * kInv16, y1 * kInv16, z1 * kInv16);
}

[[nodiscard]] constexpr rg_stack empty_stack() noexcept {
    return rg_stack{0u, 0, 0u};
}

[[nodiscard]] constexpr rg_stack make_stack(uint16_t item_id, uint8_t count = 1u, int16_t meta = 0) noexcept {
    return rg_stack{item_id, meta, count};
}

[[nodiscard]] constexpr rg_stack any_meta(uint16_t item_id, uint8_t count = 1u) noexcept {
    return rg_stack{item_id, static_cast<int16_t>(RG_META_ANY), count};
}

[[nodiscard]] constexpr bool is_empty_stack(const rg_stack& s) noexcept {
    return s.id == 0u || s.count == 0u;
}

[[nodiscard]] constexpr rg_recipe_view make_shaped(
    uint8_t width,
    uint8_t height,
    std::array<rg_stack, 9> pattern,
    rg_stack output
) noexcept {
    rg_recipe_view r{};
    r.is_shapeless = false;
    r.width        = width;
    r.height       = height;
    r.input_count  = static_cast<uint8_t>(width * height);
    for (size_t i = 0; i < 9u; ++i) {
        r.inputs[i] = pattern[i];
    }
    r.output = output;
    return r;
}

[[nodiscard]] constexpr rg_recipe_view make_shapeless(
    uint8_t count,
    std::array<rg_stack, 9> items,
    rg_stack output
) noexcept {
    rg_recipe_view r{};
    r.is_shapeless = true;
    r.width        = 0u;
    r.height       = 0u;
    r.input_count  = count;
    for (size_t i = 0; i < 9u; ++i) {
        r.inputs[i] = items[i];
    }
    r.output = output;
    return r;
}

[[nodiscard]] constexpr rg_smelt_view make_smelt(
    uint16_t input_id,
    int16_t  input_meta,
    rg_stack output
) noexcept {
    return rg_smelt_view{input_id, input_meta, output};
}

[[nodiscard]] std::span<const rg_material_def, RG_MAT_COUNT>       materials_table() noexcept;
[[nodiscard]] std::span<const rg_block_def, RG_BLOCK_COUNT>        blocks_table() noexcept;
[[nodiscard]] std::span<const rg_item_def, kTotalItemDefCount>     items_table() noexcept;
[[nodiscard]] std::span<const rg_recipe_view>                      shaped_recipes() noexcept;
[[nodiscard]] std::span<const rg_recipe_view>                      shapeless_recipes() noexcept;
[[nodiscard]] std::span<const rg_smelt_view>                       smelt_recipes() noexcept;

[[nodiscard]] const rg_material_def* material_get(rg_material_id id) noexcept;
[[nodiscard]] const char*            material_name(rg_material_id id) noexcept;

[[nodiscard]] const rg_block_def* block_get(uint16_t id) noexcept;
[[nodiscard]] int32_t             block_find_by_name(std::string_view name_key) noexcept;
[[nodiscard]] int16_t             block_texture(uint16_t id, uint8_t meta, rg_face face) noexcept;
[[nodiscard]] bool                block_collision_box(uint16_t id, uint8_t meta, rg_aabb& out_box) noexcept;
[[nodiscard]] bool                block_selection_box(uint16_t id, uint8_t meta, rg_aabb& out_box) noexcept;
[[nodiscard]] bool                block_drop(uint16_t id, uint8_t meta, uint32_t rng_u32, rg_stack& out_drop) noexcept;
[[nodiscard]] bool                block_is_solid(uint16_t id) noexcept;
[[nodiscard]] bool                block_is_opaque(uint16_t id) noexcept;
[[nodiscard]] bool                block_is_flammable(uint16_t id) noexcept;

[[nodiscard]] const rg_item_def* item_get(uint16_t id) noexcept;
[[nodiscard]] int32_t            item_find_by_name(std::string_view name_key) noexcept;
[[nodiscard]] int16_t            item_icon(uint16_t id, int16_t meta) noexcept;
[[nodiscard]] uint8_t            item_max_stack(uint16_t id) noexcept;
[[nodiscard]] uint16_t           item_max_damage(uint16_t id) noexcept;

[[nodiscard]] bool    can_harvest(uint16_t block_id, uint16_t tool_id) noexcept;
[[nodiscard]] float   mining_speed(uint16_t block_id, uint16_t tool_id, bool in_water, bool on_ground) noexcept;
[[nodiscard]] int32_t break_ticks(uint16_t block_id, uint16_t tool_id, bool in_water, bool on_ground) noexcept;

[[nodiscard]] bool                  craft_match(const rg_craft_grid& grid, rg_stack& out_result, int32_t* out_recipe_idx) noexcept;
[[nodiscard]] size_t                recipe_count() noexcept;
[[nodiscard]] const rg_recipe_view* recipe_get(size_t index) noexcept;

[[nodiscard]] bool                 smelt_match(const rg_stack& input, rg_stack& out_result) noexcept;
[[nodiscard]] size_t               smelt_count() noexcept;
[[nodiscard]] const rg_smelt_view* smelt_get(size_t index) noexcept;
[[nodiscard]] uint32_t             fuel_burn_ticks(uint16_t item_id) noexcept;

} // namespace rg