#include "Tests.h"
#include "support/TestSupport.h"

#include "deskhub/ui/MutedHosts.h"

#include <cstdio>
#include <string>
#include <vector>

using namespace deskhub;

namespace {

Fingerprint KeyFor(size_t seed) {
    Fingerprint fp;
    fp.bytes[0] = uint8_t(seed & 0xFF);
    fp.bytes[1] = uint8_t(seed >> 8);
    fp.bytes[2] = 1;
    return fp;
}

void TestMuteIsKeptPerHost() {
    std::printf("[muted hosts] muting one host leaves the others audible...\n");
    std::vector<Fingerprint> hosts;
    ui::SetHostMuted(hosts, KeyFor(1), true);
    ui::SetHostMuted(hosts, KeyFor(1), true);
    Check(hosts.size() == 1, "muting twice keeps one entry");
    Check(ui::IsHostMuted(hosts, KeyFor(1)), "the muted host is remembered");
    Check(!ui::IsHostMuted(hosts, KeyFor(2)), "another host still plays");
    ui::SetHostMuted(hosts, KeyFor(1), false);
    Check(hosts.empty(), "unmuting forgets the host");
    ui::SetHostMuted(hosts, Fingerprint{}, true);
    Check(hosts.empty(), "an empty key is never stored");
}

void TestMutedHostsRoundTrip() {
    std::printf("[muted hosts] the list survives the file and ignores junk...\n");
    const std::vector<Fingerprint> hosts{KeyFor(1), KeyFor(2)};
    const std::string text = ui::SerializeMutedHosts(hosts);
    Check(ui::ParseMutedHosts(text) == hosts, "serialize then parse is identity");
    Check(ui::ParseMutedHosts("junk\n\n  " + text + text) == hosts,
        "junk, blank lines and repeats are dropped");
    Check(ui::ParseMutedHosts("").empty(), "an empty file mutes nobody");
}

void TestMutedHostsAreCapped() {
    std::printf("[muted hosts] the list cannot grow without bound...\n");
    std::vector<Fingerprint> hosts;
    for (size_t i = 0; i < ui::kMaxMutedHosts + 5; ++i) ui::SetHostMuted(hosts, KeyFor(i), true);
    Check(hosts.size() == ui::kMaxMutedHosts, "the cap holds");
    Check(ui::IsHostMuted(hosts, KeyFor(ui::kMaxMutedHosts + 4)), "the newest host is kept");
    Check(!ui::IsHostMuted(hosts, KeyFor(0)), "the oldest one makes room");
    std::string text;
    for (size_t i = 0; i < ui::kMaxMutedHosts + 5; ++i)
        text += FormatFingerprint(KeyFor(i)) + "\n";
    Check(ui::ParseMutedHosts(text).size() == ui::kMaxMutedHosts, "and holds for a long file");
}

}

void RunMutedHostsTests() {
    TestMuteIsKeptPerHost();
    TestMutedHostsRoundTrip();
    TestMutedHostsAreCapped();
}
