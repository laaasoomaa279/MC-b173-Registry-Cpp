#include "internal.hpp"

namespace rg {
namespace {

bool stack_matches(const rg_stack& grid_slot, const rg_stack& pattern_slot) noexcept {
    if (is_empty_stack(pattern_slot)) {
        return is_empty_stack(grid_slot);
    }
    if (is_empty_stack(grid_slot)) {
        return false;
    }
    if (grid_slot.id != pattern_slot.id) {
        return false;
    }
    if (pattern_slot.meta != static_cast<int16_t>(RG_META_ANY) &&
        grid_slot.meta != pattern_slot.meta) {
        return false;
    }
    return true;
}

bool matches_shaped_at(
    const rg_craft_grid& grid,
    const rg_recipe_view& recipe,
    uint8_t ox,
    uint8_t oy,
    bool mirrored
) noexcept {
    for (uint8_t gy = 0; gy < grid.height; ++gy) {
        for (uint8_t gx = 0; gx < grid.width; ++gx) {
            const rg_stack& grid_slot = grid.slots[static_cast<size_t>(gy) * grid.width + gx];
            const bool inside = (gx >= ox) && (gx < ox + recipe.width) &&
                                (gy >= oy) && (gy < oy + recipe.height);
            if (!inside) {
                if (!is_empty_stack(grid_slot)) {
                    return false;
                }
                continue;
            }
            const uint8_t dx = static_cast<uint8_t>(gx - ox);
            const uint8_t dy = static_cast<uint8_t>(gy - oy);
            const uint8_t rx = mirrored ? static_cast<uint8_t>(recipe.width - 1u - dx) : dx;
            const rg_stack& pattern_slot = recipe.inputs[static_cast<size_t>(dy) * recipe.width + rx];
            if (!stack_matches(grid_slot, pattern_slot)) {
                return false;
            }
        }
    }
    return true;
}

bool matches_shaped(const rg_craft_grid& grid, const rg_recipe_view& recipe) noexcept {
    if (recipe.width == 0u || recipe.height == 0u ||
        recipe.width > grid.width || recipe.height > grid.height) {
        return false;
    }
    const uint8_t max_ox = static_cast<uint8_t>(grid.width - recipe.width);
    const uint8_t max_oy = static_cast<uint8_t>(grid.height - recipe.height);

    for (uint8_t mir = 0; mir < 2u; ++mir) {
        const bool mirrored = (mir == 1u);
        for (uint8_t oy = 0; oy <= max_oy; ++oy) {
            for (uint8_t ox = 0; ox <= max_ox; ++ox) {
                if (matches_shaped_at(grid, recipe, ox, oy, mirrored)) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool matches_shapeless_rec(
    const rg_stack (&present)[9],
    uint8_t present_count,
    const rg_recipe_view& recipe,
    uint8_t req_idx,
    uint16_t used_mask
) noexcept {
    if (req_idx == recipe.input_count) {
        return true;
    }
    const rg_stack& required = recipe.inputs[req_idx];
    for (uint8_t slot_idx = 0; slot_idx < present_count; ++slot_idx) {
        const uint16_t bit = static_cast<uint16_t>(1u << slot_idx);
        if ((used_mask & bit) != 0u) {
            continue;
        }
        if (stack_matches(present[slot_idx], required)) {
            if (matches_shapeless_rec(
                    present,
                    present_count,
                    recipe,
                    static_cast<uint8_t>(req_idx + 1u),
                    static_cast<uint16_t>(used_mask | bit)
                )) {
                return true;
            }
        }
    }
    return false;
}

} // namespace

bool craft_match(const rg_craft_grid& grid, rg_stack& out_result, int32_t* out_recipe_idx) noexcept {
    if ((grid.width != 2u && grid.width != 3u) || (grid.height != 2u && grid.height != 3u)) {
        return false;
    }

    const std::span<const rg_recipe_view> shaped = shaped_recipes();
    for (size_t i = 0; i < shaped.size(); ++i) {
        if (matches_shaped(grid, shaped[i])) {
            out_result = shaped[i].output;
            if (out_recipe_idx != nullptr) {
                *out_recipe_idx = static_cast<int32_t>(i);
            }
            return true;
        }
    }

    rg_stack present[9]{};
    uint8_t present_count = 0u;
    const size_t cell_count = static_cast<size_t>(grid.width) * grid.height;
    for (size_t i = 0; i < cell_count; ++i) {
        if (!is_empty_stack(grid.slots[i])) {
            present[present_count++] = grid.slots[i];
        }
    }
    if (present_count == 0u) {
        return false;
    }

    const std::span<const rg_recipe_view> shapeless = shapeless_recipes();
    for (size_t j = 0; j < shapeless.size(); ++j) {
        const rg_recipe_view& recipe = shapeless[j];
        if (present_count != recipe.input_count) {
            continue;
        }
        if (matches_shapeless_rec(present, present_count, recipe, 0u, 0u)) {
            out_result = recipe.output;
            if (out_recipe_idx != nullptr) {
                *out_recipe_idx = static_cast<int32_t>(shaped.size() + j);
            }
            return true;
        }
    }

    return false;
}

size_t recipe_count() noexcept {
    return shaped_recipes().size() + shapeless_recipes().size();
}

const rg_recipe_view* recipe_get(size_t index) noexcept {
    const std::span<const rg_recipe_view> shaped = shaped_recipes();
    if (index < shaped.size()) {
        return &shaped[index];
    }
    const size_t shapeless_idx = index - shaped.size();
    const std::span<const rg_recipe_view> shapeless = shapeless_recipes();
    if (shapeless_idx < shapeless.size()) {
        return &shapeless[shapeless_idx];
    }
    return nullptr;
}

bool smelt_match(const rg_stack& input, rg_stack& out_result) noexcept {
    if (is_empty_stack(input)) {
        return false;
    }
    const std::span<const rg_smelt_view> smelts = smelt_recipes();
    for (const rg_smelt_view& entry : smelts) {
        if (entry.input_id != input.id) {
            continue;
        }
        if (entry.input_meta == static_cast<int16_t>(RG_META_ANY) ||
            entry.input_meta == input.meta) {
            out_result = entry.output;
            return true;
        }
    }
    return false;
}

size_t smelt_count() noexcept {
    return smelt_recipes().size();
}

const rg_smelt_view* smelt_get(size_t index) noexcept {
    const std::span<const rg_smelt_view> smelts = smelt_recipes();
    if (index < smelts.size()) {
        return &smelts[index];
    }
    return nullptr;
}

} // namespace rg
