#include "internal.hpp"

namespace rg {
namespace {

using namespace id;

constexpr rg_stack S(uint16_t item, uint8_t count = 1u, int16_t meta = 0) noexcept {
    return make_stack(item, count, meta);
}

constexpr rg_stack D(int16_t dye_meta, uint8_t count = 1u) noexcept {
    return make_stack(kDye, count, dye_meta);
}

constexpr auto build_shapeless_recipes() noexcept {
    constexpr auto kBase = std::to_array<rg_recipe_view>({
        // Food & tools
        make_shapeless(3, {S(kBowl), S(kBrownMushroom), S(kRedMushroom)}, S(kMushroomStew)),
        make_shapeless(2, {S(kIronIngot), S(kFlint)}, S(kFlintAndSteel)),

        // Dye crafting & blending
        make_shapeless(1, {S(kDandelion)}, D(11, 2)),
        make_shapeless(1, {S(kRose)}, D(1, 2)),
        make_shapeless(1, {S(kBone)}, D(15, 3)),
        make_shapeless(2, {D(1), D(11)}, D(14, 2)), // Red + Yellow -> Orange
        make_shapeless(2, {D(1), D(15)}, D(9, 2)),  // Red + Bone Meal -> Pink
        make_shapeless(2, {D(2), D(15)}, D(10, 2)), // Cactus Green + Bone Meal -> Lime
        make_shapeless(2, {D(4), D(15)}, D(12, 2)), // Lapis + Bone Meal -> Light Blue
        make_shapeless(2, {D(4), D(1)}, D(5, 2)),   // Lapis + Red -> Purple
        make_shapeless(2, {D(5), D(9)}, D(13, 2)),  // Purple + Pink -> Magenta
        make_shapeless(2, {D(4), D(2)}, D(6, 2)),   // Lapis + Cactus Green -> Cyan
        make_shapeless(2, {D(0), D(15)}, D(8, 2)),  // Ink Sac + Bone Meal -> Gray
        make_shapeless(2, {D(8), D(15)}, D(7, 2)),  // Gray + Bone Meal -> Light Gray
        make_shapeless(3, {D(0), D(15), D(15)}, D(7, 3)),           // Ink Sac + 2x Bone Meal -> Light Gray
        make_shapeless(3, {D(4), D(1), D(9)}, D(13, 3)),            // Lapis + Red + Pink -> Magenta
        make_shapeless(4, {D(4), D(1), D(1), D(15)}, D(13, 4)),     // Lapis + 2x Red + Bone Meal -> Magenta

        // Sugar & storage block unpacking
        make_shapeless(1, {S(kSugarCaneItem)}, S(kSugar)),
        make_shapeless(1, {S(kIronBlock)}, S(kIronIngot, 9)),
        make_shapeless(1, {S(kGoldBlock)}, S(kGoldIngot, 9)),
        make_shapeless(1, {S(kDiamondBlock)}, S(kDiamond, 9)),
        make_shapeless(1, {S(kLapisBlock)}, D(4, 9))
    });

    std::array<rg_recipe_view, kBase.size() + 16u> all{};
    size_t idx = 0;
    for (const auto& r : kBase) {
        all[idx++] = r;
    }
    // Beta 1.7.3 wool metadata is inverted relative to dye metadata (15 - dye_meta)
    for (int16_t dye_meta = 0; dye_meta < 16; ++dye_meta) {
        all[idx++] = make_shapeless(
            2,
            {any_meta(kWool), D(dye_meta)},
            S(kWool, 1u, static_cast<int16_t>(15 - dye_meta))
        );
    }
    return all;
}

inline constexpr auto kShapelessRecipes = build_shapeless_recipes();

inline constexpr auto kSmeltRecipes = std::to_array<rg_smelt_view>({
    make_smelt(kIronOre,     0, S(kIronIngot)),
    make_smelt(kGoldOre,     0, S(kGoldIngot)),
    make_smelt(kDiamondOre,  0, S(kDiamond)),
    make_smelt(kSand,        0, S(kGlass)),
    make_smelt(kCobblestone, 0, S(kStone)),
    make_smelt(kClayBall,    0, S(kBrickItem)),
    make_smelt(kRawPorkchop, 0, S(kCookedPorkchop)),
    make_smelt(kRawFish,     0, S(kCookedFish)),
    make_smelt(kLog,         static_cast<int16_t>(RG_META_ANY), S(kCoal, 1u, 1)),
    make_smelt(kCactus,      0, D(2))
});

} // namespace

std::span<const rg_recipe_view> shapeless_recipes() noexcept {
    return std::span<const rg_recipe_view>(kShapelessRecipes);
}

std::span<const rg_smelt_view> smelt_recipes() noexcept {
    return std::span<const rg_smelt_view>(kSmeltRecipes);
}

uint32_t fuel_burn_ticks(uint16_t item_id) noexcept {
    switch (item_id) {
        case kStick:
        case kSapling:
            return 100u;
        case kPlanks:
        case kLog:
        case kCraftingTable:
        case kChest:
        case kFence:
        case kWoodStairs:
        case kWoodPressurePlate:
        case kTrapdoor:
        case kJukebox:
        case kNoteBlock:
        case kBookshelf:
        case kWoodSword:
        case kWoodShovel:
        case kWoodPickaxe:
        case kWoodAxe:
        case kWoodHoe:
        case kBowl:
            return 300u;
        case kCoal:
            return 1600u;
        case kLavaBucket:
            return 20000u;
        default:
            return 0u;
    }
}

} // namespace rg
