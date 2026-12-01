#include "internal.hpp"

#include <array>

namespace rg {
namespace {

constexpr rg_face opposite_face(rg_face f) noexcept {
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

constexpr rg_aabb door_box(uint8_t meta) noexcept {
    constexpr float t = 3.0f / 16.0f;
    const uint8_t dir = static_cast<uint8_t>((meta & 3u) + ((meta & 4u) != 0u ? 3u : 0u)) & 3u;
    switch (dir) {
        case 0: return make_box(0.0f, 0.0f, 0.0f, t, 1.0f, 1.0f);
        case 1: return make_box(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, t);
        case 2: return make_box(1.0f - t, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
        default: return make_box(0.0f, 0.0f, 1.0f - t, 1.0f, 1.0f, 1.0f);
    }
}

constexpr rg_aabb ladder_box(uint8_t meta) noexcept {
    constexpr float t = 2.0f / 16.0f;
    switch (meta & 7u) {
        case 3: return make_box(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, t);
        case 4: return make_box(1.0f - t, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
        case 5: return make_box(0.0f, 0.0f, 0.0f, t, 1.0f, 1.0f);
        default: return make_box(0.0f, 0.0f, 1.0f - t, 1.0f, 1.0f, 1.0f);
    }
}

constexpr rg_aabb trapdoor_box(uint8_t meta) noexcept {
    constexpr float t = 3.0f / 16.0f;
    if ((meta & 4u) == 0u) return make_box(0.0f, 0.0f, 0.0f, 1.0f, t, 1.0f);
    switch (meta & 3u) {
        case 0: return make_box(0.0f, 0.0f, 1.0f - t, 1.0f, 1.0f, 1.0f);
        case 1: return make_box(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, t);
        case 2: return make_box(1.0f - t, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
        default: return make_box(0.0f, 0.0f, 0.0f, t, 1.0f, 1.0f);
    }
}

constexpr rg_aabb torch_box(uint8_t meta) noexcept {
    switch (meta & 7u) {
        case 1: return make_box(0.0f, 0.2f, 0.35f, 0.3f, 0.8f, 0.65f);
        case 2: return make_box(0.7f, 0.2f, 0.35f, 1.0f, 0.8f, 0.65f);
        case 3: return make_box(0.35f, 0.2f, 0.0f, 0.65f, 0.8f, 0.3f);
        case 4: return make_box(0.35f, 0.2f, 0.7f, 0.65f, 0.8f, 1.0f);
        default: return make_box(0.4f, 0.0f, 0.4f, 0.6f, 0.6f, 0.6f);
    }
}

constexpr rg_aabb button_box(uint8_t meta) noexcept {
    const float d = ((meta & 8u) != 0u) ? (1.0f / 16.0f) : (2.0f / 16.0f);
    switch (meta & 7u) {
        case 1: return make_box(0.0f, 0.375f, 0.3125f, d, 0.625f, 0.6875f);
        case 2: return make_box(1.0f - d, 0.375f, 0.3125f, 1.0f, 0.625f, 0.6875f);
        case 3: return make_box(0.3125f, 0.375f, 0.0f, 0.6875f, 0.625f, d);
        case 4: return make_box(0.3125f, 0.375f, 1.0f - d, 0.6875f, 0.625f, 1.0f);
        default: return pixel_box(5.0f, 6.0f, 0.0f, 11.0f, 10.0f, 2.0f);
    }
}

constexpr rg_aabb lever_box(uint8_t meta) noexcept {
    switch (meta & 7u) {
        case 1: return make_box(0.0f, 0.2f, 0.3125f, 0.375f, 0.8f, 0.6875f);
        case 2: return make_box(0.625f, 0.2f, 0.3125f, 1.0f, 0.8f, 0.6875f);
        case 3: return make_box(0.3125f, 0.2f, 0.0f, 0.6875f, 0.8f, 0.375f);
        case 4: return make_box(0.3125f, 0.2f, 0.625f, 0.6875f, 0.8f, 1.0f);
        default: return make_box(0.25f, 0.0f, 0.25f, 0.75f, 0.6f, 0.75f);
    }
}

constexpr rg_aabb wall_sign_box(uint8_t meta) noexcept {
    switch (meta & 7u) {
        case 3: return make_box(0.0f, 0.28125f, 0.0f, 1.0f, 0.78125f, 0.125f);
        case 4: return make_box(0.875f, 0.28125f, 0.0f, 1.0f, 0.78125f, 1.0f);
        case 5: return make_box(0.0f, 0.28125f, 0.0f, 0.125f, 0.78125f, 1.0f);
        default: return make_box(0.0f, 0.28125f, 0.875f, 1.0f, 0.78125f, 1.0f);
    }
}

bool shared_solid_box(uint16_t id, uint8_t meta, rg_aabb& out_box) noexcept {
    switch (id) {
        case id::kBedBlock:      out_box = pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 9.0f, 16.0f); return true;
        case id::kSlab:          out_box = make_box(0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 1.0f); return true;
        case id::kFarmland:      out_box = pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 15.0f, 16.0f); return true;
        case id::kWoodDoorBlock:
        case id::kIronDoorBlock: out_box = door_box(meta); return true;
        case id::kLadder:        out_box = ladder_box(meta); return true;
        case id::kCakeBlock: {
            const uint8_t bites = (meta & 7u) <= 6u ? static_cast<uint8_t>(meta & 7u) : 6u;
            out_box = pixel_box(1.0f + static_cast<float>(bites) * 2.0f, 0.0f, 1.0f, 15.0f, 8.0f, 15.0f);
            return true;
        }
        case id::kRepeaterOff:
        case id::kRepeaterOn:    out_box = pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 2.0f, 16.0f); return true;
        case id::kTrapdoor:      out_box = trapdoor_box(meta); return true;
        default:                 out_box = full_box(); return true;
    }
}

constexpr bool is_pass_through(uint16_t id) noexcept {
    switch (id) {
        case id::kAir: case id::kSapling: case id::kWaterFlowing: case id::kWaterStill:
        case id::kLavaFlowing: case id::kLavaStill: case id::kPoweredRail: case id::kDetectorRail:
        case id::kWeb: case id::kTallGrass: case id::kDeadBush: case id::kPistonMoving:
        case id::kDandelion: case id::kRose: case id::kBrownMushroom: case id::kRedMushroom:
        case id::kTorch: case id::kFire: case id::kRedstoneWire: case id::kCrops:
        case id::kStandingSign: case id::kRail: case id::kWallSign: case id::kLever:
        case id::kStonePressurePlate: case id::kWoodPressurePlate: case id::kRedstoneTorchOff:
        case id::kRedstoneTorchOn: case id::kStoneButton: case id::kSugarCaneBlock: case id::kPortal:
            return true;
        default:
            return false;
    }
}

} // namespace

int16_t block_texture(uint16_t id, uint8_t meta, rg_face face) noexcept {
    const rg_block_def* def = block_get(id);
    if (def == nullptr || id == id::kAir || id == id::kPistonMoving) {
        return static_cast<int16_t>(RG_TEX_NONE);
    }

    static constexpr std::array<int16_t, 16> kWoolTex = {
        64, 210, 194, 178, 162, 146, 130, 114, 225, 209, 193, 177, 161, 145, 129, 113
    };
    static constexpr std::array<rg_face, 4> kHorizDir = {
        RG_FACE_POS_Z, RG_FACE_NEG_X, RG_FACE_NEG_Z, RG_FACE_POS_X
    };
    static constexpr std::array<int16_t, 4> kSaplingTex = {15, 63, 79, 15};

    switch (id) {
        case id::kGrass:
            return face == RG_FACE_POS_Y ? 0 : (face == RG_FACE_NEG_Y ? 2 : 3);
        case id::kSapling:
            return kSaplingTex[meta & 3u];
        case id::kLog:
            if (face == RG_FACE_POS_Y || face == RG_FACE_NEG_Y) return 21;
            return (meta & 3u) == 1u ? 116 : ((meta & 3u) == 2u ? 117 : 20);
        case id::kLeaves:
            return (meta & 3u) == 1u ? 132 : 52;
        case id::kDispenser:
        case id::kFurnace:
        case id::kFurnaceLit: {
            if (face == RG_FACE_POS_Y || face == RG_FACE_NEG_Y) return 62;
            uint8_t front = meta & 7u;
            if (front < 2u || front > 5u) front = 3u;
            if (static_cast<uint8_t>(face) == front) {
                return id == id::kFurnaceLit ? 61 : (id == id::kDispenser ? 46 : 44);
            }
            return 45;
        }
        case id::kSandstone:
            return face == RG_FACE_POS_Y ? 176 : (face == RG_FACE_NEG_Y ? 208 : 192);
        case id::kNoteBlock:
            return 74;
        case id::kJukebox:
            return face == RG_FACE_POS_Y ? 75 : 74;
        case id::kBedBlock: {
            if (face == RG_FACE_NEG_Y) return 4;
            const bool is_head = (meta & 8u) != 0u;
            if (face == RG_FACE_POS_Y) return is_head ? 135 : 134;
            const rg_face head_dir = kHorizDir[meta & 3u];
            const rg_face foot_dir = opposite_face(head_dir);
            if (is_head) return face == head_dir ? 152 : (face == foot_dir ? 4 : 151);
            return face == foot_dir ? 149 : (face == head_dir ? 4 : 150);
        }
        case id::kPoweredRail:
            return (meta & 8u) != 0u ? 179 : 163;
        case id::kDetectorRail:
            return 195;
        case id::kRail:
            return (meta & 15u) >= 6u ? 112 : 128;
        case id::kStickyPiston:
        case id::kPiston: {
            uint8_t dir = meta & 7u;
            if (dir > 5u) dir = 1u;
            const rg_face facing = static_cast<rg_face>(dir);
            if (face == facing) {
                return (meta & 8u) != 0u ? 110 : (id == id::kStickyPiston ? 106 : 107);
            }
            return face == opposite_face(facing) ? 109 : 108;
        }
        case id::kPistonHead: {
            uint8_t dir = meta & 7u;
            if (dir > 5u) dir = 1u;
            const rg_face facing = static_cast<rg_face>(dir);
            if (face == facing) return (meta & 8u) != 0u ? 106 : 107;
            return face == opposite_face(facing) ? 107 : 108;
        }
        case id::kTallGrass:
            return (meta & 3u) == 0u ? 55 : ((meta & 3u) == 2u ? 56 : 39);
        case id::kWool:
            return kWoolTex[meta & 15u];
        case id::kDoubleSlab:
        case id::kSlab:
            switch (meta & 3u) {
                case 1: return face == RG_FACE_POS_Y ? 176 : (face == RG_FACE_NEG_Y ? 208 : 192);
                case 2: return 4;
                case 3: return 16;
                default: return (face == RG_FACE_POS_Y || face == RG_FACE_NEG_Y) ? 6 : 5;
            }
        case id::kTnt:
            return face == RG_FACE_POS_Y ? 9 : (face == RG_FACE_NEG_Y ? 10 : 8);
        case id::kBookshelf:
            return (face == RG_FACE_POS_Y || face == RG_FACE_NEG_Y) ? 4 : 35;
        case id::kChest:
        case id::kLockedChest:
            if (face == RG_FACE_POS_Y || face == RG_FACE_NEG_Y) return 25;
            return face == RG_FACE_POS_Z ? 27 : 26;
        case id::kCraftingTable:
            if (face == RG_FACE_POS_Y) return 43;
            if (face == RG_FACE_NEG_Y) return 4;
            return (face == RG_FACE_NEG_Z || face == RG_FACE_POS_Z) ? 59 : 60;
        case id::kCrops:
            return static_cast<int16_t>(88 + (meta & 7u));
        case id::kFarmland:
            return face == RG_FACE_POS_Y ? (meta > 0u ? 86 : 87) : 2;
        case id::kWoodDoorBlock:
            return (meta & 8u) != 0u ? 81 : 97;
        case id::kIronDoorBlock:
            return (meta & 8u) != 0u ? 82 : 98;
        case id::kCactus:
            return face == RG_FACE_POS_Y ? 69 : (face == RG_FACE_NEG_Y ? 71 : 70);
        case id::kPumpkin:
        case id::kJackOLantern:
            if (face == RG_FACE_POS_Y || face == RG_FACE_NEG_Y) return 102;
            if (face == kHorizDir[meta & 3u]) return id == id::kJackOLantern ? 120 : 119;
            return 118;
        case id::kCakeBlock:
            if (face == RG_FACE_POS_Y) return 121;
            if (face == RG_FACE_NEG_Y) return 124;
            return (meta > 0u && face == RG_FACE_NEG_X) ? 123 : 122;
        default:
            return def->base_texture;
    }
}

bool block_collision_box(uint16_t id, uint8_t meta, rg_aabb& out_box) noexcept {
    if (!is_valid_block_id(id) || is_pass_through(id)) {
        return false;
    }
    switch (id) {
        case id::kSnowLayer:
            if ((meta & 7u) >= 3u) {
                out_box = make_box(0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 1.0f);
                return true;
            }
            return false;
        case id::kCactus:   out_box = pixel_box(1.0f, 0.0f, 1.0f, 15.0f, 15.0f, 15.0f); return true;
        case id::kFence:    out_box = make_box(0.0f, 0.0f, 0.0f, 1.0f, 1.5f, 1.0f); return true;
        case id::kSoulSand: out_box = make_box(0.0f, 0.0f, 0.0f, 1.0f, 0.875f, 1.0f); return true;
        default:            return shared_solid_box(id, meta, out_box);
    }
}

bool block_selection_box(uint16_t id, uint8_t meta, rg_aabb& out_box) noexcept {
    if (!is_valid_block_id(id)) {
        return false;
    }
    switch (id) {
        case id::kAir: case id::kWaterFlowing: case id::kWaterStill:
        case id::kLavaFlowing: case id::kLavaStill: case id::kPistonMoving:
            return false;
        case id::kSapling:
        case id::kTallGrass:
        case id::kDeadBush:
            out_box = pixel_box(1.6f, 0.0f, 1.6f, 14.4f, 12.8f, 14.4f);
            return true;
        case id::kDandelion:
        case id::kRose:
            out_box = pixel_box(4.8f, 0.0f, 4.8f, 11.2f, 9.6f, 11.2f);
            return true;
        case id::kBrownMushroom:
        case id::kRedMushroom:
            out_box = pixel_box(4.8f, 0.0f, 4.8f, 11.2f, 6.4f, 11.2f);
            return true;
        case id::kTorch:
        case id::kRedstoneTorchOff:
        case id::kRedstoneTorchOn:
            out_box = torch_box(meta);
            return true;
        case id::kRail:
        case id::kPoweredRail:
        case id::kDetectorRail: {
            const uint8_t r = meta & 15u;
            out_box = make_box(0.0f, 0.0f, 0.0f, 1.0f, (r >= 2u && r <= 5u) ? 0.625f : 0.125f, 1.0f);
            return true;
        }
        case id::kRedstoneWire: out_box = pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 1.0f, 16.0f); return true;
        case id::kCrops:        out_box = pixel_box(0.0f, 0.0f, 0.0f, 16.0f, 4.0f, 16.0f); return true;
        case id::kStandingSign: out_box = make_box(0.25f, 0.0f, 0.25f, 0.75f, 1.0f, 0.75f); return true;
        case id::kWallSign:     out_box = wall_sign_box(meta); return true;
        case id::kLever:        out_box = lever_box(meta); return true;
        case id::kStonePressurePlate:
        case id::kWoodPressurePlate:
            out_box = pixel_box(1.0f, 0.0f, 1.0f, 15.0f, (meta & 1u) != 0u ? 0.5f : 1.0f, 15.0f);
            return true;
        case id::kStoneButton:  out_box = button_box(meta); return true;
        case id::kSnowLayer:
            out_box = make_box(0.0f, 0.0f, 0.0f, 1.0f, static_cast<float>((meta & 7u) + 1u) * 2.0f / 16.0f, 1.0f);
            return true;
        case id::kCactus:         out_box = pixel_box(1.0f, 0.0f, 1.0f, 15.0f, 16.0f, 15.0f); return true;
        case id::kSugarCaneBlock: out_box = pixel_box(2.0f, 0.0f, 2.0f, 14.0f, 16.0f, 14.0f); return true;
        case id::kPortal:
            out_box = (meta == 2u)
                ? make_box(0.375f, 0.0f, 0.0f, 0.625f, 1.0f, 1.0f)
                : make_box(0.0f, 0.0f, 0.375f, 1.0f, 1.0f, 0.625f);
            return true;
        case id::kWeb: case id::kFire: case id::kFence: case id::kSoulSand:
            out_box = full_box();
            return true;
        default:
            return shared_solid_box(id, meta, out_box);
    }
}

bool block_drop(uint16_t id, uint8_t meta, uint32_t rng_u32, rg_stack& out_drop) noexcept {
    out_drop = empty_stack();
    if (!is_valid_block_id(id)) {
        return false;
    }
    switch (id) {
        case id::kAir: case id::kBedrock: case id::kWaterFlowing: case id::kWaterStill:
        case id::kLavaFlowing: case id::kLavaStill: case id::kGlass: case id::kDeadBush:
        case id::kPistonHead: case id::kPistonMoving: case id::kBookshelf: case id::kFire:
        case id::kMobSpawner: case id::kIce: case id::kPortal: case id::kCakeBlock:
            return false;
        case id::kStone:        out_drop = make_stack(id::kCobblestone, 1u, 0); return true;
        case id::kGrass:
        case id::kFarmland:     out_drop = make_stack(id::kDirt, 1u, 0); return true;
        case id::kSapling:      out_drop = make_stack(id::kSapling, 1u, static_cast<int16_t>(meta & 3u)); return true;
        case id::kGravel:
            out_drop = (rng_u32 % 10u) == 0u ? make_stack(id::kFlint, 1u, 0) : make_stack(id::kGravel, 1u, 0);
            return true;
        case id::kCoalOre:      out_drop = make_stack(id::kCoal, 1u, 0); return true;
        case id::kLog:          out_drop = make_stack(id::kLog, 1u, static_cast<int16_t>(meta & 3u)); return true;
        case id::kLeaves:
            if ((rng_u32 % 20u) != 0u) return false;
            out_drop = make_stack(id::kSapling, 1u, static_cast<int16_t>(meta & 3u));
            return true;
        case id::kLapisOre:     out_drop = make_stack(id::kDye, static_cast<uint8_t>(4u + (rng_u32 % 5u)), 4); return true;
        case id::kBedBlock:     out_drop = make_stack(id::kBedItem, 1u, 0); return true;
        case id::kWeb:          out_drop = make_stack(id::kString, 1u, 0); return true;
        case id::kTallGrass:
            if ((rng_u32 % 8u) != 0u) return false;
            out_drop = make_stack(id::kWheatSeeds, 1u, 0);
            return true;
        case id::kWool:         out_drop = make_stack(id::kWool, 1u, static_cast<int16_t>(meta & 15u)); return true;
        case id::kDoubleSlab:   out_drop = make_stack(id::kSlab, 2u, static_cast<int16_t>(meta & 7u)); return true;
        case id::kSlab:         out_drop = make_stack(id::kSlab, 1u, static_cast<int16_t>(meta & 7u)); return true;
        case id::kRedstoneWire: out_drop = make_stack(id::kRedstoneDust, 1u, 0); return true;
        case id::kDiamondOre:   out_drop = make_stack(id::kDiamond, 1u, 0); return true;
        case id::kCrops:
            out_drop = (meta == 7u) ? make_stack(id::kWheat, 1u, 0) : make_stack(id::kWheatSeeds, 1u, 0);
            return true;
        case id::kFurnaceLit:   out_drop = make_stack(id::kFurnace, 1u, 0); return true;
        case id::kStandingSign:
        case id::kWallSign:     out_drop = make_stack(id::kSignItem, 1u, 0); return true;
        case id::kWoodDoorBlock: out_drop = make_stack(id::kWoodDoorItem, 1u, 0); return true;
        case id::kIronDoorBlock: out_drop = make_stack(id::kIronDoorItem, 1u, 0); return true;
        case id::kRedstoneOre:
        case id::kRedstoneOreLit:
            out_drop = make_stack(id::kRedstoneDust, static_cast<uint8_t>(4u + (rng_u32 % 2u)), 0);
            return true;
        case id::kRedstoneTorchOff: out_drop = make_stack(id::kRedstoneTorchOn, 1u, 0); return true;
        case id::kSnowLayer:    out_drop = make_stack(id::kSnowball, 1u, 0); return true;
        case id::kSnowBlock:    out_drop = make_stack(id::kSnowball, 4u, 0); return true;
        case id::kClayBlock:    out_drop = make_stack(id::kClayBall, 4u, 0); return true;
        case id::kSugarCaneBlock: out_drop = make_stack(id::kSugarCaneItem, 1u, 0); return true;
        case id::kGlowstone:    out_drop = make_stack(id::kGlowstoneDust, static_cast<uint8_t>(2u + (rng_u32 % 3u)), 0); return true;
        case id::kRepeaterOff:
        case id::kRepeaterOn:   out_drop = make_stack(id::kRepeaterItem, 1u, 0); return true;
        default:                out_drop = make_stack(id, 1u, 0); return true;
    }
}

} // namespace rg
