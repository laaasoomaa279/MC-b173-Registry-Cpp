#ifdef NDEBUG
#undef NDEBUG
#endif
#include "internal.hpp"
#include "registry.h"

#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <initializer_list>

namespace {

using namespace rg::id;

bool approx_eq(float a, float b, float eps = 1e-5f) {
    return std::fabs(a - b) <= eps;
}

rg_craft_grid make_grid(uint8_t w, uint8_t h, std::initializer_list<rg_stack> slots) {
    rg_craft_grid g{};
    g.width = w;
    g.height = h;
    size_t i = 0;
    for (const rg_stack& s : slots) {
        if (i < 9u) {
            g.slots[i++] = s;
        }
    }
    return g;
}

void expect_craft(
    const rg_craft_grid& g,
    uint16_t expected_id,
    uint8_t expected_count,
    int16_t expected_meta = 0
) {
    rg_stack out{};
    int32_t idx = -1;
    assert(rg_craft_match(&g, &out, &idx));
    assert(idx >= 0 && static_cast<size_t>(idx) < rg_recipe_count());
    assert(rg_recipe_get(static_cast<size_t>(idx)) != nullptr);
    assert(out.id == expected_id);
    assert(out.count == expected_count);
    assert(out.meta == expected_meta);
}

void expect_no_craft(const rg_craft_grid& g) {
    rg_stack out{};
    int32_t idx = 77777;
    assert(!rg_craft_match(&g, &out, &idx));
    assert(idx == 77777);
}

uint32_t assert_stray_item_rejected(const rg_craft_grid& valid_grid, rg_stack stray) {
    uint32_t tested = 0u;
    const size_t n = static_cast<size_t>(valid_grid.width) * valid_grid.height;
    for (size_t i = 0; i < n; ++i) {
        if (rg::is_empty_stack(valid_grid.slots[i])) {
            rg_craft_grid bad = valid_grid;
            bad.slots[i] = stray;
            expect_no_craft(bad);
            ++tested;
        }
    }
    return tested;
}

uint32_t test_adversarial_rejections() {
    const rg_stack E = rg::empty_stack();
    const auto S = [](uint16_t id, uint8_t c = 1u, int16_t m = 0) {
        return rg::make_stack(id, c, m);
    };
    uint32_t rejections = 0u;

    // 1) Vertical flips / wrong orientations must fail
    // Upside-down Iron Axe
    expect_no_craft(make_grid(3, 3, {
        E,             S(kStick),     E,
        S(kIronIngot), S(kStick),     E,
        S(kIronIngot), S(kIronIngot), E
    }));
    // Upside-down Iron Pickaxe & Iron Hoe & Bucket
    expect_no_craft(make_grid(3, 3, {
        E,             S(kStick),     E,
        E,             S(kStick),     E,
        S(kIronIngot), S(kIronIngot), S(kIronIngot)
    }));
    expect_no_craft(make_grid(3, 3, {
        E,             S(kStick),     E,
        E,             S(kStick),     E,
        S(kIronIngot), S(kIronIngot), E
    }));
    expect_no_craft(make_grid(3, 3, {
        E,             S(kIronIngot), E,
        S(kIronIngot), E,             S(kIronIngot),
        E,             E,             E
    }));
    // 90-degree rotated Bow & swapped Stick/String Bow
    expect_no_craft(make_grid(3, 3, {
        E,         S(kStick),  E,
        S(kStick), E,          S(kStick),
        S(kString), S(kString), S(kString)
    }));
    expect_no_craft(make_grid(3, 3, {
        E,          S(kString), S(kStick),
        S(kString), E,          S(kStick),
        E,          S(kString), S(kStick)
    }));
    rejections += 6u;

    // 2) 3x3 recipes (Iron Pickaxe, Piston, Furnace) cannot be crafted in 2x2
    expect_no_craft(make_grid(2, 2, {S(kIronIngot), S(kIronIngot), E, S(kStick)}));
    expect_no_craft(make_grid(2, 2, {S(kIronIngot), S(kIronIngot), S(kIronIngot), S(kIronIngot)}));
    expect_no_craft(make_grid(2, 2, {S(kPlanks), S(kPlanks), S(kCobblestone), S(kIronIngot)}));
    expect_no_craft(make_grid(2, 2, {S(kCobblestone), S(kCobblestone), S(kCobblestone), S(kCobblestone)}));
    rejections += 4u;

    // 3) Single stray item in every empty slot of valid recipes
    rejections += assert_stray_item_rejected(
        make_grid(3, 3, {S(kCoal), E, E, S(kStick), E, E, E, E, E}), S(kDirt)
    );
    rejections += assert_stray_item_rejected(
        make_grid(3, 3, {S(kPlanks), S(kPlanks), E, S(kPlanks), S(kPlanks), E, E, E, E}), S(kDirt)
    );
    rejections += assert_stray_item_rejected(
        make_grid(3, 3, {
            S(kIronIngot), S(kIronIngot), S(kIronIngot),
            E,             S(kStick),     E,
            E,             S(kStick),     E
        }),
        S(kStick)
    );
    rejections += assert_stray_item_rejected(
        make_grid(3, 3, {S(kIronIngot), E, E, E, S(kFlint), E, E, E, E}), S(kDirt)
    );

    // 4) Wrong metadata (Bone Meal 351:15 vs Lapis 351:4; Dirt vs Sand for TNT)
    expect_no_craft(make_grid(3, 3, {
        S(kDye, 1, 15), S(kDye, 1, 15), S(kDye, 1, 15),
        S(kDye, 1, 15), S(kDye, 1, 15), S(kDye, 1, 15),
        S(kDye, 1, 15), S(kDye, 1, 15), S(kDye, 1, 15)
    }));
    expect_no_craft(make_grid(3, 3, {
        S(kGunpowder), S(kDirt),      S(kGunpowder),
        S(kDirt),      S(kGunpowder), S(kDirt),
        S(kGunpowder), S(kDirt),      S(kGunpowder)
    }));
    expect_no_craft(make_grid(3, 3, {
        S(kWheat), S(kDye, 1, 0), S(kWheat),
        E,         E,             E,
        E,         E,             E
    }));

    // 5) Horizontal Sticky Piston (Slimeball beside Piston)
    expect_no_craft(make_grid(2, 2, {S(kSlimeball), S(kPiston), E, E}));
    expect_no_craft(make_grid(3, 3, {E, E, E, S(kPiston), S(kSlimeball), E, E, E, E}));
    rejections += 5u;

    // Invalid grid dimensions and null pointers
    expect_no_craft(make_grid(2, 2, {E, E, E, E}));
    expect_no_craft(make_grid(1, 3, {S(kLog), E, E}));
    rg_stack dummy{};
    assert(!rg_craft_match(nullptr, &dummy, nullptr));
    return rejections + 3u;
}

void test_offsets_mirrors_and_dyes() {
    const rg_stack E = rg::empty_stack();
    const auto S = [](uint16_t id, uint8_t c = 1u, int16_t m = 0) {
        return rg::make_stack(id, c, m);
    };

    // All 6 valid offsets of Torch in a 3x3 grid (plus 2 offsets in 2x2)
    for (uint8_t oy = 0u; oy < 2u; ++oy) {
        for (uint8_t ox = 0u; ox < 3u; ++ox) {
            rg_craft_grid g{};
            g.width = 3u;
            g.height = 3u;
            g.slots[static_cast<size_t>(oy) * 3u + ox] = S(kCoal, 1u, static_cast<int16_t>(ox & 1u));
            g.slots[static_cast<size_t>(oy + 1u) * 3u + ox] = S(kStick);
            expect_craft(g, kTorch, 4u);
        }
    }
    expect_craft(make_grid(2, 2, {S(kCoal, 1, 0), E, S(kStick), E}), kTorch, 4u);
    expect_craft(make_grid(2, 2, {E, S(kCoal, 1, 1), E, S(kStick)}), kTorch, 4u);

    // All 4 valid offsets of Shears in 3x3 (both normal & horizontally mirrored)
    for (uint8_t oy = 0u; oy < 2u; ++oy) {
        for (uint8_t ox = 0u; ox < 2u; ++ox) {
            rg_craft_grid g1{};
            g1.width = 3u;
            g1.height = 3u;
            g1.slots[static_cast<size_t>(oy) * 3u + (ox + 1u)] = S(kIronIngot);
            g1.slots[static_cast<size_t>(oy + 1u) * 3u + ox] = S(kIronIngot);
            expect_craft(g1, kShears, 1u);

            rg_craft_grid g2{};
            g2.width = 3u;
            g2.height = 3u;
            g2.slots[static_cast<size_t>(oy) * 3u + ox] = S(kIronIngot);
            g2.slots[static_cast<size_t>(oy + 1u) * 3u + (ox + 1u)] = S(kIronIngot);
            expect_craft(g2, kShears, 1u);
        }
    }

    // Horizontal mirroring: Iron Axe, Bow, Iron Hoe, Shears
    expect_craft(make_grid(3, 3, {
        E, S(kIronIngot), S(kIronIngot),
        E, S(kStick),     S(kIronIngot),
        E, S(kStick),     E
    }), kIronAxe, 1u);
    expect_craft(make_grid(3, 3, {
        S(kString), S(kStick), E,
        S(kString), E,         S(kStick),
        S(kString), S(kStick), E
    }), kBow, 1u);
    expect_craft(make_grid(3, 3, {
        E, S(kIronIngot), S(kIronIngot),
        E, S(kStick),     E,
        E, S(kStick),     E
    }), kIronHoe, 1u);
    expect_craft(make_grid(2, 2, {S(kIronIngot), E, E, S(kIronIngot)}), kShears, 1u);

    // b1.7.3 wool dyeing: 15 - dye_meta for all 16 colors
    for (int16_t dye = 0; dye < 16; ++dye) {
        const auto expected_wool_meta = static_cast<int16_t>(15 - dye);
        expect_craft(
            make_grid(2, 2, {S(kWool, 1, 0), S(kDye, 1, dye), E, E}),
            kWool, 1u, expected_wool_meta
        );
        expect_craft(
            make_grid(3, 3, {
                E, E, E,
                E, S(kDye, 1, dye), E,
                E, E, S(kWool, 1, static_cast<int16_t>((dye + 3) % 16))
            }),
            kWool, 1u, expected_wool_meta
        );
    }

    // Multi-dye blends: all 3 Magenta recipes + both Light Gray blends + 2-dye blends
    expect_craft(make_grid(2, 2, {S(kDye, 1, 5), S(kDye, 1, 9), E, E}), kDye, 2u, 13);
    expect_craft(make_grid(2, 2, {S(kDye, 1, 9), S(kDye, 1, 4), S(kDye, 1, 1), E}), kDye, 3u, 13);
    expect_craft(make_grid(2, 2, {S(kDye, 1, 1), S(kDye, 1, 4), S(kDye, 1, 15), S(kDye, 1, 1)}), kDye, 4u, 13);
    expect_craft(make_grid(2, 2, {S(kDye, 1, 8), S(kDye, 1, 15), E, E}), kDye, 2u, 7);
    expect_craft(make_grid(2, 2, {S(kDye, 1, 15), S(kDye, 1, 0), E, S(kDye, 1, 15)}), kDye, 3u, 7);
    expect_craft(make_grid(2, 2, {S(kDye, 1, 1), S(kDye, 1, 11), E, E}), kDye, 2u, 14);
    expect_craft(make_grid(2, 2, {S(kDye, 1, 1), S(kDye, 1, 15), E, E}), kDye, 2u, 9);
    expect_craft(make_grid(2, 2, {S(kDye, 1, 2), S(kDye, 1, 15), E, E}), kDye, 2u, 10);
    expect_craft(make_grid(2, 2, {S(kDye, 1, 4), S(kDye, 1, 15), E, E}), kDye, 2u, 12);
    expect_craft(make_grid(2, 2, {S(kDye, 1, 4), S(kDye, 1, 1), E, E}), kDye, 2u, 5);
    expect_craft(make_grid(2, 2, {S(kDye, 1, 4), S(kDye, 1, 2), E, E}), kDye, 2u, 6);
    expect_craft(make_grid(2, 2, {S(kDye, 1, 0), S(kDye, 1, 15), E, E}), kDye, 2u, 8);
}

size_t test_all_recipes_roundtrip() {
    const size_t total = rg_recipe_count();
    assert(total > 0u);
    assert(rg_recipe_get(total) == nullptr);

    for (size_t i = 0; i < total; ++i) {
        const rg_recipe_view* r = rg_recipe_get(i);
        assert(r != nullptr);
        assert(r->output.id != 0u && r->output.count > 0u);

        rg_craft_grid g{};
        g.width = 3u;
        g.height = 3u;
        if (!r->is_shapeless) {
            assert(r->width >= 1u && r->width <= 3u && r->height >= 1u && r->height <= 3u);
            for (uint8_t y = 0u; y < r->height; ++y) {
                for (uint8_t x = 0u; x < r->width; ++x) {
                    rg_stack s = r->inputs[static_cast<size_t>(y) * r->width + x];
                    if (s.meta == static_cast<int16_t>(RG_META_ANY)) {
                        s.meta = 1;
                    }
                    g.slots[static_cast<size_t>(y) * 3u + x] = s;
                }
            }
        } else {
            assert(r->input_count >= 1u && r->input_count <= 9u);
            for (uint8_t k = 0u; k < r->input_count; ++k) {
                rg_stack s = r->inputs[r->input_count - 1u - k];
                if (s.meta == static_cast<int16_t>(RG_META_ANY)) {
                    s.meta = 2;
                }
                g.slots[k] = s;
            }
        }

        rg_stack out{};
        int32_t matched_idx = -1;
        assert(rg_craft_match(&g, &out, &matched_idx));
        assert(matched_idx == static_cast<int32_t>(i));
        assert(out.id == r->output.id && out.count == r->output.count && out.meta == r->output.meta);
    }
    return total;
}

size_t test_smelting_and_fuel() {
    rg_stack out{};
    const size_t smelt_total = rg_smelt_count();
    assert(smelt_total == 10u);
    assert(rg_smelt_get(smelt_total) == nullptr);

    for (size_t i = 0; i < smelt_total; ++i) {
        const rg_smelt_view* sv = rg_smelt_get(i);
        assert(sv != nullptr);
        rg_stack in = rg::make_stack(
            sv->input_id, 1u, sv->input_meta == static_cast<int16_t>(RG_META_ANY) ? 0 : sv->input_meta
        );
        assert(rg_smelt_match(&in, &out));
        assert(out.id == sv->output.id && out.count == sv->output.count && out.meta == sv->output.meta);
    }

    // Log meta 0..2 -> Charcoal (263:1), Cactus -> Green Dye (351:2)
    for (int16_t meta = 0; meta <= 2; ++meta) {
        const rg_stack log_in = rg::make_stack(kLog, 1u, meta);
        assert(rg_smelt_match(&log_in, &out));
        assert(out.id == kCoal && out.count == 1u && out.meta == 1);
    }
    const rg_stack cactus_in = rg::make_stack(kCactus, 1u, 0);
    assert(rg_smelt_match(&cactus_in, &out));
    assert(out.id == kDye && out.count == 1u && out.meta == 2);

    const rg_stack empty_in = rg::empty_stack();
    const rg_stack dirt_in = rg::make_stack(kDirt, 1u, 0);
    assert(!rg_smelt_match(&empty_in, &out));
    assert(!rg_smelt_match(&dirt_in, &out));
    assert(!rg_smelt_match(nullptr, &out));

    // Fuel burn ticks
    assert(rg_fuel_burn_ticks(kStick) == 100u);
    assert(rg_fuel_burn_ticks(kSapling) == 100u);
    assert(rg_fuel_burn_ticks(kPlanks) == 300u);
    assert(rg_fuel_burn_ticks(kLog) == 300u);
    assert(rg_fuel_burn_ticks(kCraftingTable) == 300u);
    assert(rg_fuel_burn_ticks(kChest) == 300u);
    assert(rg_fuel_burn_ticks(kWoodPickaxe) == 300u);
    assert(rg_fuel_burn_ticks(kBowl) == 300u);
    assert(rg_fuel_burn_ticks(kCoal) == 1600u);
    assert(rg_fuel_burn_ticks(kLavaBucket) == 20000u);
    assert(rg_fuel_burn_ticks(kStone) == 0u);
    assert(rg_fuel_burn_ticks(kBucket) == 0u);
    assert(rg_fuel_burn_ticks(kAir) == 0u);
    return smelt_total;
}

void test_mining_rules() {
    // Obsidian: 38 ticks Diamond (harvestable) vs 167 ticks Iron (not harvestable), Gold cannot harvest
    assert(approx_eq(rg_block_get(kObsidian)->hardness, 10.0f));
    assert(rg_can_harvest(kObsidian, kDiamondPickaxe));
    assert(!rg_can_harvest(kObsidian, kIronPickaxe));
    assert(!rg_can_harvest(kObsidian, kGoldPickaxe));
    assert(!rg_can_harvest(kObsidian, 0u));
    assert(rg_break_ticks(kObsidian, kDiamondPickaxe, false, true) == 38);
    assert(rg_break_ticks(kObsidian, kIronPickaxe, false, true) == 167);
    assert(rg_break_ticks(kObsidian, kGoldPickaxe, false, true) == 84);

    // Gold Pickaxe: 12.0f speed on Stone, harvests Stone/Coal only
    assert(approx_eq(rg_mining_speed(kStone, kGoldPickaxe, false, true), 12.0f));
    assert(rg_can_harvest(kStone, kGoldPickaxe));
    assert(rg_can_harvest(kCoalOre, kGoldPickaxe));
    assert(!rg_can_harvest(kIronOre, kGoldPickaxe));
    assert(!rg_can_harvest(kGoldOre, kGoldPickaxe));
    assert(!rg_can_harvest(kDiamondOre, kGoldPickaxe));
    assert(!rg_can_harvest(kRedstoneOre, kGoldPickaxe));
    assert(!rg_can_harvest(kRedstoneOreLit, kGoldPickaxe));
    assert(!rg_can_harvest(kLapisOre, kGoldPickaxe));

    // Shears & Sword special speeds
    assert(approx_eq(rg_mining_speed(kWeb, kShears, false, true), 15.0f));
    assert(approx_eq(rg_mining_speed(kLeaves, kShears, false, true), 15.0f));
    assert(approx_eq(rg_mining_speed(kWool, kShears, false, true), 5.0f));
    assert(approx_eq(rg_mining_speed(kWeb, kIronSword, false, true), 15.0f));
    assert(approx_eq(rg_mining_speed(kStone, kIronSword, false, true), 1.5f));
    assert(rg_can_harvest(kWeb, kShears));
    assert(rg_can_harvest(kWeb, kWoodSword));
    assert(!rg_can_harvest(kWeb, 0u));

    // Combined in_water && !on_ground = 25x penalty (0.04x speed)
    assert(approx_eq(rg_mining_speed(kDirt, 0u, false, true), 1.0f));
    assert(approx_eq(rg_mining_speed(kDirt, 0u, true, true), 0.2f));
    assert(approx_eq(rg_mining_speed(kDirt, 0u, false, false), 0.2f));
    assert(approx_eq(rg_mining_speed(kDirt, 0u, true, false), 0.04f));
    assert(approx_eq(rg_mining_speed(kStone, kIronPickaxe, true, false), 6.0f * 0.04f));

    // Bedrock (-1) & instant break (0)
    assert(rg_break_ticks(kBedrock, kDiamondPickaxe, false, true) == -1);
    assert(rg_break_ticks(kTorch, 0u, false, true) == 0);
}

} // namespace

int main() {
    const uint32_t rejections = test_adversarial_rejections();
    test_offsets_mirrors_and_dyes();
    const size_t recipes = test_all_recipes_roundtrip();
    const size_t smelts = test_smelting_and_fuel();
    test_mining_rules();

    std::printf(
        "test_crafting_mining stats: recipes=%zu smelts=%zu adversarial_rejections=%u\n",
        recipes, smelts, rejections
    );
    std::puts("test_crafting_mining: ALL CHECKS PASSED");
    return 0;
}
