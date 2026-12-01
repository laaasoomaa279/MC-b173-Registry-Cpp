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
#include <cstring>

namespace {

using namespace rg::id;

bool approx_eq(float a, float b, float eps = 1e-5f) {
    return std::fabs(a - b) <= eps;
}

const char* tool_name(rg_tool_kind k) {
    switch (k) {
    case RG_TOOL_NONE:    return "None";
    case RG_TOOL_PICKAXE: return "Pickaxe";
    case RG_TOOL_SHOVEL:  return "Shovel";
    case RG_TOOL_AXE:     return "Axe";
    case RG_TOOL_SWORD:   return "Sword";
    case RG_TOOL_HOE:     return "Hoe";
    case RG_TOOL_SHEARS:  return "Shears";
    }
    return "?";
}

const char* tier_name(rg_tool_tier t) {
    switch (t) {
    case RG_TIER_NONE:    return "None";
    case RG_TIER_WOOD:    return "Wood";
    case RG_TIER_STONE:   return "Stone";
    case RG_TIER_IRON:    return "Iron";
    case RG_TIER_DIAMOND: return "Diamond";
    case RG_TIER_GOLD:    return "Gold";
    }
    return "?";
}

const char* piston_name(rg_piston_reaction p) {
    switch (p) {
    case RG_PISTON_PUSH:  return "PUSH";
    case RG_PISTON_BREAK: return "BREAK";
    case RG_PISTON_BLOCK: return "BLOCK";
    }
    return "?";
}

void print_banner(const char* title) {
    std::printf("\n+==============================================================================+\n");
    std::printf("| %-76s |\n", title);
    std::printf("+==============================================================================+\n");
}

void print_block_card(const char* label, uint16_t id, uint8_t meta = 0u) {
    const rg_block_def* b = rg_block_get(id);
    const rg_material_def* m = (b != nullptr) ? rg_material_get(b->material) : nullptr;
    assert(b != nullptr && m != nullptr);

    rg_aabb col{}, sel{};
    const bool has_col = rg_block_collision_box(id, meta, &col);
    const bool has_sel = rg_block_selection_box(id, meta, &sel);
    rg_stack drop{};
    const bool has_drop = rg_block_drop(id, meta, 0u, &drop);

    std::printf("+-- [BLOCK %-3u] %-20s (%-22s) -----------------+\n",
                static_cast<unsigned>(id), label, b->name_key);
    std::printf("| Material : %-10s | Piston: %-5s | Hard: %5.2f | Blast: %7.1f         |\n",
                m->name, piston_name(m->piston_reaction),
                static_cast<double>(b->hardness), static_cast<double>(b->blast_resistance));
    std::printf("| Tool     : %-7s (%-7s) | Tex: %3d | Stack: %2u | Flags: S=%d O=%d F=%d     |\n",
                tool_name(b->preferred_tool), tier_name(b->min_harvest_tier),
                static_cast<int>(b->base_texture), static_cast<unsigned>(rg_item_max_stack(id)),
                rg_block_is_solid(id) ? 1 : 0, rg_block_is_opaque(id) ? 1 : 0,
                rg_block_is_flammable(id) ? 1 : 0);
    if (has_col) {
        std::printf("| CollBox  : [%.4f..%.4f, %.4f..%.4f, %.4f..%.4f]                  |\n",
                    static_cast<double>(col.min_x), static_cast<double>(col.max_x),
                    static_cast<double>(col.min_y), static_cast<double>(col.max_y),
                    static_cast<double>(col.min_z), static_cast<double>(col.max_z));
    } else {
        std::printf("| CollBox  : <none>                                                            |\n");
    }
    if (has_sel) {
        std::printf("| SelBox   : [%.4f..%.4f, %.4f..%.4f, %.4f..%.4f]                  |\n",
                    static_cast<double>(sel.min_x), static_cast<double>(sel.max_x),
                    static_cast<double>(sel.min_y), static_cast<double>(sel.max_y),
                    static_cast<double>(sel.min_z), static_cast<double>(sel.max_z));
    }
    if (has_drop) {
        std::printf("| Drop(m=%u): id=%-4u meta=%-2d count=%-2u                                          |\n",
                    static_cast<unsigned>(meta), static_cast<unsigned>(drop.id),
                    static_cast<int>(drop.meta), static_cast<unsigned>(drop.count));
    } else {
        std::printf("| Drop(m=%u): <nothing>                                                         |\n",
                    static_cast<unsigned>(meta));
    }
    std::printf("+------------------------------------------------------------------------------+\n");
}

void print_item_card(const char* label, uint16_t id) {
    const rg_item_def* it = rg_item_get(id);
    assert(it != nullptr);

    std::printf("+-- [ITEM %-4u] %-20s (%-21s) ------------------+\n",
                static_cast<unsigned>(id), label, it->name_key);
    std::printf("| Stack    : %-2u | MaxDmg: %-4u | Icon: %3d | 3D: %-3s | Container: %-4u         |\n",
                static_cast<unsigned>(it->max_stack_size), static_cast<unsigned>(it->max_damage),
                static_cast<int>(it->base_icon), it->is_full_3d ? "yes" : "no",
                static_cast<unsigned>(it->container_item_id));
    std::printf("| Tool     : %-7s (%-7s) | Eff: %5.1f | Atk: %-2u | Heal: %-2u | IsBlk: %-3s  |\n",
                tool_name(it->tool_kind), tier_name(it->tool_tier),
                static_cast<double>(it->tool_efficiency), static_cast<unsigned>(it->attack_damage),
                static_cast<unsigned>(it->heal_amount), rg_item_is_block(id) ? "yes" : "no");
    std::printf("+------------------------------------------------------------------------------+\n");
}

void verify_section_1_profiles() {
    print_banner("SECTION 1: LITERAL INPUT -> OUTPUT PROFILE CARDS (BETA 1.7.3)");

    // 1. Obsidian
    const rg_block_def* obs = rg_block_get(kObsidian);
    assert(obs != nullptr && std::strcmp(obs->name_key, "tile.obsidian") == 0);
    assert(obs->material == RG_MAT_ROCK && obs->render_shape == RG_SHAPE_CUBE);
    assert(approx_eq(obs->hardness, 10.0f) && approx_eq(obs->blast_resistance, 2000.0f));
    assert(obs->preferred_tool == RG_TOOL_PICKAXE && obs->min_harvest_tier == RG_TIER_DIAMOND);
    assert(obs->base_texture == 37 && rg_item_max_stack(kObsidian) == 64u);
    rg_stack drop{};
    assert(rg_block_drop(kObsidian, 0u, 0u, &drop) && drop.id == kObsidian && drop.count == 1u);
    print_block_card("Obsidian", kObsidian);

    // 2. Fence
    const rg_block_def* fence = rg_block_get(kFence);
    assert(fence != nullptr && std::strcmp(fence->name_key, "tile.fence") == 0);
    assert(fence->material == RG_MAT_WOOD && fence->render_shape == RG_SHAPE_FENCE);
    assert(approx_eq(fence->hardness, 2.0f) && approx_eq(fence->blast_resistance, 5.0f));
    assert(rg_block_is_solid(kFence) && !rg_block_is_opaque(kFence) && rg_block_is_flammable(kFence));
    rg_aabb fcol{}, fsel{};
    assert(rg_block_collision_box(kFence, 0u, &fcol) && approx_eq(fcol.max_y, 1.5f));
    assert(rg_block_selection_box(kFence, 0u, &fsel) && approx_eq(fsel.max_y, 1.0f));
    assert(rg_fuel_burn_ticks(kFence) == 300u);
    print_block_card("Fence", kFence);

    // 3. Soul Sand
    const rg_block_def* soul = rg_block_get(kSoulSand);
    assert(soul != nullptr && std::strcmp(soul->name_key, "tile.hellsand") == 0);
    assert(soul->material == RG_MAT_SAND && (soul->flags & RG_BF_SLOW_MOTION) != 0u);
    assert(approx_eq(soul->hardness, 0.5f) && soul->preferred_tool == RG_TOOL_SHOVEL);
    assert(soul->base_texture == 104);
    rg_aabb scol{};
    assert(rg_block_collision_box(kSoulSand, 0u, &scol) && approx_eq(scol.max_y, 0.875f));
    print_block_card("Soul Sand", kSoulSand);

    // 4. Cake (Block & Item)
    const rg_block_def* cake_b = rg_block_get(kCakeBlock);
    const rg_item_def* cake_i = rg_item_get(kCakeItem);
    assert(cake_b != nullptr && std::strcmp(cake_b->name_key, "tile.cake") == 0);
    assert(cake_b->material == RG_MAT_CAKE && approx_eq(cake_b->hardness, 0.5f));
    assert(rg_material_get(RG_MAT_CAKE)->piston_reaction == RG_PISTON_BREAK);
    assert(!rg_block_drop(kCakeBlock, 0u, 0u, &drop));
    assert(cake_i != nullptr && std::strcmp(cake_i->name_key, "item.cake") == 0);
    assert(cake_i->max_stack_size == 1u && cake_i->base_icon == 29);
    print_block_card("Cake (Block)", kCakeBlock);
    print_item_card("Cake (Item)", kCakeItem);

    // 5. Bed (Block & Item)
    const rg_block_def* bed_b = rg_block_get(kBedBlock);
    const rg_item_def* bed_i = rg_item_get(kBedItem);
    assert(bed_b != nullptr && std::strcmp(bed_b->name_key, "tile.bed") == 0);
    assert(bed_b->material == RG_MAT_CLOTH && bed_b->render_shape == RG_SHAPE_BED);
    assert(approx_eq(bed_b->hardness, 0.2f));
    rg_aabb bcol{};
    assert(rg_block_collision_box(kBedBlock, 0u, &bcol) && approx_eq(bcol.max_y, 9.0f / 16.0f));
    assert(rg_block_texture(kBedBlock, 0u, RG_FACE_POS_Y) == 134);
    assert(rg_block_texture(kBedBlock, 8u, RG_FACE_POS_Y) == 135);
    assert(rg_block_drop(kBedBlock, 0u, 0u, &drop) && drop.id == kBedItem && drop.count == 1u);
    assert(bed_i != nullptr && bed_i->max_stack_size == 1u && bed_i->base_icon == 45);
    print_block_card("Bed (Block)", kBedBlock);
    print_item_card("Bed (Item)", kBedItem);

    // 6. Sticky Piston
    const rg_block_def* piston = rg_block_get(kStickyPiston);
    assert(piston != nullptr && std::strcmp(piston->name_key, "tile.pistonStickyBase") == 0);
    assert(piston->material == RG_MAT_PISTON && piston->render_shape == RG_SHAPE_PISTON_BASE);
    assert(rg_material_get(RG_MAT_PISTON)->piston_reaction == RG_PISTON_BLOCK);
    assert(rg_block_texture(kStickyPiston, 1u, RG_FACE_POS_Y) == 106);
    assert(rg_block_texture(kStickyPiston, 9u, RG_FACE_POS_Y) == 110);
    assert(rg_block_texture(kStickyPiston, 1u, RG_FACE_NEG_Y) == 109);
    print_block_card("Sticky Piston", kStickyPiston);

    // 7. Diamond Pickaxe
    const rg_item_def* dpick = rg_item_get(kDiamondPickaxe);
    assert(dpick != nullptr && std::strcmp(dpick->name_key, "item.pickaxeDiamond") == 0);
    assert(dpick->max_stack_size == 1u && dpick->max_damage == 1561u && dpick->base_icon == 99);
    assert(dpick->tool_kind == RG_TOOL_PICKAXE && dpick->tool_tier == RG_TIER_DIAMOND);
    assert(approx_eq(dpick->tool_efficiency, 8.0f) && dpick->attack_damage == 5u && dpick->is_full_3d);
    print_item_card("Diamond Pickaxe", kDiamondPickaxe);

    // 8. Gold Pickaxe
    const rg_item_def* gpick = rg_item_get(kGoldPickaxe);
    assert(gpick != nullptr && std::strcmp(gpick->name_key, "item.pickaxeGold") == 0);
    assert(gpick->max_stack_size == 1u && gpick->max_damage == 32u && gpick->base_icon == 100);
    assert(gpick->tool_kind == RG_TOOL_PICKAXE && gpick->tool_tier == RG_TIER_GOLD);
    assert(approx_eq(gpick->tool_efficiency, 12.0f) && gpick->attack_damage == 2u && gpick->is_full_3d);
    print_item_card("Gold Pickaxe", kGoldPickaxe);

    // 9. Cookie
    const rg_item_def* cookie = rg_item_get(kCookie);
    assert(cookie != nullptr && std::strcmp(cookie->name_key, "item.cookie") == 0);
    assert(cookie->max_stack_size == 8u && cookie->heal_amount == 1u && cookie->base_icon == 92);
    print_item_card("Cookie", kCookie);

    // 10. Milk Bucket
    const rg_item_def* milk = rg_item_get(kMilkBucket);
    assert(milk != nullptr && std::strcmp(milk->name_key, "item.milk") == 0);
    assert(milk->max_stack_size == 1u && milk->base_icon == 77 && milk->container_item_id == kBucket);
    print_item_card("Milk Bucket", kMilkBucket);

    // 11. Record 13
    const rg_item_def* rec13 = rg_item_get(kRecord13);
    assert(rg_item_exists(kRecord13) && !rg_item_is_block(kRecord13));
    assert(rec13 != nullptr && std::strcmp(rec13->name_key, "item.record13") == 0);
    assert(rec13->max_stack_size == 1u && rec13->base_icon == 240);
    print_item_card("Record 13", kRecord13);
}

const char* token_for_stack(const rg_stack& s, char* scratch, size_t scratch_sz) {
    if (s.id == 0u || s.count == 0u) {
        return "---";
    }
    switch (s.id) {
    case kStone:         return "STN";
    case kPiston:        return "PST";
    case kRedstoneTorchOn: return "TOR";
    case kIronIngot:     return "IRN";
    case kGoldIngot:     return "GLD";
    case kRedstoneDust:  return "RED";
    case kWheat:         return "WHT";
    case kMilkBucket:    return "MLK";
    case kSlimeball:     return "SLM";
    case kEgg:           return "EGG";
    case kSugar:         return "SUG";
    case kDye:
        switch (s.meta) {
        case 1:  return "D01"; // Rose Red
        case 4:  return "LAP"; // Lapis Lazuli
        case 5:  return "PUR"; // Purple Dye
        case 9:  return "PNK"; // Pink Dye
        case 15: return "BON"; // Bone Meal
        default: break;
        }
        break;
    default:
        break;
    }
    std::snprintf(scratch, scratch_sz, "%u:%d", static_cast<unsigned>(s.id), static_cast<int>(s.meta));
    return scratch;
}

size_t inspect_recipes_for(const char* label, uint16_t out_id, int16_t out_meta, size_t expected_matches) {
    const size_t total = rg_recipe_count();
    size_t found = 0;

    for (size_t i = 0; i < total; ++i) {
        const rg_recipe_view* r = rg_recipe_get(i);
        assert(r != nullptr);
        if (r->output.id != out_id || r->output.meta != out_meta) {
            continue;
        }
        ++found;

        rg_craft_grid grid{};
        if (!r->is_shapeless) {
            const uint8_t dim = (r->width <= 2u && r->height <= 2u) ? 2u : 3u;
            grid.width = dim;
            grid.height = dim;
            for (uint8_t y = 0; y < r->height; ++y) {
                for (uint8_t x = 0; x < r->width; ++x) {
                    rg_stack st = r->inputs[static_cast<size_t>(y) * r->width + x];
                    if (st.id != 0u && st.meta == static_cast<int16_t>(RG_META_ANY)) {
                        st.meta = 0;
                    }
                    grid.slots[static_cast<size_t>(y) * dim + x] = st;
                }
            }
        } else {
            const uint8_t dim = (r->input_count <= 4u) ? 2u : 3u;
            grid.width = dim;
            grid.height = dim;
            for (uint8_t k = 0; k < r->input_count; ++k) {
                rg_stack st = r->inputs[k];
                if (st.id != 0u && st.meta == static_cast<int16_t>(RG_META_ANY)) {
                    st.meta = 0;
                }
                grid.slots[k] = st;
            }
        }

        rg_stack matched_out{};
        int32_t matched_idx = -1;
        const bool ok = rg_craft_match(&grid, &matched_out, &matched_idx);
        assert(ok);
        assert(matched_out.id == r->output.id);
        assert(matched_out.meta == r->output.meta);
        assert(matched_out.count == r->output.count);
        assert(matched_idx >= 0 && static_cast<size_t>(matched_idx) == i);

        std::printf("Recipe #%03zu | %-18s -> id=%u meta=%d x%u | %-9s (%ux%u)\n",
                    i, label, static_cast<unsigned>(r->output.id),
                    static_cast<int>(r->output.meta), static_cast<unsigned>(r->output.count),
                    r->is_shapeless ? "Shapeless" : "Shaped",
                    static_cast<unsigned>(grid.width), static_cast<unsigned>(grid.height));
        for (uint8_t y = 0; y < grid.height; ++y) {
            std::printf("   ");
            for (uint8_t x = 0; x < grid.width; ++x) {
                char buf[16]{};
                const char* tok = token_for_stack(grid.slots[static_cast<size_t>(y) * grid.width + x], buf, sizeof(buf));
                std::printf("[%s]", tok);
            }
            std::printf("\n");
        }
    }

    assert(found == expected_matches);
    return found;
}

void verify_section_2_reverse_recipes() {
    print_banner("SECTION 2: REVERSE RECIPE LOOKUP & ROUND-TRIP MATRIX VERIFICATION");
    std::printf("Legend: SLM=Slimeball PST=Piston MLK=Milk SUG=Sugar EGG=Egg WHT=Wheat\n");
    std::printf("        IRN=IronIngot GLD=GoldIngot RED=Redstone TOR=RedstoneTorch STN=Stone\n");
    std::printf("        PUR=PurpleDye PNK=PinkDye LAP=Lapis(4) D01=RedDye(1) BON=BoneMeal(15)\n");
    std::printf("--------------------------------------------------------------------------------\n");

    inspect_recipes_for("Sticky Piston",      kStickyPiston, 0,  1u);
    inspect_recipes_for("Cake",               kCakeItem,     0,  1u);
    inspect_recipes_for("Compass",            kCompass,      0,  1u);
    inspect_recipes_for("Clock",              kClock,        0,  1u);
    inspect_recipes_for("Redstone Repeater",  kRepeaterItem, 0,  1u);
    inspect_recipes_for("Magenta Dye (m=13)", kDye,          13, 3u);
}

void verify_section_3_states_and_mining() {
    print_banner("SECTION 3: MULTI-STATE & MINING RULES MATRIX DUMP");

    // 3A. Cake bite boxes (meta 0..6)
    std::printf("\n[3A] Cake State Matrix (kCakeBlock = 92, meta 0..6)\n");
    std::printf("+------+----------+----------+----------+-----------+\n");
    std::printf("| Meta |  min_x   |  max_x   |  max_y   | NEG_X Tex |\n");
    std::printf("+------+----------+----------+----------+-----------+\n");
    for (uint8_t meta = 0u; meta <= 6u; ++meta) {
        rg_aabb sel{}, col{};
        assert(rg_block_selection_box(kCakeBlock, meta, &sel));
        assert(rg_block_collision_box(kCakeBlock, meta, &col));
        const float exp_min_x = (1.0f + static_cast<float>(meta) * 2.0f) / 16.0f;
        assert(approx_eq(sel.min_x, exp_min_x) && approx_eq(col.min_x, exp_min_x));
        assert(approx_eq(sel.max_x, 15.0f / 16.0f) && approx_eq(sel.max_y, 0.5f));
        const int16_t neg_x_tex = rg_block_texture(kCakeBlock, meta, RG_FACE_NEG_X);
        const int16_t exp_tex = (meta > 0u) ? 123 : 122;
        assert(neg_x_tex == exp_tex);
        std::printf("|  %2u  |  %6.4f  |  %6.4f  |  %6.4f  |    %3d    |\n",
                    static_cast<unsigned>(meta),
                    static_cast<double>(sel.min_x),
                    static_cast<double>(sel.max_x),
                    static_cast<double>(sel.max_y),
                    static_cast<int>(neg_x_tex));
    }
    std::printf("+------+----------+----------+----------+-----------+\n");

    // 3B. Snow Layer heights (meta 0..7)
    std::printf("\n[3B] Snow Layer State Matrix (kSnowLayer = 78, meta 0..7)\n");
    std::printf("+------+-----------+-----------+-----------+\n");
    std::printf("| Meta | Sel max_y | Collides? | Col max_y |\n");
    std::printf("+------+-----------+-----------+-----------+\n");
    for (uint8_t meta = 0u; meta <= 7u; ++meta) {
        rg_aabb sel{}, col{};
        assert(rg_block_selection_box(kSnowLayer, meta, &sel));
        const float exp_sel_y = static_cast<float>(meta + 1u) * 2.0f / 16.0f;
        assert(approx_eq(sel.max_y, exp_sel_y));
        const bool collides = rg_block_collision_box(kSnowLayer, meta, &col);
        assert(collides == (meta >= 3u));
        if (collides) {
            assert(approx_eq(col.max_y, 0.5f));
            std::printf("|  %2u  |   %5.3f   |    yes    |   %5.3f   |\n",
                        static_cast<unsigned>(meta),
                        static_cast<double>(sel.max_y),
                        static_cast<double>(col.max_y));
        } else {
            std::printf("|  %2u  |   %5.3f   |    no     |    ---    |\n",
                        static_cast<unsigned>(meta),
                        static_cast<double>(sel.max_y));
        }
    }
    std::printf("+------+-----------+-----------+-----------+\n");

    // 3C. Mining break-ticks matrix
    struct BlockRow {
        const char* name;
        uint16_t    block_id;
        uint16_t    best_tool;
        int32_t     expected[9]; // Hand, Wood, Stone, Iron, Diamond, Gold, Shears, Water(Best), Air(Best)
    };
    const BlockRow rows[] = {
        {"Stone",    kStone,   kDiamondPickaxe, {150,  23,  12,   8,  6,  4, 150,  29,  29}},
        {"Iron Ore", kIronOre, kDiamondPickaxe, {300, 150,  23,  15, 12, 25, 300,  57,  57}},
        {"Obsidian", kObsidian,kDiamondPickaxe, {1000,500, 250, 167, 38, 84,1000, 188, 188}},
        {"Wool",     kWool,    kShears,         { 24,  24,  24,  24, 24, 24,   5,  24,  24}},
        {"Web",      kWeb,     kShears,         {400, 400, 400, 400,400,400,   8,  40,  40}},
        {"Bedrock",  kBedrock, kAir,            { -1,  -1,  -1,  -1, -1, -1,  -1,  -1,  -1}},
    };
    const uint16_t tools[7] = {
        kAir, kWoodPickaxe, kStonePickaxe, kIronPickaxe, kDiamondPickaxe, kGoldPickaxe, kShears
    };

    std::printf("\n[3C] Break Ticks Matrix (Water & Air columns use optimal tool per block)\n");
    std::printf("+----------+------+------+-------+------+---------+------+--------+-------+-------+\n");
    std::printf("| Block    | Hand | Wood | Stone | Iron | Diamond | Gold | Shears | Water |  Air  |\n");
    std::printf("+----------+------+------+-------+------+---------+------+--------+-------+-------+\n");
    for (const BlockRow& row : rows) {
        int32_t actual[9]{};
        for (size_t c = 0; c < 7u; ++c) {
            actual[c] = rg_break_ticks(row.block_id, tools[c], false, true);
            assert(actual[c] == row.expected[c]);
        }
        actual[7] = rg_break_ticks(row.block_id, row.best_tool, true, true);
        actual[8] = rg_break_ticks(row.block_id, row.best_tool, false, false);
        assert(actual[7] == row.expected[7]);
        assert(actual[8] == row.expected[8]);

        std::printf("| %-8s | %4d | %4d | %5d | %4d | %7d | %4d | %6d | %5d | %5d |\n",
                    row.name,
                    static_cast<int>(actual[0]), static_cast<int>(actual[1]),
                    static_cast<int>(actual[2]), static_cast<int>(actual[3]),
                    static_cast<int>(actual[4]), static_cast<int>(actual[5]),
                    static_cast<int>(actual[6]), static_cast<int>(actual[7]),
                    static_cast<int>(actual[8]));
    }
    std::printf("+----------+------+------+-------+------+---------+------+--------+-------+-------+\n\n");
}

} // namespace

int main() {
    verify_section_1_profiles();
    verify_section_2_reverse_recipes();
    verify_section_3_states_and_mining();
    std::puts("test_inspect: ALL CHECKS PASSED");
    return 0;
}
