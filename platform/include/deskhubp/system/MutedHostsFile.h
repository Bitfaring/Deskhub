#pragma once
#include <string_view>

namespace deskhubp {

inline constexpr const char* kMutedHostsFileName = "muted-hosts.txt";

bool IsHostMuted(std::string_view address);
bool RememberHostMuted(std::string_view address, bool muted);

}
