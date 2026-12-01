#include "internal.hpp"

#include <cmath>

namespace rg {
namespace {

constexpr int32_t tier_harvest_level(rg_tool_tier tier) noexcept {
    switch (tier) {
    case RG_TIER_NONE:    return 0;
    case RG_TIER_WOOD:    return 1;
    case RG_TIER_GOLD:    return 1;
    case RG_TIER_STONE:   return 2;
    case RG_TIER_IRON:    return 3;
    case RG_TIER_DIAMOND: return 4;
    }
    return 0;
}

} // namespace

bool can_harvest(uint16_t block_id, uint16_t tool_id) noexcept {
    const rg_block_def* block = block_get(block_id);
    if (block == nullptr || block->hardness < 0.0f) {
        return false;
    }

    if (block_id == id::kWeb) {
        const rg_item_def* tool = item_get(tool_id);
        return tool != nullptr &&
               (tool->tool_kind == RG_TOOL_SWORD || tool->tool_kind == RG_TOOL_SHEARS);
    }

    const rg_material_def* mat = material_get(block->material);
    if (mat == nullptr) {
        return false;
    }
    if (!mat->requires_tool) {
        return true;
    }

    const rg_item_def* tool = item_get(tool_id);
    if (tool == nullptr || block->preferred_tool == RG_TOOL_NONE) {
        return false;
    }
    return tool->tool_kind == block->preferred_tool &&
           tier_harvest_level(tool->tool_tier) >= tier_harvest_level(block->min_harvest_tier);
}

float mining_speed(uint16_t block_id, uint16_t tool_id, bool in_water, bool on_ground) noexcept {
    const rg_block_def* block = block_get(block_id);
    if (block == nullptr) {
        return 1.0f;
    }

    float speed = 1.0f;
    const rg_item_def* tool = item_get(tool_id);
    if (tool != nullptr) {
        if (tool->tool_kind == RG_TOOL_SWORD) {
            speed = (block_id == id::kWeb) ? 15.0f : 1.5f;
        } else if (tool->tool_kind == RG_TOOL_SHEARS) {
            if (block_id == id::kWeb || block_id == id::kLeaves) {
                speed = 15.0f;
            } else if (block_id == id::kWool) {
                speed = 5.0f;
            }
        } else if (tool->tool_kind != RG_TOOL_NONE && tool->tool_kind == block->preferred_tool) {
            speed = tool->tool_efficiency;
        }
    }

    if (in_water) {
        speed /= 5.0f;
    }
    if (!on_ground) {
        speed /= 5.0f;
    }
    return speed;
}

int32_t break_ticks(uint16_t block_id, uint16_t tool_id, bool in_water, bool on_ground) noexcept {
    const rg_block_def* block = block_get(block_id);
    if (block == nullptr || block->hardness < 0.0f) {
        return -1;
    }
    if (block->hardness == 0.0f) {
        return 0;
    }

    const float speed = mining_speed(block_id, tool_id, in_water, on_ground);
    const float divisor = can_harvest(block_id, tool_id) ? 30.0f : 100.0f;
    const float damage_per_tick = speed / block->hardness / divisor;
    if (damage_per_tick <= 0.0f) {
        return -1;
    }
    return static_cast<int32_t>(std::ceil(1.0f / damage_per_tick));
}

} // namespace rg
