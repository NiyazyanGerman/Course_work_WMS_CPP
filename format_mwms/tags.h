#ifndef TAGS_H
#define TAGS_H
#include <filesystem>
#include<string_view>
#include <vector>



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


inline static std::vector<TagId> tags{physical_topology_MWMS,physical_topology_pallets_MWMS};


inline static constexpr std::string_view separator_file_formater = ":";
inline static constexpr std::string_view end_row_file_formater = "\n";
inline static constexpr std::string_view separator_for_pair = "-";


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
