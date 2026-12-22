#pragma once
#include "deskhub/net/TrustStore.h"

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace deskhub::ui {

inline constexpr size_t kMaxMutedHosts = kMaxTrustedHosts;

std::vector<Fingerprint> ParseMutedHosts(std::string_view text);
std::string SerializeMutedHosts(const std::vector<Fingerprint>& hosts);
bool IsHostMuted(const std::vector<Fingerprint>& hosts, const Fingerprint& host);
void SetHostMuted(std::vector<Fingerprint>& hosts, const Fingerprint& host, bool muted);

}
