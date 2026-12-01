#include "internal.hpp"

namespace rg {
namespace {

constexpr int16_t kNoIcon = static_cast<int16_t>(RG_TEX_NONE);

constexpr rg_item_def make_block_item(
    uint16_t id,
    const char* name_key,
    bool has_subtypes = false,
    uint8_t max_stack = 64u
) noexcept {
    rg_item_def d{};
    d.id             = id;
    d.name_key       = name_key;
    d.max_stack_size = max_stack;
    d.base_icon      = kNoIcon;
    d.has_subtypes   = has_subtypes;
    d.attack_damage  = 1u;
    return d;
}

constexpr rg_item_def make_basic_item(
    uint16_t id,
    const char* name_key,
    int16_t icon,
    uint8_t max_stack = 64u,
    uint16_t max_damage = 0u,
    bool has_subtypes = false,
    bool full_3d = false,
    uint16_t container_id = 0u
) noexcept {
    rg_item_def d{};
    d.id                = id;
    d.name_key          = name_key;
    d.max_stack_size    = max_stack;
    d.max_damage        = max_damage;
    d.base_icon         = icon;
    d.has_subtypes      = has_subtypes;
    d.is_full_3d        = full_3d;
    d.attack_damage     = 1u;
    d.container_item_id = container_id;
    return d;
}

constexpr rg_item_def make_tool(
    uint16_t id,
    const char* name_key,
    int16_t icon,
    rg_tool_kind kind,
    rg_tool_tier tier,
    uint16_t max_damage,
    float efficiency,
    uint8_t attack_damage,
    bool full_3d = true
) noexcept {
    rg_item_def d{};
    d.id              = id;
    d.name_key        = name_key;
    d.max_stack_size  = 1u;
    d.max_damage      = max_damage;
    d.base_icon       = icon;
    d.is_full_3d      = full_3d;
    d.tool_kind       = kind;
    d.tool_tier       = tier;
    d.tool_efficiency = efficiency;
    d.attack_damage   = attack_damage;
    return d;
}

constexpr rg_item_def make_armor(
    uint16_t id,
    const char* name_key,
    int16_t icon,
    rg_armor_slot slot,
    uint8_t armor_points,
    uint16_t max_damage
) noexcept {
    rg_item_def d{};
    d.id             = id;
    d.name_key       = name_key;
    d.max_stack_size = 1u;
    d.max_damage     = max_damage;
    d.base_icon      = icon;
    d.attack_damage  = 1u;
    d.armor_slot     = slot;
    d.armor_points   = armor_points;
    return d;
}

constexpr rg_item_def make_food(
    uint16_t id,
    const char* name_key,
    int16_t icon,
    uint8_t heal_amount,
    uint8_t max_stack = 1u,
    bool wolf_favorite = false,
    uint16_t container_id = 0u
) noexcept {
    rg_item_def d{};
    d.id                = id;
    d.name_key          = name_key;
    d.max_stack_size    = max_stack;
    d.base_icon         = icon;
    d.attack_damage     = 1u;
    d.heal_amount       = heal_amount;
    d.wolf_favorite     = wolf_favorite;
    d.container_item_id = container_id;
    return d;
}

constexpr rg_item_def make_record(uint16_t id, const char* name_key, int16_t icon) noexcept {
    return make_basic_item(id, name_key, icon, 1u);
}

inline constexpr std::array<rg_item_def, kTotalItemDefCount> kItemsTable = {{
    make_block_item(id::kAir,                "tile.air", false, 0u),
    make_block_item(id::kStone,              "tile.stone"),
    make_block_item(id::kGrass,              "tile.grass"),
    make_block_item(id::kDirt,               "tile.dirt"),
    make_block_item(id::kCobblestone,        "tile.stonebrick"),
    make_block_item(id::kPlanks,             "tile.wood"),
    make_block_item(id::kSapling,            "tile.sapling", true),
    make_block_item(id::kBedrock,            "tile.bedrock"),
    make_block_item(id::kWaterFlowing,       "tile.water"),
    make_block_item(id::kWaterStill,         "tile.water_Still"),
    make_block_item(id::kLavaFlowing,        "tile.lava"),
    make_block_item(id::kLavaStill,          "tile.lava_Still"),
    make_block_item(id::kSand,               "tile.sand"),
    make_block_item(id::kGravel,             "tile.gravel"),
    make_block_item(id::kGoldOre,            "tile.oreGold"),
    make_block_item(id::kIronOre,            "tile.oreIron"),
    make_block_item(id::kCoalOre,            "tile.oreCoal"),
    make_block_item(id::kLog,                "tile.log", true),
    make_block_item(id::kLeaves,             "tile.leaves", true),
    make_block_item(id::kSponge,             "tile.sponge"),
    make_block_item(id::kGlass,              "tile.glass"),
    make_block_item(id::kLapisOre,           "tile.oreLapis"),
    make_block_item(id::kLapisBlock,         "tile.blockLapis"),
    make_block_item(id::kDispenser,          "tile.dispenser"),
    make_block_item(id::kSandstone,          "tile.sandStone"),
    make_block_item(id::kNoteBlock,          "tile.musicBlock"),
    make_block_item(id::kBedBlock,           "tile.bed"),
    make_block_item(id::kPoweredRail,        "tile.goldenRail"),
    make_block_item(id::kDetectorRail,       "tile.detectorRail"),
    make_block_item(id::kStickyPiston,       "tile.pistonStickyBase"),
    make_block_item(id::kWeb,                "tile.web"),
    make_block_item(id::kTallGrass,          "tile.tallgrass", true),
    make_block_item(id::kDeadBush,           "tile.deadbush"),
    make_block_item(id::kPiston,             "tile.pistonBase"),
    make_block_item(id::kPistonHead,         "tile.pistonHead"),
    make_block_item(id::kWool,               "tile.cloth", true),
    make_block_item(id::kPistonMoving,       "tile.pistonMoving"),
    make_block_item(id::kDandelion,          "tile.flower"),
    make_block_item(id::kRose,               "tile.rose"),
    make_block_item(id::kBrownMushroom,      "tile.mushroomBrown"),
    make_block_item(id::kRedMushroom,        "tile.mushroomRed"),
    make_block_item(id::kGoldBlock,          "tile.blockGold"),
    make_block_item(id::kIronBlock,          "tile.blockIron"),
    make_block_item(id::kDoubleSlab,         "tile.stoneSlabDouble", true),
    make_block_item(id::kSlab,               "tile.stoneSlab", true),
    make_block_item(id::kBrickBlock,         "tile.brick"),
    make_block_item(id::kTnt,                "tile.tnt"),
    make_block_item(id::kBookshelf,          "tile.bookshelf"),
    make_block_item(id::kMossyCobblestone,   "tile.stoneMoss"),
    make_block_item(id::kObsidian,           "tile.obsidian"),
    make_block_item(id::kTorch,              "tile.torch"),
    make_block_item(id::kFire,               "tile.fire"),
    make_block_item(id::kMobSpawner,         "tile.mobSpawner"),
    make_block_item(id::kWoodStairs,         "tile.stairsWood"),
    make_block_item(id::kChest,              "tile.chest"),
    make_block_item(id::kRedstoneWire,       "tile.redstoneDust"),
    make_block_item(id::kDiamondOre,         "tile.oreDiamond"),
    make_block_item(id::kDiamondBlock,       "tile.blockDiamond"),
    make_block_item(id::kCraftingTable,      "tile.workbench"),
    make_block_item(id::kCrops,              "tile.crops"),
    make_block_item(id::kFarmland,           "tile.farmland"),
    make_block_item(id::kFurnace,            "tile.furnace"),
    make_block_item(id::kFurnaceLit,         "tile.furnace_Lit"),
    make_block_item(id::kStandingSign,       "tile.signStanding"),
    make_block_item(id::kWoodDoorBlock,      "tile.doorWood"),
    make_block_item(id::kLadder,             "tile.ladder"),
    make_block_item(id::kRail,               "tile.rail"),
    make_block_item(id::kCobbleStairs,       "tile.stairsStone"),
    make_block_item(id::kWallSign,           "tile.signWall"),
    make_block_item(id::kLever,              "tile.lever"),
    make_block_item(id::kStonePressurePlate, "tile.pressurePlateStone"),
    make_block_item(id::kIronDoorBlock,      "tile.doorIron"),
    make_block_item(id::kWoodPressurePlate,  "tile.pressurePlateWood"),
    make_block_item(id::kRedstoneOre,        "tile.oreRedstone"),
    make_block_item(id::kRedstoneOreLit,     "tile.oreRedstoneLit"),
    make_block_item(id::kRedstoneTorchOff,   "tile.notGateOff"),
    make_block_item(id::kRedstoneTorchOn,    "tile.notGateOn"),
    make_block_item(id::kStoneButton,        "tile.button"),
    make_block_item(id::kSnowLayer,          "tile.snow"),
    make_block_item(id::kIce,                "tile.ice"),
    make_block_item(id::kSnowBlock,          "tile.snowBlock"),
    make_block_item(id::kCactus,             "tile.cactus"),
    make_block_item(id::kClayBlock,          "tile.clay"),
    make_block_item(id::kSugarCaneBlock,     "tile.reeds"),
    make_block_item(id::kJukebox,            "tile.jukebox"),
    make_block_item(id::kFence,              "tile.fence"),
    make_block_item(id::kPumpkin,            "tile.pumpkin"),
    make_block_item(id::kNetherrack,         "tile.hellrock"),
    make_block_item(id::kSoulSand,           "tile.hellsand"),
    make_block_item(id::kGlowstone,          "tile.lightgem"),
    make_block_item(id::kPortal,             "tile.portal"),
    make_block_item(id::kJackOLantern,       "tile.litpumpkin"),
    make_block_item(id::kCakeBlock,          "tile.cake"),
    make_block_item(id::kRepeaterOff,        "tile.diode_Off"),
    make_block_item(id::kRepeaterOn,         "tile.diodeOn"),
    make_block_item(id::kLockedChest,        "tile.lockedchest"),
    make_block_item(id::kTrapdoor,           "tile.trapdoor"),

    make_tool(id::kIronShovel,      "item.shovelIron",     82,  RG_TOOL_SHOVEL,  RG_TIER_IRON,    250u,  6.0f,  3u),
    make_tool(id::kIronPickaxe,     "item.pickaxeIron",    98,  RG_TOOL_PICKAXE, RG_TIER_IRON,    250u,  6.0f,  4u),
    make_tool(id::kIronAxe,         "item.hatchetIron",    114, RG_TOOL_AXE,     RG_TIER_IRON,    250u,  6.0f,  5u),
    make_basic_item(id::kFlintAndSteel, "item.flintAndSteel", 5, 1u, 64u),
    make_food(id::kApple,           "item.apple",          10,  4u),
    make_basic_item(id::kBow,       "item.bow",            21,  1u),
    make_basic_item(id::kArrow,     "item.arrow",          37,  64u),
    make_basic_item(id::kCoal,      "item.coal",           7,   64u, 0u, true),
    make_basic_item(id::kDiamond,   "item.diamond",        55,  64u),
    make_basic_item(id::kIronIngot, "item.ingotIron",      23,  64u),
    make_basic_item(id::kGoldIngot, "item.ingotGold",      39,  64u),
    make_tool(id::kIronSword,       "item.swordIron",      66,  RG_TOOL_SWORD,   RG_TIER_IRON,    250u,  1.5f,  8u),
    make_tool(id::kWoodSword,       "item.swordWood",      64,  RG_TOOL_SWORD,   RG_TIER_WOOD,    59u,   1.5f,  4u),
    make_tool(id::kWoodShovel,      "item.shovelWood",     80,  RG_TOOL_SHOVEL,  RG_TIER_WOOD,    59u,   2.0f,  1u),
    make_tool(id::kWoodPickaxe,     "item.pickaxeWood",    96,  RG_TOOL_PICKAXE, RG_TIER_WOOD,    59u,   2.0f,  2u),
    make_tool(id::kWoodAxe,         "item.hatchetWood",    112, RG_TOOL_AXE,     RG_TIER_WOOD,    59u,   2.0f,  3u),
    make_tool(id::kStoneSword,      "item.swordStone",     65,  RG_TOOL_SWORD,   RG_TIER_STONE,   131u,  1.5f,  6u),
    make_tool(id::kStoneShovel,     "item.shovelStone",    81,  RG_TOOL_SHOVEL,  RG_TIER_STONE,   131u,  4.0f,  2u),
    make_tool(id::kStonePickaxe,    "item.pickaxeStone",   97,  RG_TOOL_PICKAXE, RG_TIER_STONE,   131u,  4.0f,  3u),
    make_tool(id::kStoneAxe,        "item.hatchetStone",   113, RG_TOOL_AXE,     RG_TIER_STONE,   131u,  4.0f,  4u),
    make_tool(id::kDiamondSword,    "item.swordDiamond",   67,  RG_TOOL_SWORD,   RG_TIER_DIAMOND, 1561u, 1.5f,  10u),
    make_tool(id::kDiamondShovel,   "item.shovelDiamond",  83,  RG_TOOL_SHOVEL,  RG_TIER_DIAMOND, 1561u, 8.0f,  4u),
    make_tool(id::kDiamondPickaxe,  "item.pickaxeDiamond", 99,  RG_TOOL_PICKAXE, RG_TIER_DIAMOND, 1561u, 8.0f,  5u),
    make_tool(id::kDiamondAxe,      "item.hatchetDiamond", 115, RG_TOOL_AXE,     RG_TIER_DIAMOND, 1561u, 8.0f,  6u),
    make_basic_item(id::kStick,     "item.stick",          53,  64u, 0u, false, true),
    make_basic_item(id::kBowl,      "item.bowl",           71,  64u),
    make_food(id::kMushroomStew,    "item.mushroomStew",   72,  10u, 1u, false, id::kBowl),
    make_tool(id::kGoldSword,       "item.swordGold",      68,  RG_TOOL_SWORD,   RG_TIER_GOLD,    32u,   1.5f,  4u),
    make_tool(id::kGoldShovel,      "item.shovelGold",     84,  RG_TOOL_SHOVEL,  RG_TIER_GOLD,    32u,   12.0f, 1u),
    make_tool(id::kGoldPickaxe,     "item.pickaxeGold",    100, RG_TOOL_PICKAXE, RG_TIER_GOLD,    32u,   12.0f, 2u),
    make_tool(id::kGoldAxe,         "item.hatchetGold",    116, RG_TOOL_AXE,     RG_TIER_GOLD,    32u,   12.0f, 3u),
    make_basic_item(id::kString,    "item.string",         8,   64u),
    make_basic_item(id::kFeather,   "item.feather",        24,  64u),
    make_basic_item(id::kGunpowder, "item.sulphur",        40,  64u),
    make_tool(id::kWoodHoe,         "item.hoeWood",        128, RG_TOOL_HOE,     RG_TIER_WOOD,    59u,   1.0f,  1u),
    make_tool(id::kStoneHoe,        "item.hoeStone",       129, RG_TOOL_HOE,     RG_TIER_STONE,   131u,  1.0f,  1u),
    make_tool(id::kIronHoe,         "item.hoeIron",        130, RG_TOOL_HOE,     RG_TIER_IRON,    250u,  1.0f,  1u),
    make_tool(id::kDiamondHoe,      "item.hoeDiamond",     131, RG_TOOL_HOE,     RG_TIER_DIAMOND, 1561u, 1.0f,  1u),
    make_tool(id::kGoldHoe,         "item.hoeGold",        132, RG_TOOL_HOE,     RG_TIER_GOLD,    32u,   1.0f,  1u),
    make_basic_item(id::kWheatSeeds,"item.seeds",          9,   64u),
    make_basic_item(id::kWheat,     "item.wheat",          25,  64u),
    make_food(id::kBread,           "item.bread",          41,  5u),
    make_armor(id::kLeatherHelmet,     "item.helmetCloth",       0,  RG_ARMOR_HELMET,     3u, 33u),
    make_armor(id::kLeatherChestplate, "item.chestplateCloth",   16, RG_ARMOR_CHESTPLATE, 8u, 48u),
    make_armor(id::kLeatherLeggings,   "item.leggingsCloth",     32, RG_ARMOR_LEGGINGS,   6u, 45u),
    make_armor(id::kLeatherBoots,      "item.bootsCloth",        48, RG_ARMOR_BOOTS,      3u, 39u),
    make_armor(id::kChainHelmet,       "item.helmetChain",       1,  RG_ARMOR_HELMET,     3u, 66u),
    make_armor(id::kChainChestplate,   "item.chestplateChain",   17, RG_ARMOR_CHESTPLATE, 8u, 96u),
    make_armor(id::kChainLeggings,     "item.leggingsChain",     33, RG_ARMOR_LEGGINGS,   6u, 90u),
    make_armor(id::kChainBoots,        "item.bootsChain",        49, RG_ARMOR_BOOTS,      3u, 78u),
    make_armor(id::kIronHelmet,        "item.helmetIron",        2,  RG_ARMOR_HELMET,     3u, 132u),
    make_armor(id::kIronChestplate,    "item.chestplateIron",    18, RG_ARMOR_CHESTPLATE, 8u, 192u),
    make_armor(id::kIronLeggings,      "item.leggingsIron",      34, RG_ARMOR_LEGGINGS,   6u, 180u),
    make_armor(id::kIronBoots,         "item.bootsIron",         50, RG_ARMOR_BOOTS,      3u, 156u),
    make_armor(id::kDiamondHelmet,     "item.helmetDiamond",     3,  RG_ARMOR_HELMET,     3u, 264u),
    make_armor(id::kDiamondChestplate, "item.chestplateDiamond", 19, RG_ARMOR_CHESTPLATE, 8u, 384u),
    make_armor(id::kDiamondLeggings,   "item.leggingsDiamond",   35, RG_ARMOR_LEGGINGS,   6u, 360u),
    make_armor(id::kDiamondBoots,      "item.bootsDiamond",      51, RG_ARMOR_BOOTS,      3u, 312u),
    make_armor(id::kGoldHelmet,        "item.helmetGold",        4,  RG_ARMOR_HELMET,     3u, 66u),
    make_armor(id::kGoldChestplate,    "item.chestplateGold",    20, RG_ARMOR_CHESTPLATE, 8u, 96u),
    make_armor(id::kGoldLeggings,      "item.leggingsGold",      36, RG_ARMOR_LEGGINGS,   6u, 90u),
    make_armor(id::kGoldBoots,         "item.bootsGold",         52, RG_ARMOR_BOOTS,      3u, 78u),
    make_basic_item(id::kFlint,         "item.flint",           6,   64u),
    make_food(id::kRawPorkchop,         "item.porkchopRaw",     87,  3u, 1u, true),
    make_food(id::kCookedPorkchop,      "item.porkchopCooked",  88,  8u, 1u, true),
    make_basic_item(id::kPainting,      "item.painting",        26,  64u),
    make_food(id::kGoldenApple,         "item.appleGold",       11,  20u),
    make_basic_item(id::kSignItem,      "item.sign",            42,  1u),
    make_basic_item(id::kWoodDoorItem,  "item.doorWood",        43,  1u),
    make_basic_item(id::kBucket,        "item.bucket",          74,  1u),
    make_basic_item(id::kWaterBucket,   "item.bucketWater",     75,  1u, 0u, false, false, id::kBucket),
    make_basic_item(id::kLavaBucket,    "item.bucketLava",      76,  1u, 0u, false, false, id::kBucket),
    make_basic_item(id::kMinecart,      "item.minecart",        135, 1u),
    make_basic_item(id::kSaddle,        "item.saddle",          104, 1u),
    make_basic_item(id::kIronDoorItem,  "item.doorIron",        44,  1u),
    make_basic_item(id::kRedstoneDust,  "item.redstone",        56,  64u),
    make_basic_item(id::kSnowball,      "item.snowball",        14,  16u),
    make_basic_item(id::kBoat,          "item.boat",            136, 1u),
    make_basic_item(id::kLeather,       "item.leather",         103, 64u),
    make_basic_item(id::kMilkBucket,    "item.milk",            77,  1u, 0u, false, false, id::kBucket),
    make_basic_item(id::kBrickItem,     "item.brick",           22,  64u),
    make_basic_item(id::kClayBall,      "item.clay",            57,  64u),
    make_basic_item(id::kSugarCaneItem, "item.reeds",           27,  64u),
    make_basic_item(id::kPaper,         "item.paper",           58,  64u),
    make_basic_item(id::kBook,          "item.book",            59,  64u),
    make_basic_item(id::kSlimeball,     "item.slimeball",       30,  64u),
    make_basic_item(id::kChestMinecart, "item.minecartChest",   151, 1u),
    make_basic_item(id::kFurnaceMinecart,"item.minecartFurnace",167, 1u),
    make_basic_item(id::kEgg,           "item.egg",             12,  16u),
    make_basic_item(id::kCompass,       "item.compass",         54,  64u),
    make_basic_item(id::kFishingRod,    "item.fishingRod",      69,  1u, 64u, false, true),
    make_basic_item(id::kClock,         "item.clock",           70,  64u),
    make_basic_item(id::kGlowstoneDust, "item.yellowDust",      73,  64u),
    make_food(id::kRawFish,             "item.fishRaw",         89,  2u),
    make_food(id::kCookedFish,          "item.fishCooked",      90,  5u),
    make_basic_item(id::kDye,           "item.dyePowder",       78,  64u, 0u, true),
    make_basic_item(id::kBone,          "item.bone",            28,  64u),
    make_basic_item(id::kSugar,         "item.sugar",           13,  64u),
    make_basic_item(id::kCakeItem,      "item.cake",            29,  1u),
    make_basic_item(id::kBedItem,       "item.bed",             45,  1u),
    make_basic_item(id::kRepeaterItem,  "item.diode",           86,  64u),
    make_food(id::kCookie,              "item.cookie",          92,  1u, 8u),
    make_basic_item(id::kMap,           "item.map",             60,  1u, 0u, true),
    make_tool(id::kShears, "item.shears", 93, RG_TOOL_SHEARS, RG_TIER_NONE, 238u, 1.5f, 1u, false),

    make_record(id::kRecord13,  "item.record13",  240),
    make_record(id::kRecordCat, "item.recordCat", 241),
}};

consteval bool verify_items_table() noexcept {
    if (kItemsTable.size() != kTotalItemDefCount) {
        return false;
    }
    for (size_t i = 0; i < kTotalItemDefCount; ++i) {
        if (kItemsTable[i].name_key == nullptr) {
            return false;
        }
        if (item_id_to_slot(kItemsTable[i].id) != static_cast<int32_t>(i)) {
            return false;
        }
    }
    return true;
}

static_assert(kItemsTable.size() == kTotalItemDefCount, "Item table size mismatch");
static_assert(verify_items_table(), "Item table slot mapping or name_key invariant failed");

} // namespace

std::span<const rg_item_def, kTotalItemDefCount> items_table() noexcept {
    return std::span<const rg_item_def, kTotalItemDefCount>{kItemsTable};
}

const rg_item_def* item_get(uint16_t id) noexcept {
    const int32_t slot = item_id_to_slot(id);
    if (slot < 0) {
        return nullptr;
    }
    return &kItemsTable[static_cast<size_t>(slot)];
}

int32_t item_find_by_name(std::string_view name_key) noexcept {
    if (name_key.empty()) {
        return -1;
    }
    for (const rg_item_def& def : kItemsTable) {
        if (def.name_key != nullptr && name_key == def.name_key) {
            return static_cast<int32_t>(def.id);
        }
    }
    return -1;
}

int16_t item_icon(uint16_t id, int16_t meta) noexcept {
    const rg_item_def* def = item_get(id);
    if (def == nullptr) {
        return kNoIcon;
    }
    if (id == id::kDye) {
        if (meta >= 0 && meta <= 15) {
            return static_cast<int16_t>(78 + (meta % 8) * 16 + (meta / 8));
        }
        return def->base_icon;
    }
    if (id == id::kCoal) {
        return 7;
    }
    return def->base_icon;
}

uint8_t item_max_stack(uint16_t id) noexcept {
    const rg_item_def* def = item_get(id);
    return def != nullptr ? def->max_stack_size : 0u;
}

uint16_t item_max_damage(uint16_t id) noexcept {
    const rg_item_def* def = item_get(id);
    return def != nullptr ? def->max_damage : 0u;
}

} // namespace rg
