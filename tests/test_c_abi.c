#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "registry.h"

typedef const rg_material_def* (*fn_material_get)(rg_material_id);
typedef const char*            (*fn_material_name)(rg_material_id);

typedef bool                (*fn_block_exists)(uint16_t);
typedef const rg_block_def* (*fn_block_get)(uint16_t);
typedef int32_t             (*fn_block_find_by_name)(const char*);
typedef int16_t             (*fn_block_texture)(uint16_t, uint8_t, rg_face);
typedef bool                (*fn_block_collision_box)(uint16_t, uint8_t, rg_aabb*);
typedef bool                (*fn_block_selection_box)(uint16_t, uint8_t, rg_aabb*);
typedef bool                (*fn_block_drop)(uint16_t, uint8_t, uint32_t, rg_stack*);
typedef bool                (*fn_block_is_solid)(uint16_t);
typedef bool                (*fn_block_is_opaque)(uint16_t);
typedef bool                (*fn_block_is_flammable)(uint16_t);

typedef bool               (*fn_item_exists)(uint16_t);
typedef const rg_item_def* (*fn_item_get)(uint16_t);
typedef int32_t            (*fn_item_find_by_name)(const char*);
typedef int16_t            (*fn_item_icon)(uint16_t, int16_t);
typedef uint8_t            (*fn_item_max_stack)(uint16_t);
typedef uint16_t           (*fn_item_max_damage)(uint16_t);
typedef bool               (*fn_item_is_block)(uint16_t);

typedef bool    (*fn_can_harvest)(uint16_t, uint16_t);
typedef float   (*fn_mining_speed)(uint16_t, uint16_t, bool, bool);
typedef int32_t (*fn_break_ticks)(uint16_t, uint16_t, bool, bool);

typedef bool                  (*fn_craft_match)(const rg_craft_grid*, rg_stack*, int32_t*);
typedef size_t                (*fn_recipe_count)(void);
typedef const rg_recipe_view* (*fn_recipe_get)(size_t);

typedef bool                 (*fn_smelt_match)(const rg_stack*, rg_stack*);
typedef size_t               (*fn_smelt_count)(void);
typedef const rg_smelt_view* (*fn_smelt_get)(size_t);
typedef uint32_t             (*fn_fuel_burn_ticks)(uint16_t);

typedef struct rg_abi_table {
    fn_material_get        material_get;
    fn_material_name       material_name;
    fn_block_exists        block_exists;
    fn_block_get           block_get;
    fn_block_find_by_name  block_find_by_name;
    fn_block_texture       block_texture;
    fn_block_collision_box block_collision_box;
    fn_block_selection_box block_selection_box;
    fn_block_drop          block_drop;
    fn_block_is_solid      block_is_solid;
    fn_block_is_opaque     block_is_opaque;
    fn_block_is_flammable  block_is_flammable;
    fn_item_exists         item_exists;
    fn_item_get            item_get;
    fn_item_find_by_name   item_find_by_name;
    fn_item_icon           item_icon;
    fn_item_max_stack      item_max_stack;
    fn_item_max_damage     item_max_damage;
    fn_item_is_block       item_is_block;
    fn_can_harvest         can_harvest;
    fn_mining_speed        mining_speed;
    fn_break_ticks         break_ticks;
    fn_craft_match         craft_match;
    fn_recipe_count        recipe_count;
    fn_recipe_get          recipe_get;
    fn_smelt_match         smelt_match;
    fn_smelt_count         smelt_count;
    fn_smelt_get           smelt_get;
    fn_fuel_burn_ticks     fuel_burn_ticks;
} rg_abi_table;

static rg_abi_table bind_abi_table(void) {
    rg_abi_table abi = {
        rg_material_get,
        rg_material_name,
        rg_block_exists,
        rg_block_get,
        rg_block_find_by_name,
        rg_block_texture,
        rg_block_collision_box,
        rg_block_selection_box,
        rg_block_drop,
        rg_block_is_solid,
        rg_block_is_opaque,
        rg_block_is_flammable,
        rg_item_exists,
        rg_item_get,
        rg_item_find_by_name,
        rg_item_icon,
        rg_item_max_stack,
        rg_item_max_damage,
        rg_item_is_block,
        rg_can_harvest,
        rg_mining_speed,
        rg_break_ticks,
        rg_craft_match,
        rg_recipe_count,
        rg_recipe_get,
        rg_smelt_match,
        rg_smelt_count,
        rg_smelt_get,
        rg_fuel_burn_ticks
    };
    return abi;
}

static void verify_abi_bindings(const rg_abi_table* abi) {
    assert(abi != NULL);
    assert(abi->material_get != NULL);
    assert(abi->material_name != NULL);
    assert(abi->block_exists != NULL);
    assert(abi->block_get != NULL);
    assert(abi->block_find_by_name != NULL);
    assert(abi->block_texture != NULL);
    assert(abi->block_collision_box != NULL);
    assert(abi->block_selection_box != NULL);
    assert(abi->block_drop != NULL);
    assert(abi->block_is_solid != NULL);
    assert(abi->block_is_opaque != NULL);
    assert(abi->block_is_flammable != NULL);
    assert(abi->item_exists != NULL);
    assert(abi->item_get != NULL);
    assert(abi->item_find_by_name != NULL);
    assert(abi->item_icon != NULL);
    assert(abi->item_max_stack != NULL);
    assert(abi->item_max_damage != NULL);
    assert(abi->item_is_block != NULL);
    assert(abi->can_harvest != NULL);
    assert(abi->mining_speed != NULL);
    assert(abi->break_ticks != NULL);
    assert(abi->craft_match != NULL);
    assert(abi->recipe_count != NULL);
    assert(abi->recipe_get != NULL);
    assert(abi->smelt_match != NULL);
    assert(abi->smelt_count != NULL);
    assert(abi->smelt_get != NULL);
    assert(abi->fuel_burn_ticks != NULL);
    puts("  [1/4] Bound and verified all 29 rg_* C11 function pointers");
}

static void test_null_pointer_fuzzing(const rg_abi_table* abi) {
    rg_craft_grid valid_grid = {0};
    valid_grid.width = 2u;
    valid_grid.height = 2u;
    valid_grid.slots[0].id = 17u;
    valid_grid.slots[0].meta = 0;
    valid_grid.slots[0].count = 1u;

    rg_stack craft_out = {0};
    int32_t recipe_idx = -1;

    rg_stack smelt_in = {0};
    smelt_in.id = 15u;
    smelt_in.meta = 0;
    smelt_in.count = 1u;
    rg_stack smelt_out = {0};

    assert(abi->block_find_by_name(NULL) == -1);
    assert(abi->block_collision_box(1u, 0u, NULL) == false);
    assert(abi->block_collision_box(97u, 0u, NULL) == false);
    assert(abi->block_selection_box(1u, 0u, NULL) == false);
    assert(abi->block_selection_box(97u, 0u, NULL) == false);
    assert(abi->block_drop(1u, 0u, 0u, NULL) == false);
    assert(abi->block_drop(97u, 0u, 0u, NULL) == false);
    assert(abi->item_find_by_name(NULL) == -1);

    assert(abi->craft_match(NULL, &craft_out, &recipe_idx) == false);
    assert(abi->craft_match(&valid_grid, NULL, &recipe_idx) == false);
    assert(abi->craft_match(NULL, NULL, NULL) == false);
    assert(abi->craft_match(NULL, &craft_out, NULL) == false);
    assert(abi->craft_match(&valid_grid, NULL, NULL) == false);
    assert(abi->craft_match(&valid_grid, &craft_out, NULL) == true);
    assert(craft_out.id == 5u && craft_out.count == 4u);

    assert(abi->smelt_match(NULL, &smelt_out) == false);
    assert(abi->smelt_match(&smelt_in, NULL) == false);
    assert(abi->smelt_match(NULL, NULL) == false);
    puts("  [2/4] NULL-pointer fuzzing passed across all pointer-taking APIs");
}

static void test_invalid_ids(const rg_abi_table* abi) {
    static const uint16_t kInvalidIds[] = {
        97u, 255u, 360u, 2255u, 2258u, 65535u
    };
    static const rg_material_id kInvalidMaterials[] = {
        (rg_material_id)-1, RG_MAT_COUNT, (rg_material_id)255, (rg_material_id)65535
    };

    const size_t invalid_id_count = sizeof(kInvalidIds) / sizeof(kInvalidIds[0]);
    const size_t invalid_mat_count = sizeof(kInvalidMaterials) / sizeof(kInvalidMaterials[0]);

    for (size_t i = 0u; i < invalid_mat_count; ++i) {
        const rg_material_id mat = kInvalidMaterials[i];
        assert(abi->material_get(mat) == NULL);
        assert(strcmp(abi->material_name(mat), "") == 0);
    }

    rg_aabb box = {0};
    rg_stack drop = {0};
    for (size_t i = 0u; i < invalid_id_count; ++i) {
        const uint16_t id = kInvalidIds[i];
        assert(abi->block_exists(id) == false);
        assert(abi->block_get(id) == NULL);
        assert(abi->block_texture(id, 0u, RG_FACE_POS_Y) == (int16_t)RG_TEX_NONE);
        assert(abi->block_collision_box(id, 0u, &box) == false);
        assert(abi->block_selection_box(id, 0u, &box) == false);
        assert(abi->block_drop(id, 0u, 0u, &drop) == false);
        assert(abi->block_is_solid(id) == false);
        assert(abi->block_is_opaque(id) == false);
        assert(abi->block_is_flammable(id) == false);

        assert(abi->item_exists(id) == false);
        assert(abi->item_get(id) == NULL);
        assert(abi->item_icon(id, 0) == (int16_t)RG_TEX_NONE);
        assert(abi->item_max_stack(id) == 0u);
        assert(abi->item_max_damage(id) == 0u);
        assert(abi->item_is_block(id) == false);

        assert(abi->can_harvest(id, 278u) == false);
        assert(abi->can_harvest(49u, id) == false);
        assert(abi->mining_speed(id, 278u, false, true) == 1.0f);
        assert(abi->mining_speed(1u, id, false, true) == 1.0f);
        assert(abi->break_ticks(id, 278u, false, true) == -1);
        assert(abi->fuel_burn_ticks(id) == 0u);
    }

    assert(abi->item_is_block(0u) == false);
    assert(abi->block_find_by_name("") == -1);
    assert(abi->block_find_by_name("tile.nonexistent_b173") == -1);
    assert(abi->item_find_by_name("") == -1);
    assert(abi->item_find_by_name("item.nonexistent_b173") == -1);

    const size_t total_recipes = abi->recipe_count();
    assert(abi->recipe_get(total_recipes) == NULL);
    assert(abi->recipe_get(total_recipes + 1u) == NULL);
    assert(abi->recipe_get(SIZE_MAX) == NULL);

    const size_t total_smelts = abi->smelt_count();
    assert(abi->smelt_get(total_smelts) == NULL);
    assert(abi->smelt_get(total_smelts + 1u) == NULL);
    assert(abi->smelt_get(SIZE_MAX) == NULL);

    printf("  [3/4] Out-of-range IDs verified (%zu IDs, %zu materials, SIZE_MAX)\n",
           invalid_id_count, invalid_mat_count);
}

static void test_positive_abi_smoke(const rg_abi_table* abi) {
    const rg_material_def* rock = abi->material_get(RG_MAT_ROCK);
    assert(rock != NULL && rock->id == RG_MAT_ROCK && rock->requires_tool == true);
    assert(strcmp(abi->material_name(RG_MAT_ROCK), "rock") == 0);

    assert(abi->block_exists(0u) == true);
    assert(abi->block_exists(96u) == true);
    const rg_block_def* stone = abi->block_get(1u);
    assert(stone != NULL && stone->id == 1u);
    assert(abi->block_find_by_name("tile.stone") == 1);
    assert(abi->block_texture(0u, 0u, RG_FACE_POS_Y) == (int16_t)RG_TEX_NONE);
    assert(abi->block_texture(1u, 0u, RG_FACE_POS_Y) == 1);

    rg_aabb box = {0};
    assert(abi->block_collision_box(1u, 0u, &box) == true);
    assert(box.max_y == 1.0f);
    assert(abi->block_selection_box(1u, 0u, &box) == true);
    assert(box.max_x == 1.0f);

    rg_stack drop = {0};
    assert(abi->block_drop(1u, 0u, 0u, &drop) == true);
    assert(drop.id == 4u && drop.count == 1u);
    assert(abi->block_is_solid(1u) == true);
    assert(abi->block_is_opaque(1u) == true);
    assert(abi->block_is_flammable(5u) == true);
    assert(abi->block_is_flammable(1u) == false);

    assert(abi->item_exists(1u) == true);
    assert(abi->item_exists(256u) == true);
    assert(abi->item_exists(2256u) == true);
    const rg_item_def* dpick = abi->item_get(278u);
    assert(dpick != NULL && dpick->id == 278u);
    assert(abi->item_find_by_name("item.pickaxeDiamond") == 278);
    assert(abi->item_icon(278u, 0) == 99);
    assert(abi->item_max_stack(1u) == 64u);
    assert(abi->item_max_damage(278u) == 1561u);
    assert(abi->item_is_block(1u) == true);
    assert(abi->item_is_block(96u) == true);
    assert(abi->item_is_block(256u) == false);

    assert(abi->can_harvest(1u, 270u) == true);
    assert(abi->mining_speed(1u, 278u, false, true) == 8.0f);
    assert(abi->break_ticks(1u, 278u, false, true) > 0);
    assert(abi->break_ticks(7u, 278u, false, true) == -1);

    rg_craft_grid grid = {0};
    grid.width = 2u;
    grid.height = 2u;
    grid.slots[0].id = 17u;
    grid.slots[0].meta = 0;
    grid.slots[0].count = 1u;
    rg_stack craft_out = {0};
    int32_t recipe_idx = -1;
    assert(abi->craft_match(&grid, &craft_out, &recipe_idx) == true);
    assert(craft_out.id == 5u && craft_out.count == 4u && recipe_idx >= 0);

    const size_t total_recipes = abi->recipe_count();
    assert(total_recipes > 0u && abi->recipe_get(0u) != NULL);

    rg_stack smelt_in = {0};
    smelt_in.id = 15u;
    smelt_in.meta = 0;
    smelt_in.count = 1u;
    rg_stack smelt_out = {0};
    assert(abi->smelt_match(&smelt_in, &smelt_out) == true);
    assert(smelt_out.id == 265u && smelt_out.count == 1u);

    const size_t total_smelts = abi->smelt_count();
    assert(total_smelts >= 10u && abi->smelt_get(0u) != NULL);
    assert(abi->fuel_burn_ticks(263u) == 1600u);

    printf("  [4/4] Positive ABI smoke passed (recipes=%zu, smelts=%zu)\n",
           total_recipes, total_smelts);
}

int main(void) {
    puts("test_c_abi: verifying C11 ABI contract...");
    const rg_abi_table abi = bind_abi_table();
    verify_abi_bindings(&abi);
    test_null_pointer_fuzzing(&abi);
    test_invalid_ids(&abi);
    test_positive_abi_smoke(&abi);
    puts("test_c_abi: ALL CHECKS PASSED");
    return 0;
}
