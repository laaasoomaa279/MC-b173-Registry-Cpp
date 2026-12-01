#include "internal.hpp"

extern "C" {

const rg_material_def* rg_material_get(rg_material_id id) {
    return rg::material_get(id);
}

const char* rg_material_name(rg_material_id id) {
    return rg::material_name(id);
}

bool rg_block_exists(uint16_t id) {
    return rg::is_valid_block_id(id);
}

const rg_block_def* rg_block_get(uint16_t id) {
    return rg::block_get(id);
}

int32_t rg_block_find_by_name(const char* name_key) {
    if (name_key == nullptr) {
        return -1;
    }
    return rg::block_find_by_name(name_key);
}

int16_t rg_block_texture(uint16_t id, uint8_t meta, rg_face face) {
    return rg::block_texture(id, meta, face);
}

bool rg_block_collision_box(uint16_t id, uint8_t meta, rg_aabb* out_box) {
    if (out_box == nullptr) {
        return false;
    }
    return rg::block_collision_box(id, meta, *out_box);
}

bool rg_block_selection_box(uint16_t id, uint8_t meta, rg_aabb* out_box) {
    if (out_box == nullptr) {
        return false;
    }
    return rg::block_selection_box(id, meta, *out_box);
}

bool rg_block_drop(uint16_t id, uint8_t meta, uint32_t rng_u32, rg_stack* out_drop) {
    if (out_drop == nullptr) {
        return false;
    }
    return rg::block_drop(id, meta, rng_u32, *out_drop);
}

bool rg_block_is_solid(uint16_t id) {
    return rg::block_is_solid(id);
}

bool rg_block_is_opaque(uint16_t id) {
    return rg::block_is_opaque(id);
}

bool rg_block_is_flammable(uint16_t id) {
    return rg::block_is_flammable(id);
}

bool rg_item_exists(uint16_t id) {
    return rg::is_valid_item_id(id);
}

const rg_item_def* rg_item_get(uint16_t id) {
    return rg::item_get(id);
}

int32_t rg_item_find_by_name(const char* name_key) {
    if (name_key == nullptr) {
        return -1;
    }
    return rg::item_find_by_name(name_key);
}

int16_t rg_item_icon(uint16_t id, int16_t meta) {
    return rg::item_icon(id, meta);
}

uint8_t rg_item_max_stack(uint16_t id) {
    return rg::item_max_stack(id);
}

uint16_t rg_item_max_damage(uint16_t id) {
    return rg::item_max_damage(id);
}

bool rg_item_is_block(uint16_t id) {
    return rg::is_placeable_block_id(id);
}

bool rg_can_harvest(uint16_t block_id, uint16_t tool_id) {
    return rg::can_harvest(block_id, tool_id);
}

float rg_mining_speed(uint16_t block_id, uint16_t tool_id, bool in_water, bool on_ground) {
    return rg::mining_speed(block_id, tool_id, in_water, on_ground);
}

int32_t rg_break_ticks(uint16_t block_id, uint16_t tool_id, bool in_water, bool on_ground) {
    return rg::break_ticks(block_id, tool_id, in_water, on_ground);
}

bool rg_craft_match(const rg_craft_grid* grid, rg_stack* out_result, int32_t* out_recipe_idx) {
    if (grid == nullptr || out_result == nullptr) {
        return false;
    }
    return rg::craft_match(*grid, *out_result, out_recipe_idx);
}

size_t rg_recipe_count(void) {
    return rg::recipe_count();
}

const rg_recipe_view* rg_recipe_get(size_t index) {
    return rg::recipe_get(index);
}

bool rg_smelt_match(const rg_stack* input, rg_stack* out_result) {
    if (input == nullptr || out_result == nullptr) {
        return false;
    }
    return rg::smelt_match(*input, *out_result);
}

size_t rg_smelt_count(void) {
    return rg::smelt_count();
}

const rg_smelt_view* rg_smelt_get(size_t index) {
    return rg::smelt_get(index);
}

uint32_t rg_fuel_burn_ticks(uint16_t item_id) {
    return rg::fuel_burn_ticks(item_id);
}

} // extern "C"
