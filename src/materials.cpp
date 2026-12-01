#include "internal.hpp"

#include <cstddef>

namespace rg {
namespace {

constexpr rg_material_def make_mat(
    rg_material_id     id,
    const char*        name,
    bool               is_solid,
    bool               blocks_light,
    bool               blocks_motion,
    bool               is_liquid,
    bool               is_flammable,
    bool               is_replaceable,
    bool               requires_tool,
    rg_piston_reaction piston_reaction
) noexcept {
    return rg_material_def{
        id,
        name,
        is_solid,
        blocks_light,
        blocks_motion,
        is_liquid,
        is_flammable,
        is_replaceable,
        requires_tool,
        piston_reaction
    };
}

// Beta 1.7.3 Material definitions in exact rg_material_id enum order (0..27).
static constexpr std::array<rg_material_def, RG_MAT_COUNT> kMaterials = {{
    make_mat(RG_MAT_AIR,        "air",        false, false, false, false, false, true,  false, RG_PISTON_PUSH),
    make_mat(RG_MAT_GRASS,      "grass",      true,  true,  true,  false, false, false, false, RG_PISTON_PUSH),
    make_mat(RG_MAT_GROUND,     "ground",     true,  true,  true,  false, false, false, false, RG_PISTON_PUSH),
    make_mat(RG_MAT_WOOD,       "wood",       true,  true,  true,  false, true,  false, false, RG_PISTON_PUSH),
    make_mat(RG_MAT_ROCK,       "rock",       true,  true,  true,  false, false, false, true,  RG_PISTON_PUSH),
    make_mat(RG_MAT_IRON,       "iron",       true,  true,  true,  false, false, false, true,  RG_PISTON_PUSH),
    make_mat(RG_MAT_WATER,      "water",      false, false, false, true,  false, true,  false, RG_PISTON_BREAK),
    make_mat(RG_MAT_LAVA,       "lava",       false, false, false, true,  false, true,  false, RG_PISTON_BREAK),
    make_mat(RG_MAT_LEAVES,     "leaves",     true,  false, true,  false, true,  false, false, RG_PISTON_BREAK),
    make_mat(RG_MAT_PLANTS,     "plants",     false, false, false, false, false, false, false, RG_PISTON_BREAK),
    make_mat(RG_MAT_SPONGE,     "sponge",     true,  true,  true,  false, false, false, false, RG_PISTON_PUSH),
    make_mat(RG_MAT_CLOTH,      "cloth",      true,  true,  true,  false, true,  false, false, RG_PISTON_PUSH),
    make_mat(RG_MAT_FIRE,       "fire",       false, false, false, false, false, true,  false, RG_PISTON_BREAK),
    make_mat(RG_MAT_SAND,       "sand",       true,  true,  true,  false, false, false, false, RG_PISTON_PUSH),
    make_mat(RG_MAT_CIRCUITS,   "circuits",   false, false, false, false, false, false, false, RG_PISTON_BREAK),
    make_mat(RG_MAT_GLASS,      "glass",      true,  false, true,  false, false, false, false, RG_PISTON_PUSH),
    make_mat(RG_MAT_TNT,        "tnt",        true,  false, true,  false, true,  false, false, RG_PISTON_PUSH),
    make_mat(RG_MAT_CORAL,      "coral",      true,  true,  true,  false, false, false, false, RG_PISTON_BREAK),
    make_mat(RG_MAT_ICE,        "ice",        true,  false, true,  false, false, false, false, RG_PISTON_PUSH),
    make_mat(RG_MAT_SNOW_LAYER, "snow_layer", false, false, false, false, false, true,  true,  RG_PISTON_BREAK),
    make_mat(RG_MAT_BUILT_SNOW, "built_snow", true,  true,  true,  false, false, false, true,  RG_PISTON_PUSH),
    make_mat(RG_MAT_CACTUS,     "cactus",     true,  false, true,  false, false, false, false, RG_PISTON_BREAK),
    make_mat(RG_MAT_CLAY,       "clay",       true,  true,  true,  false, false, false, false, RG_PISTON_PUSH),
    make_mat(RG_MAT_PUMPKIN,    "pumpkin",    true,  true,  true,  false, false, false, false, RG_PISTON_BREAK),
    make_mat(RG_MAT_PORTAL,     "portal",     false, false, false, false, false, false, false, RG_PISTON_BLOCK),
    make_mat(RG_MAT_CAKE,       "cake",       true,  true,  true,  false, false, false, false, RG_PISTON_BREAK),
    make_mat(RG_MAT_WEB,        "web",        false, false, false, false, false, false, true,  RG_PISTON_BREAK),
    make_mat(RG_MAT_PISTON,     "piston",     true,  true,  true,  false, false, false, false, RG_PISTON_BLOCK),
}};

static_assert(kMaterials.size() == static_cast<size_t>(RG_MAT_COUNT), "Material table size mismatch");

constexpr bool verify_material_indices() noexcept {
    for (size_t i = 0; i < kMaterials.size(); ++i) {
        if (static_cast<size_t>(kMaterials[i].id) != i || kMaterials[i].name == nullptr) {
            return false;
        }
    }
    return true;
}

static_assert(verify_material_indices(), "Material IDs must match enum indices in exact order");

} // namespace

std::span<const rg_material_def, RG_MAT_COUNT> materials_table() noexcept {
    return kMaterials;
}

const rg_material_def* material_get(rg_material_id id) noexcept {
    const int32_t raw = static_cast<int32_t>(id);
    if (raw < 0 || raw >= static_cast<int32_t>(RG_MAT_COUNT)) {
        return nullptr;
    }
    return &kMaterials[static_cast<size_t>(raw)];
}

const char* material_name(rg_material_id id) noexcept {
    const rg_material_def* def = material_get(id);
    return def != nullptr ? def->name : "";
}

} // namespace rg
