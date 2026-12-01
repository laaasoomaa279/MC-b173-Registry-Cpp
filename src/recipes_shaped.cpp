#include "internal.hpp"

namespace rg {
namespace {

using namespace id;

constexpr rg_stack E = empty_stack();

constexpr rg_stack S(uint16_t item, uint8_t count = 1u, int16_t meta = 0) noexcept {
    return make_stack(item, count, meta);
}

constexpr rg_stack A(uint16_t item, uint8_t count = 1u) noexcept {
    return any_meta(item, count);
}

constexpr rg_recipe_view ring_3x3(rg_stack border, rg_stack center, rg_stack out) noexcept {
    return make_shaped(3, 3, {
        border, border, border,
        border, center, border,
        border, border, border
    }, out);
}

constexpr rg_recipe_view storage_3x3(rg_stack mat, rg_stack out) noexcept {
    return ring_3x3(mat, mat, out);
}

constexpr rg_recipe_view block_2x2(rg_stack mat, rg_stack out) noexcept {
    return make_shaped(2, 2, {mat, mat, mat, mat}, out);
}

constexpr rg_recipe_view row_3x1(rg_stack mat, rg_stack out) noexcept {
    return make_shaped(3, 1, {mat, mat, mat}, out);
}

constexpr std::array<rg_recipe_view, 5> make_tool_set(
    uint16_t mat_id,
    uint16_t sword_id,
    uint16_t shovel_id,
    uint16_t pickaxe_id,
    uint16_t axe_id,
    uint16_t hoe_id
) noexcept {
    const rg_stack M = S(mat_id);
    const rg_stack K = S(kStick);
    return {
        make_shaped(1, 3, {M, M, K}, S(sword_id)),
        make_shaped(1, 3, {M, K, K}, S(shovel_id)),
        make_shaped(3, 3, {M, M, M, E, K, E, E, K, E}, S(pickaxe_id)),
        make_shaped(2, 3, {M, M, M, K, E, K}, S(axe_id)),
        make_shaped(2, 3, {M, M, E, K, E, K}, S(hoe_id))
    };
}

constexpr std::array<rg_recipe_view, 4> make_armor_set(
    uint16_t mat_id,
    uint16_t helmet_id,
    uint16_t chest_id,
    uint16_t legs_id,
    uint16_t boots_id
) noexcept {
    const rg_stack M = S(mat_id);
    return {
        make_shaped(3, 2, {M, M, M, M, E, M}, S(helmet_id)),
        make_shaped(3, 3, {M, E, M, M, M, M, M, M, M}, S(chest_id)),
        make_shaped(3, 3, {M, M, M, M, E, M, M, E, M}, S(legs_id)),
        make_shaped(3, 2, {M, E, M, M, E, M}, S(boots_id))
    };
}

constexpr auto build_shaped_recipes() noexcept {
    constexpr auto kBase = std::to_array<rg_recipe_view>({
        // Basic wood & lighting
        make_shaped(1, 1, {A(kLog)}, S(kPlanks, 4)),
        make_shaped(1, 2, {S(kPlanks), S(kPlanks)}, S(kStick, 4)),
        make_shaped(1, 2, {A(kCoal), S(kStick)}, S(kTorch, 4)),

        // Utility blocks
        block_2x2(S(kPlanks), S(kCraftingTable)),
        ring_3x3(S(kCobblestone), E, S(kFurnace)),
        ring_3x3(S(kPlanks), E, S(kChest)),
        make_shaped(3, 3, {
            S(kCobblestone), S(kCobblestone), S(kCobblestone),
            S(kCobblestone), A(kBow),         S(kCobblestone),
            S(kCobblestone), S(kRedstoneDust), S(kCobblestone)
        }, S(kDispenser)),
        ring_3x3(S(kPlanks), S(kRedstoneDust), S(kNoteBlock)),
        ring_3x3(S(kPlanks), S(kDiamond), S(kJukebox)),

        // Pistons
        make_shaped(3, 3, {
            S(kPlanks),      S(kPlanks),      S(kPlanks),
            S(kCobblestone), S(kIronIngot),   S(kCobblestone),
            S(kCobblestone), S(kRedstoneDust), S(kCobblestone)
        }, S(kPiston)),
        make_shaped(1, 2, {S(kSlimeball), S(kPiston)}, S(kStickyPiston)),

        // Storage blocks
        storage_3x3(S(kIronIngot), S(kIronBlock)),
        storage_3x3(S(kGoldIngot), S(kGoldBlock)),
        storage_3x3(S(kDiamond), S(kDiamondBlock)),
        storage_3x3(S(kDye, 1, 4), S(kLapisBlock)),

        // Rails & redstone
        make_shaped(3, 3, {
            S(kIronIngot), E,          S(kIronIngot),
            S(kIronIngot), S(kStick),  S(kIronIngot),
            S(kIronIngot), E,          S(kIronIngot)
        }, S(kRail, 16)),
        make_shaped(3, 3, {
            S(kGoldIngot), E,               S(kGoldIngot),
            S(kGoldIngot), S(kStick),       S(kGoldIngot),
            S(kGoldIngot), S(kRedstoneDust), S(kGoldIngot)
        }, S(kPoweredRail, 6)),
        make_shaped(3, 3, {
            S(kIronIngot), E,                     S(kIronIngot),
            S(kIronIngot), S(kStonePressurePlate), S(kIronIngot),
            S(kIronIngot), S(kRedstoneDust),      S(kIronIngot)
        }, S(kDetectorRail, 6)),
        make_shaped(1, 2, {S(kRedstoneDust), S(kStick)}, S(kRedstoneTorchOn)),
        make_shaped(3, 2, {
            S(kRedstoneTorchOn), S(kRedstoneDust), S(kRedstoneTorchOn),
            S(kStone),           S(kStone),        S(kStone)
        }, S(kRepeaterItem)),

        // Switches & mechanisms
        make_shaped(1, 2, {S(kStick), S(kCobblestone)}, S(kLever)),
        make_shaped(2, 1, {S(kStone), S(kStone)}, S(kStonePressurePlate)),
        make_shaped(2, 1, {S(kPlanks), S(kPlanks)}, S(kWoodPressurePlate)),
        make_shaped(1, 2, {S(kStone), S(kStone)}, S(kStoneButton)),

        // Doors, trapdoor & stairs
        make_shaped(2, 3, {
            S(kPlanks), S(kPlanks),
            S(kPlanks), S(kPlanks),
            S(kPlanks), S(kPlanks)
        }, S(kWoodDoorItem)),
        make_shaped(2, 3, {
            S(kIronIngot), S(kIronIngot),
            S(kIronIngot), S(kIronIngot),
            S(kIronIngot), S(kIronIngot)
        }, S(kIronDoorItem)),
        make_shaped(3, 2, {
            S(kPlanks), S(kPlanks), S(kPlanks),
            S(kPlanks), S(kPlanks), S(kPlanks)
        }, S(kTrapdoor, 2)),
        make_shaped(3, 3, {
            S(kPlanks), E,          E,
            S(kPlanks), S(kPlanks), E,
            S(kPlanks), S(kPlanks), S(kPlanks)
        }, S(kWoodStairs, 4)),
        make_shaped(3, 3, {
            S(kCobblestone), E,               E,
            S(kCobblestone), S(kCobblestone), E,
            S(kCobblestone), S(kCobblestone), S(kCobblestone)
        }, S(kCobbleStairs, 4)),

        // Slabs (3 per craft in Beta 1.7.3)
        row_3x1(S(kStone), S(kSlab, 3, 0)),
        row_3x1(S(kSandstone), S(kSlab, 3, 1)),
        row_3x1(S(kPlanks), S(kSlab, 3, 2)),
        row_3x1(S(kCobblestone), S(kSlab, 3, 3)),

        // Fence, ladder, sign, boat & minecarts
        make_shaped(3, 2, {
            S(kStick), S(kStick), S(kStick),
            S(kStick), S(kStick), S(kStick)
        }, S(kFence, 2)),
        make_shaped(3, 3, {
            S(kStick), E,         S(kStick),
            S(kStick), S(kStick), S(kStick),
            S(kStick), E,         S(kStick)
        }, S(kLadder, 2)),
        make_shaped(3, 3, {
            S(kPlanks), S(kPlanks), S(kPlanks),
            S(kPlanks), S(kPlanks), S(kPlanks),
            E,          S(kStick),  E
        }, S(kSignItem)),
        make_shaped(3, 2, {
            S(kPlanks), E,          S(kPlanks),
            S(kPlanks), S(kPlanks), S(kPlanks)
        }, S(kBoat)),
        make_shaped(3, 2, {
            S(kIronIngot), E,             S(kIronIngot),
            S(kIronIngot), S(kIronIngot), S(kIronIngot)
        }, S(kMinecart)),
        make_shaped(1, 2, {S(kChest), S(kMinecart)}, S(kChestMinecart)),
        make_shaped(1, 2, {S(kFurnace), S(kMinecart)}, S(kFurnaceMinecart)),

        // Bed, food & bowls
        make_shaped(3, 2, {
            A(kWool),   A(kWool),   A(kWool),
            S(kPlanks), S(kPlanks), S(kPlanks)
        }, S(kBedItem)),
        make_shaped(3, 3, {
            S(kMilkBucket), S(kMilkBucket), S(kMilkBucket),
            S(kSugar),      S(kEgg),        S(kSugar),
            S(kWheat),      S(kWheat),      S(kWheat)
        }, S(kCakeItem)),
        make_shaped(3, 1, {S(kWheat), S(kDye, 1, 3), S(kWheat)}, S(kCookie, 8)),
        row_3x1(S(kWheat), S(kBread)),
        make_shaped(3, 2, {
            S(kPlanks), E,          S(kPlanks),
            E,          S(kPlanks), E
        }, S(kBowl, 4)),
        ring_3x3(S(kGoldBlock), S(kApple), S(kGoldenApple)),

        // Paper, book, bookshelf, painting, combat, tools & transport
        row_3x1(S(kSugarCaneItem), S(kPaper, 3)),
        make_shaped(1, 3, {S(kPaper), S(kPaper), S(kPaper)}, S(kBook)),
        make_shaped(3, 3, {
            S(kPlanks), S(kPlanks), S(kPlanks),
            S(kBook),   S(kBook),   S(kBook),
            S(kPlanks), S(kPlanks), S(kPlanks)
        }, S(kBookshelf)),
        ring_3x3(S(kStick), A(kWool), S(kPainting)),
        make_shaped(3, 3, {
            E,         S(kStick), S(kString),
            S(kStick), E,         S(kString),
            E,         S(kStick), S(kString)
        }, S(kBow)),
        make_shaped(1, 3, {S(kFlint), S(kStick), S(kFeather)}, S(kArrow, 4)),
        make_shaped(3, 3, {
            E,         E,         S(kStick),
            E,         S(kStick), S(kString),
            S(kStick), E,         S(kString)
        }, S(kFishingRod)),
        make_shaped(3, 3, {
            E,             S(kIronIngot),    E,
            S(kIronIngot), S(kRedstoneDust), S(kIronIngot),
            E,             S(kIronIngot),    E
        }, S(kCompass)),
        make_shaped(3, 3, {
            E,             S(kGoldIngot),    E,
            S(kGoldIngot), S(kRedstoneDust), S(kGoldIngot),
            E,             S(kGoldIngot),    E
        }, S(kClock)),
        ring_3x3(S(kPaper), S(kCompass), S(kMap)),
        make_shaped(2, 2, {
            E,             S(kIronIngot),
            S(kIronIngot), E
        }, S(kShears)),
        make_shaped(3, 2, {
            S(kIronIngot), E,             S(kIronIngot),
            E,             S(kIronIngot), E
        }, S(kBucket)),
        make_shaped(3, 3, {
            S(kGunpowder), S(kSand),      S(kGunpowder),
            S(kSand),      S(kGunpowder), S(kSand),
            S(kGunpowder), S(kSand),      S(kGunpowder)
        }, S(kTnt)),

        // Crafted blocks
        block_2x2(S(kSand), S(kSandstone)),
        block_2x2(S(kSnowball), S(kSnowBlock)),
        block_2x2(S(kClayBall), S(kClayBlock)),
        block_2x2(S(kBrickItem), S(kBrickBlock)),
        block_2x2(S(kGlowstoneDust), S(kGlowstone)),
        block_2x2(S(kString), S(kWool)),
        make_shaped(1, 2, {S(kPumpkin), S(kTorch)}, S(kJackOLantern))
    });

    constexpr std::array<std::array<rg_recipe_view, 5>, 5> kTools = {
        make_tool_set(kPlanks,      kWoodSword,    kWoodShovel,    kWoodPickaxe,    kWoodAxe,    kWoodHoe),
        make_tool_set(kCobblestone, kStoneSword,   kStoneShovel,   kStonePickaxe,   kStoneAxe,   kStoneHoe),
        make_tool_set(kIronIngot,   kIronSword,    kIronShovel,    kIronPickaxe,    kIronAxe,    kIronHoe),
        make_tool_set(kDiamond,     kDiamondSword, kDiamondShovel, kDiamondPickaxe, kDiamondAxe, kDiamondHoe),
        make_tool_set(kGoldIngot,   kGoldSword,    kGoldShovel,    kGoldPickaxe,    kGoldAxe,    kGoldHoe)
    };

    constexpr std::array<std::array<rg_recipe_view, 4>, 4> kArmors = {
        make_armor_set(kLeather,   kLeatherHelmet, kLeatherChestplate, kLeatherLeggings, kLeatherBoots),
        make_armor_set(kIronIngot, kIronHelmet,    kIronChestplate,    kIronLeggings,    kIronBoots),
        make_armor_set(kDiamond,   kDiamondHelmet, kDiamondChestplate, kDiamondLeggings, kDiamondBoots),
        make_armor_set(kGoldIngot, kGoldHelmet,    kGoldChestplate,    kGoldLeggings,    kGoldBoots)
    };

    std::array<rg_recipe_view, kBase.size() + 25u + 16u> all{};
    size_t idx = 0;
    for (const auto& r : kBase) {
        all[idx++] = r;
    }
    for (const auto& set : kTools) {
        for (const auto& r : set) {
            all[idx++] = r;
        }
    }
    for (const auto& set : kArmors) {
        for (const auto& r : set) {
            all[idx++] = r;
        }
    }
    return all;
}

inline constexpr auto kShapedRecipes = build_shaped_recipes();

} // namespace

std::span<const rg_recipe_view> shaped_recipes() noexcept {
    return std::span<const rg_recipe_view>(kShapedRecipes);
}

} // namespace rg
