#include "Tests.h"
#include "support/TestSupport.h"

#include "deskhubp/ffi/SettingsFfi.h"
#include "deskhubp/system/MutedHostsFile.h"
#include "deskhubp/system/TrustStoreFile.h"

#include <cstdio>

namespace {

deskhub::Fingerprint KeyFor(uint8_t seed) {
    deskhub::Fingerprint fp;
    fp.bytes.fill(seed);
    return fp;
}

void TestMuteFollowsTheHostKey() {
    std::printf("[muted hosts] a muted host stays muted when its address changes...\n");
    const IsolatedAppData data("deskhub-muted-hosts");
    deskhubp::RememberTrustedHost(KeyFor(1), "music", "192.168.1.20:47777", 100);
    deskhubp::RememberTrustedHost(KeyFor(2), "office", "192.168.1.30:47777", 100);

    Check(!deskhubp::IsHostMuted("192.168.1.20:47777"), "a host starts audible");
    Check(deskhubp::RememberHostMuted("192.168.1.20:47777", true), "the choice is written");
    Check(deskhubp::IsHostMuted("192.168.1.20:47777"), "and read back");
    Check(deskhubp::IsHostMuted("192.168.1.20"), "an address without a port means the default one");
    Check(!deskhubp::IsHostMuted("192.168.1.30:47777"), "the other host still plays");

    deskhubp::TouchTrustedHost(KeyFor(1), "192.168.1.99:47777", 200);
    Check(deskhubp::IsHostMuted("192.168.1.99:47777"), "the choice moved with the host");

    Check(deskhubp::RememberHostMuted("192.168.1.99:47777", false), "unmuting is written");
    Check(!deskhubp::IsHostMuted("192.168.1.99:47777"), "and the host plays again");
}

void TestUnknownHostIsNeverStored() {
    std::printf("[muted hosts] an address nobody trusts is not remembered...\n");
    const IsolatedAppData data("deskhub-muted-unknown");
    Check(!deskhubp::RememberHostMuted("192.168.1.77:47777", true), "there is no key to store");
    Check(!deskhubp::IsHostMuted("192.168.1.77:47777"), "so it plays");
    Check(!deskhubp::IsHostMuted("not an address"), "and junk is not muted");
}

void TestLastPageBridge() {
    std::printf("[settings] the managed apps save and read the last page...\n");
    const IsolatedAppData data("deskhub-last-page");
    Check(dh_last_page() == 1, "a first launch opens Client");
    dh_set_last_page(0);
    Check(dh_last_page() == 0, "Host is remembered");
    dh_set_last_page(9);
    Check(dh_last_page() == 0, "a page that does not exist is ignored");
}

}

void RunMutedHostsFileTests() {
    TestMuteFollowsTheHostKey();
    TestUnknownHostIsNeverStored();
    TestLastPageBridge();
}
