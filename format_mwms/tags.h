#ifndef TAGS_H
#define TAGS_H
#include <filesystem>
#include<string_view>
#include <vector>
#include <array>
#include <string_view>
#include <cstdint>


namespace mwms::tags {


class TagId {
public:
    TagId(std::string_view sv) : value_(sv) {}
     std::string_view value() const { return value_; }

     bool operator<(const TagId& other_id) const
     {
        return this->value_ < other_id.value_;
     }
     bool operator==(const TagId&) const = default;
private:
    std::string_view value_;
};


inline  TagId physical_topology_MWMS{"physical_topology.mwms"};
inline  TagId physical_topology_pallets_MWMS{"physical_topology_pallets.mwms"};
inline  TagId nomenclature_product_MWMS{"nomenclature_product.mwms"};


inline static std::vector<TagId> tags{physical_topology_MWMS,physical_topology_pallets_MWMS,nomenclature_product_MWMS};


inline static constexpr std::string_view separator_file_formater = ":";
inline static constexpr std::string_view end_row_file_formater = "\n";
inline static constexpr std::string_view separator_for_pair = "-";


#include <cstdint>

enum field_tag_product : uint8_t {
    TAG_OWNER = 0x01,
    TAG_NAME = 0x02,
    TAG_SKU = 0x03,
    TAG_CATEGORY = 0x04,
    TAG_TNVED = 0x05,
    TAG_BASE_UNIT = 0x06,
    TAG_BARCODE = 0x07,
    TAG_WEIGHT  = 0x08,
    TAG_DIMENSIONS = 0x09,
    TAG_QTY_PER_PACK = 0x0A,
    TAG_PALLET_TYPE = 0x0B,
    TAG_TEMP_REGIME = 0x0C,

    TAG_TARIFF_GROUP     = 0x0D,
    TAG_STORAGE_RATE     = 0x0E,
    TAG_LOADING_RATE     = 0x0F,
    TAG_VAT_RATE         = 0x10,
    TAG_ACCOUNTING_FLAGS = 0x11,
    TAG_END              = 0xFF
};

enum accounting_flag : uint8_t {
    FLAG_NONE         = 0,
    FLAG_SERIAL       = 1 << 0,
    FLAG_BATCH        = 1 << 1,
    FLAG_FRAGILE      = 1 << 2,
    FLAG_CHESTNY_ZNAK = 1 << 3,
    FLAG_FEFO         = 1 << 4
};

struct TagEntry {
    std::string_view name;
    uint8_t tag;
};

inline constexpr std::array<TagEntry, 17> field_tags = {{
{"owner",            TAG_OWNER},
{"name",             TAG_NAME},
{"sku",              TAG_SKU},
{"category",         TAG_CATEGORY},
{"tnved",            TAG_TNVED},
{"base_unit",        TAG_BASE_UNIT},
{"barcode",          TAG_BARCODE},
{"weight",           TAG_WEIGHT},
{"dimensions",       TAG_DIMENSIONS},
{"qty_per_pack",     TAG_QTY_PER_PACK},
{"pallet_type",      TAG_PALLET_TYPE},
{"temp_regime",      TAG_TEMP_REGIME},
{"tariff_group",     TAG_TARIFF_GROUP},
{"storage_rate",     TAG_STORAGE_RATE},
{"loading_rate",     TAG_LOADING_RATE},
{"vat_rate",         TAG_VAT_RATE},
{"accounting_flags", TAG_ACCOUNTING_FLAGS},
}};

inline uint8_t tag_of(std::string_view name) {
    for (auto& [k, v] : field_tags)
        if (k == name) return v;
    return TAG_END;
}

}

namespace std {
template <>
struct hash<mwms::tags::TagId> {
    std::size_t operator()(const mwms::tags::TagId& tag) const noexcept {
        return std::hash<std::string_view>{}(tag.value());
    }
};

}

#endif // TAGS_H
