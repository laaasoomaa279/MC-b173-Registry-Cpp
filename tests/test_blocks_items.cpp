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

void assert_box_eq(const rg_aabb& a, const rg_aabb& b) {
    assert(approx_eq(a.min_x, b.min_x));
    assert(approx_eq(a.min_y, b.min_y));
    assert(approx_eq(a.min_z, b.min_z));
    assert(approx_eq(a.max_x, b.max_x));
    assert(approx_eq(a.max_y, b.max_y));
    assert(approx_eq(a.max_z, b.max_z));
}

rg_face opp_face(rg_face f) {
    switch (f) {
        case RG_FACE_NEG_Y: return RG_FACE_POS_Y;
        case RG_FACE_POS_Y: return RG_FACE_NEG_Y;
        case RG_FACE_NEG_Z: return RG_FACE_POS_Z;
        case RG_FACE_POS_Z: return RG_FACE_NEG_Z;
        case RG_FACE_NEG_X: return RG_FACE_POS_X;
        case RG_FACE_POS_X: return RG_FACE_NEG_X;
    }
    return RG_FACE_POS_Z;
}

uint32_t test_materials() {
    const auto mats = rg::materials_table();
    assert(mats.size() == static_cast<size_t>(RG_MAT_COUNT));
    assert(mats.size() == 28u);

    for (size_t i = 0; i < mats.size(); ++i) {
        const auto mat_id = static_cast<rg_material_id>(i);
        const rg_material_def* m = rg_material_get(mat_id);
        assert(m != nullptr);
        assert(m->id == mat_id);
        assert(m->name != nullptr && m->name[0] != '\0');
        assert(std::strcmp(rg_material_name(mat_id), m->name) == 0);
        assert(mats[i].id == mat_id);
    }

    assert(rg_material_get(static_cast<rg_material_id>(-1)) == nullptr);
    assert(rg_material_get(RG_MAT_COUNT) == nullptr);
    assert(rg_material_name(RG_MAT_COUNT)[0] == '\0');

    assert(!rg_material_get(RG_MAT_AIR)->is_solid);
    assert(rg_material_get(RG_MAT_WATER)->is_liquid);
    assert(rg_material_get(RG_MAT_LAVA)->is_liquid);
    assert(rg_material_get(RG_MAT_WOOD)->is_flammable);
    assert(rg_material_get(RG_MAT_CLOTH)->is_flammable);
    assert(rg_material_get(RG_MAT_ROCK)->requires_tool);
    assert(rg_material_get(RG_MAT_IRON)->requires_tool);
    assert(rg_material_get(RG_MAT_LEAVES)->piston_reaction == RG_PISTON_BREAK);
    assert(rg_material_get(RG_MAT_PORTAL)->piston_reaction == RG_PISTON_BLOCK);
    assert(rg_material_get(RG_MAT_PISTON)->piston_reaction == RG_PISTON_BLOCK);
    return static_cast<uint32_t>(mats.size());
}

uint32_t test_blocks_exhaustive() {
    const auto blocks = rg::blocks_table();
    assert(blocks.size() == 97u);

    for (uint16_t id = 0u; id <= static_cast<uint16_t>(RG_BLOCK_MAX_ID); ++id) {
        assert(rg_block_exists(id));
        const rg_block_def* b = rg_block_get(id);
        assert(b != nullptr);
        assert(b->id == id);
        assert(b->name_key != nullptr && b->name_key[0] != '\0');
        assert(b->material < RG_MAT_COUNT);
        assert(b->light_emission <= 15u);
        assert(b->slipperiness > 0.0f);
        assert(blocks[id].id == id);
        assert(rg_block_find_by_name(b->name_key) == static_cast<int32_t>(id));
        assert(rg_item_is_block(id) == (id >= 1u));
        assert(rg_block_is_solid(id) == ((b->flags & RG_BF_SOLID) != 0u));
        assert(rg_block_is_opaque(id) == ((b->flags & RG_BF_OPAQUE_CUBE) != 0u));
        const rg_material_def* mat = rg_material_get(b->material);
        assert(rg_block_is_flammable(id) == (b->fire_encouragement > 0u || mat->is_flammable));
    }

    assert(!rg_block_exists(97u));
    assert(rg_block_get(97u) == nullptr);
    assert(!rg_block_exists(65535u));
    assert(rg_block_find_by_name(nullptr) == -1);
    assert(rg_block_find_by_name("") == -1);
    assert(rg_block_find_by_name("tile.nonexistent") == -1);
    assert(rg_block_texture(97u, 0u, RG_FACE_POS_Y) == static_cast<int16_t>(RG_TEX_NONE));
    assert(rg_block_texture(kAir, 0u, RG_FACE_POS_Y) == static_cast<int16_t>(RG_TEX_NONE));
    assert(rg_block_texture(kPistonMoving, 0u, RG_FACE_POS_Y) == static_cast<int16_t>(RG_TEX_NONE));

    assert(approx_eq(rg_block_get(kObsidian)->hardness, 10.0f));
    assert(rg_block_get(kObsidian)->min_harvest_tier == RG_TIER_DIAMOND);
    assert(rg_block_get(kBedrock)->hardness < 0.0f);
    assert(rg_block_get(kIce)->slipperiness > 0.9f);
    return static_cast<uint32_t>(blocks.size());
}

void test_items_and_gaps_exhaustive(uint32_t* out_valid_count, uint32_t* out_gap_count) {
    const auto items = rg::items_table();
    assert(items.size() == 203u);

    uint32_t valid_count = 0u;
    uint32_t gap_count = 0u;
    uint32_t food_count = 0u;

    for (uint32_t raw = 0u; raw <= 65535u; ++raw) {
        const auto id = static_cast<uint16_t>(raw);
        const bool expected_valid =
            (raw <= 96u) || (raw >= 256u && raw <= 359u) || (raw >= 2256u && raw <= 2257u);
        const int32_t slot = rg::item_id_to_slot(id);

        if (expected_valid) {
            assert(rg_item_exists(id));
            assert(slot == static_cast<int32_t>(valid_count));
            const rg_item_def* def = rg_item_get(id);
            assert(def != nullptr);
            assert(def->id == id);
            assert(items[static_cast<size_t>(slot)].id == id);
            assert(def->name_key != nullptr && def->name_key[0] != '\0');
            assert(rg_item_find_by_name(def->name_key) == static_cast<int32_t>(id));
            assert(rg_item_max_stack(id) == def->max_stack_size);
            assert(rg_item_max_damage(id) == def->max_damage);
            assert(rg_item_is_block(id) == (raw >= 1u && raw <= 96u));
            if (def->heal_amount > 0u) {
                ++food_count;
                assert(def->max_stack_size == (id == kCookie ? 8u : 1u));
            }
            ++valid_count;
        } else {
            assert(!rg_item_exists(id));
            assert(slot == -1);
            assert(rg_item_get(id) == nullptr);
            assert(rg_item_max_stack(id) == 0u);
            assert(rg_item_max_damage(id) == 0u);
            assert(!rg_item_is_block(id));
            assert(rg_item_icon(id, 0) == static_cast<int16_t>(RG_TEX_NONE));
            ++gap_count;
        }
    }

    assert(valid_count == 203u);
    assert(gap_count == 65536u - 203u);
    assert(food_count == 9u);
    assert(rg_item_find_by_name(nullptr) == -1);
    assert(rg_item_find_by_name("") == -1);
    assert(rg_item_find_by_name("item.nonexistent") == -1);

    // Containers, stack rules, dyes, coal/charcoal
    assert(rg_item_get(kWaterBucket)->container_item_id == kBucket);
    assert(rg_item_get(kLavaBucket)->container_item_id == kBucket);
    assert(rg_item_get(kMilkBucket)->container_item_id == kBucket);
    assert(rg_item_get(kMushroomStew)->container_item_id == kBowl);
    assert(rg_item_get(kBucket)->container_item_id == 0u);
    assert(rg_item_get(kApple)->container_item_id == 0u);

    assert(rg_item_max_stack(kCookie) == 8u);
    assert(rg_item_max_stack(kSnowball) == 16u);
    assert(rg_item_max_stack(kEgg) == 16u);
    assert(rg_item_max_stack(kCakeItem) == 1u);
    assert(rg_item_max_stack(kRecord13) == 1u);
    assert(rg_item_max_stack(kRecordCat) == 1u);

    bool seen_dye[256]{};
    for (int16_t meta = 0; meta < 16; ++meta) {
        const int16_t icon = rg_item_icon(kDye, meta);
        assert(icon >= 0 && icon < 256);
        assert(!seen_dye[icon]);
        seen_dye[icon] = true;
    }
    assert(rg_item_icon(kCoal, 0) == 7);
    assert(rg_item_icon(kCoal, 1) == 7);

    *out_valid_count = valid_count;
    *out_gap_count = gap_count;
}

void test_multistate_blocks() {
    // Bed: all 8 foot/head directional states across all 6 faces
    static constexpr rg_face kHoriz[4] = {
        RG_FACE_POS_Z, RG_FACE_NEG_X, RG_FACE_NEG_Z, RG_FACE_POS_X
    };
    static constexpr uint8_t kBedMetas[8] = {0u, 1u, 2u, 3u, 8u, 9u, 10u, 11u};
    for (uint8_t meta : kBedMetas) {
        const bool is_head = (meta & 8u) != 0u;
        const rg_face head_dir = kHoriz[meta & 3u];
        const rg_face foot_dir = opp_face(head_dir);
        for (int f = 0; f < 6; ++f) {
            const auto face = static_cast<rg_face>(f);
            const int16_t tex = rg_block_texture(kBedBlock, meta, face);
            if (face == RG_FACE_NEG_Y) {
                assert(tex == 4);
            } else if (face == RG_FACE_POS_Y) {
                assert(tex == (is_head ? 135 : 134));
            } else if (is_head) {
                assert(tex == (face == head_dir ? 152 : (face == foot_dir ? 4 : 151)));
            } else {
                assert(tex == (face == foot_dir ? 149 : (face == head_dir ? 4 : 150)));
            }
        }
        rg_aabb col{};
        rg_aabb sel{};
        assert(rg_block_collision_box(kBedBlock, meta, &col));
        assert(rg_block_selection_box(kBedBlock, meta, &sel));
        assert_box_eq(col, rg::pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 9.0f, 16.0f));
        assert_box_eq(sel, col);
    }

    // Piston, Sticky Piston, and PistonHead across all 6 orientations & retracted/extended/sticky
    for (uint8_t dir = 0u; dir < 6u; ++dir) {
        const auto facing = static_cast<rg_face>(dir);
        const rg_face back = opp_face(facing);
        for (int f = 0; f < 6; ++f) {
            const auto face = static_cast<rg_face>(f);
            const int16_t p_ret = rg_block_texture(kPiston, dir, face);
            const int16_t sp_ret = rg_block_texture(kStickyPiston, dir, face);
            const int16_t p_ext = rg_block_texture(kPiston, static_cast<uint8_t>(dir | 8u), face);
            const int16_t sp_ext = rg_block_texture(kStickyPiston, static_cast<uint8_t>(dir | 8u), face);
            const int16_t ph_norm = rg_block_texture(kPistonHead, dir, face);
            const int16_t ph_sticky = rg_block_texture(kPistonHead, static_cast<uint8_t>(dir | 8u), face);

            if (face == facing) {
                assert(p_ret == 107 && sp_ret == 106);
                assert(p_ext == 110 && sp_ext == 110);
                assert(ph_norm == 107 && ph_sticky == 106);
            } else if (face == back) {
                assert(p_ret == 109 && sp_ret == 109);
                assert(p_ext == 109 && sp_ext == 109);
                assert(ph_norm == 107 && ph_sticky == 107);
            } else {
                assert(p_ret == 108 && sp_ret == 108);
                assert(p_ext == 108 && sp_ext == 108);
                assert(ph_norm == 108 && ph_sticky == 108);
            }
        }
    }

    // Cake: 7 bite states (0..6)
    for (uint8_t bites = 0u; bites <= 6u; ++bites) {
        rg_aabb col{};
        rg_aabb sel{};
        assert(rg_block_collision_box(kCakeBlock, bites, &col));
        assert(rg_block_selection_box(kCakeBlock, bites, &sel));
        assert(approx_eq(col.min_x, (1.0f + 2.0f * static_cast<float>(bites)) / 16.0f));
        assert(approx_eq(col.max_x, 15.0f / 16.0f));
        assert(approx_eq(col.max_y, 8.0f / 16.0f));
        assert_box_eq(col, sel);

        assert(rg_block_texture(kCakeBlock, bites, RG_FACE_POS_Y) == 121);
        assert(rg_block_texture(kCakeBlock, bites, RG_FACE_NEG_Y) == 124);
        assert(rg_block_texture(kCakeBlock, bites, RG_FACE_NEG_X) == (bites > 0u ? 123 : 122));
        assert(rg_block_texture(kCakeBlock, bites, RG_FACE_POS_X) == 122);
        assert(rg_block_texture(kCakeBlock, bites, RG_FACE_NEG_Z) == 122);
        assert(rg_block_texture(kCakeBlock, bites, RG_FACE_POS_Z) == 122);
    }

    // Doors: open vs closed rotation across meta 0..7 + top/bottom textures (meta & 8)
    constexpr float t = 3.0f / 16.0f;
    const rg_aabb door_boxes[4] = {
        rg::make_box(0.0f, 0.0f, 0.0f, t, 1.0f, 1.0f),
        rg::make_box(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, t),
        rg::make_box(1.0f - t, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f),
        rg::make_box(0.0f, 0.0f, 1.0f - t, 1.0f, 1.0f, 1.0f)
    };
    for (uint8_t meta = 0u; meta < 8u; ++meta) {
        const uint8_t dir = static_cast<uint8_t>((meta & 3u) + ((meta & 4u) != 0u ? 3u : 0u)) & 3u;
        rg_aabb wcol{}, wsel{}, icol{}, isel{};
        assert(rg_block_collision_box(kWoodDoorBlock, meta, &wcol));
        assert(rg_block_selection_box(kWoodDoorBlock, meta, &wsel));
        assert(rg_block_collision_box(kIronDoorBlock, meta, &icol));
        assert(rg_block_selection_box(kIronDoorBlock, meta, &isel));
        assert_box_eq(wcol, door_boxes[dir]);
        assert_box_eq(wsel, door_boxes[dir]);
        assert_box_eq(icol, door_boxes[dir]);
        assert_box_eq(isel, door_boxes[dir]);

        assert(rg_block_texture(kWoodDoorBlock, meta, RG_FACE_POS_Z) == 97);
        assert(rg_block_texture(kWoodDoorBlock, static_cast<uint8_t>(meta | 8u), RG_FACE_POS_Z) == 81);
        assert(rg_block_texture(kIronDoorBlock, meta, RG_FACE_POS_Z) == 98);
        assert(rg_block_texture(kIronDoorBlock, static_cast<uint8_t>(meta | 8u), RG_FACE_POS_Z) == 82);
    }

    // Snow layer: meta 0..7
    for (uint8_t meta = 0u; meta < 8u; ++meta) {
        rg_aabb col{}, sel{};
        const bool has_col = rg_block_collision_box(kSnowLayer, meta, &col);
        assert(has_col == (meta >= 3u));
        if (has_col) {
            assert(approx_eq(col.max_y, 0.5f));
        }
        assert(rg_block_selection_box(kSnowLayer, meta, &sel));
        assert(approx_eq(sel.max_y, static_cast<float>(meta + 1u) * 2.0f / 16.0f));
    }

    // Fence, Soul Sand, and 16 Wool textures
    rg_aabb col{}, sel{};
    assert(rg_block_collision_box(kFence, 0u, &col) && approx_eq(col.max_y, 1.5f));
    assert(rg_block_selection_box(kFence, 0u, &sel) && approx_eq(sel.max_y, 1.0f));
    assert(rg_block_collision_box(kSoulSand, 0u, &col) && approx_eq(col.max_y, 0.875f));
    assert(rg_block_selection_box(kSoulSand, 0u, &sel) && approx_eq(sel.max_y, 1.0f));

    bool seen_wool[256]{};
    for (uint8_t meta = 0u; meta < 16u; ++meta) {
        const int16_t tex = rg_block_texture(kWool, meta, RG_FACE_POS_Y);
        assert(tex >= 0 && tex < 256 && !seen_wool[tex]);
        seen_wool[tex] = true;
    }
}

void test_key_drops() {
    rg_stack d{};
    assert(rg_block_drop(kStone, 0u, 0u, &d) && d.id == kCobblestone && d.count == 1u);
    assert(rg_block_drop(kGrass, 0u, 0u, &d) && d.id == kDirt && d.count == 1u);
    assert(rg_block_drop(kFarmland, 0u, 0u, &d) && d.id == kDirt && d.count == 1u);
    assert(!rg_block_drop(kBedrock, 0u, 0u, &d));
    assert(!rg_block_drop(kGlass, 0u, 0u, &d));
    assert(!rg_block_drop(kIce, 0u, 0u, &d));
    assert(!rg_block_drop(kBookshelf, 0u, 0u, &d));
    assert(!rg_block_drop(kCakeBlock, 0u, 0u, &d));

    assert(rg_block_drop(kGravel, 0u, 0u, &d) && d.id == kFlint);
    assert(rg_block_drop(kGravel, 0u, 1u, &d) && d.id == kGravel);
    assert(!rg_block_drop(kLeaves, 2u, 1u, &d));
    assert(rg_block_drop(kLeaves, 2u, 20u, &d) && d.id == kSapling && d.meta == 2);
    assert(!rg_block_drop(kTallGrass, 1u, 1u, &d));
    assert(rg_block_drop(kTallGrass, 1u, 8u, &d) && d.id == kWheatSeeds);

    for (uint32_t rng = 0u; rng < 15u; ++rng) {
        assert(rg_block_drop(kLapisOre, 0u, rng, &d));
        assert(d.id == kDye && d.meta == 4 && d.count >= 4u && d.count <= 8u);
        assert(rg_block_drop(kRedstoneOre, 0u, rng, &d));
        assert(d.id == kRedstoneDust && d.count >= 4u && d.count <= 5u);
        assert(rg_block_drop(kGlowstone, 0u, rng, &d));
        assert(d.id == kGlowstoneDust && d.count >= 2u && d.count <= 4u);
    }

    assert(rg_block_drop(kDoubleSlab, 2u, 0u, &d) && d.id == kSlab && d.meta == 2 && d.count == 2u);
    assert(rg_block_drop(kCrops, 0u, 0u, &d) && d.id == kWheatSeeds);
    assert(rg_block_drop(kCrops, 7u, 0u, &d) && d.id == kWheat);
    assert(rg_block_drop(kWeb, 0u, 0u, &d) && d.id == kString && d.count == 1u);
    assert(rg_block_drop(kSnowLayer, 0u, 0u, &d) && d.id == kSnowball && d.count == 1u);
    assert(rg_block_drop(kSnowBlock, 0u, 0u, &d) && d.id == kSnowball && d.count == 4u);
    assert(rg_block_drop(kClayBlock, 0u, 0u, &d) && d.id == kClayBall && d.count == 4u);
    assert(rg_block_drop(kBedBlock, 0u, 0u, &d) && d.id == kBedItem);
    assert(rg_block_drop(kWoodDoorBlock, 0u, 0u, &d) && d.id == kWoodDoorItem);
    assert(rg_block_drop(kIronDoorBlock, 0u, 0u, &d) && d.id == kIronDoorItem);
    assert(rg_block_drop(kRepeaterOff, 0u, 0u, &d) && d.id == kRepeaterItem);
    assert(rg_block_drop(kRedstoneTorchOff, 0u, 0u, &d) && d.id == kRedstoneTorchOn);
}

} // namespace

int main() {
    const uint32_t mats = test_materials();
    const uint32_t blocks = test_blocks_exhaustive();
    uint32_t items = 0u;
    uint32_t gaps = 0u;
    test_items_and_gaps_exhaustive(&items, &gaps);
    test_multistate_blocks();
    test_key_drops();

    std::printf(
        "test_blocks_items stats: materials=%u blocks=%u items=%u rejected_gaps=%u\n",
        mats, blocks, items, gaps
    );
    std::puts("test_blocks_items: ALL CHECKS PASSED");
    return 0;
}
