#include "deskhub/ui/MutedHosts.h"

#include <algorithm>
#include <optional>

#include "deskhub/ui/Strings.h"

namespace deskhub::ui {

std::vector<Fingerprint> ParseMutedHosts(std::string_view text) {
    std::vector<Fingerprint> out;
    size_t pos = 0;
    while (pos < text.size() && out.size() < kMaxMutedHosts) {
        size_t end = text.find('\n', pos);
        if (end == std::string_view::npos) end = text.size();
        const std::optional<Fingerprint> host =
            ParseFingerprint(TrimAscii(text.substr(pos, end - pos)));
        if (host && !IsZero(*host) && !IsHostMuted(out, *host)) out.push_back(*host);
        pos = end + 1;
    }
    return out;
}

std::string SerializeMutedHosts(const std::vector<Fingerprint>& hosts) {
    std::string out;
    for (const Fingerprint& host : hosts) {
        out += FormatFingerprint(host);
        out += '\n';
    }
    return out;
}

bool IsHostMuted(const std::vector<Fingerprint>& hosts, const Fingerprint& host) {
    return std::find(hosts.begin(), hosts.end(), host) != hosts.end();
}

void SetHostMuted(std::vector<Fingerprint>& hosts, const Fingerprint& host, bool muted) {
    if (IsZero(host)) return;
    hosts.erase(std::remove(hosts.begin(), hosts.end(), host), hosts.end());
    if (!muted) return;
    hosts.insert(hosts.begin(), host);
    if (hosts.size() > kMaxMutedHosts) hosts.resize(kMaxMutedHosts);
}

}
