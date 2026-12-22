#include "deskhubp/system/MutedHostsFile.h"

#include "deskhub/ui/HostProfiles.h"
#include "deskhub/ui/MutedHosts.h"
#include "deskhubp/system/AppDataFile.h"
#include "deskhubp/system/ConfigFileLock.h"
#include "deskhubp/system/TrustStoreFile.h"

#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace deskhubp {

namespace {

std::mutex& MutedHostsMutex() {
    static std::mutex mutex;
    return mutex;
}

std::vector<deskhub::Fingerprint> LoadLocked() {
    return deskhub::ui::ParseMutedHosts(ReadAppDataFile(kMutedHostsFileName));
}

std::optional<deskhub::Fingerprint> TrustedKeyAt(std::string_view address) {
    const std::optional<std::string> endpoint = deskhub::ui::CanonicalHostEndpoint(address);
    if (!endpoint) return std::nullopt;
    const std::optional<deskhub::TrustedHost> host = LoadTrustStore().FindByEndpoint(*endpoint);
    if (!host) return std::nullopt;
    return host->fingerprint;
}

}

bool IsHostMuted(std::string_view address) {
    const std::optional<deskhub::Fingerprint> key = TrustedKeyAt(address);
    if (!key) return false;
    const std::lock_guard<std::mutex> lock(MutedHostsMutex());
    return deskhub::ui::IsHostMuted(LoadLocked(), *key);
}

bool RememberHostMuted(std::string_view address, bool muted) {
    const std::optional<deskhub::Fingerprint> key = TrustedKeyAt(address);
    if (!key) return false;
    const std::lock_guard<std::mutex> lock(MutedHostsMutex());
    const ConfigFileLock fileLock(kMutedHostsFileName);
    if (!fileLock.Valid()) return false;
    std::vector<deskhub::Fingerprint> hosts = LoadLocked();
    deskhub::ui::SetHostMuted(hosts, *key, muted);
    return WriteAppDataFileAtomic(kMutedHostsFileName, deskhub::ui::SerializeMutedHosts(hosts));
}

}
