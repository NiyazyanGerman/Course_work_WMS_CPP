#ifndef TAGS_H
#define TAGS_H
#include <filesystem>
#include<string_view>
#include<windows.h>

namespace mwms::tags {
inline std::filesystem::path get_executable_path() {
    wchar_t buffer[MAX_PATH];
    GetModuleFileNameW(NULL, buffer, MAX_PATH);
    return std::filesystem::path(buffer);
}

class TagId {
public:
    constexpr explicit TagId(std::string_view sv) : value_(sv) {}
     std::string_view value() const { return value_; }
private:
    std::string_view value_;
};


inline  TagId physical_topology_MWMS{(get_executable_path() / "physical_topology.mwms").string()};
inline  TagId physical_topology_pallets_MWMS{(get_executable_path() /"physical_topology_pallets.mwms").string()};


}



#endif // TAGS_H
