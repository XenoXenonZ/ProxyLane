#include <iostream>
#include <cstring>

int ProcessArchitectureTestsMain();
int DohWakeupTestsMain();
int Socks5UdpCodecTestsMain();
int BoundedLogQueueTestsMain();
int MonitorLogFormatTestsMain();
int ProfileShareCodecTestsMain();
int UpdateReleaseTestsMain();
int UdpAssociationPolicyTestsMain();
int UdpPayloadPolicyTestsMain();
int DnsRedirectPolicyTestsMain();
int TargetRulesTestsMain();
int ProxyTransportPolicyTestsMain();
int InetCompatTestsMain();
int Ipv6BlockPolicyTestsMain();
int DirectIpv6RouteTestsMain();
int DnsAddressFamilyPolicyTestsMain();
int DnsNamePolicyTestsMain();
int DnsQueryPolicyTestsMain();
int DeferredMitigationPolicyTestsMain();
int AppContainerPipeAccessTestsMain();
int ProcessActionsTestsMain();
int AsyncSnapshotTestsMain();
int ProcessRegistryTestsMain();
int BrowserLaunchWatchTestsMain();
int StoreLaunchHistoryTestsMain();
int HookedChildWatchTestsMain();
int TlsSniSnifferTestsMain();
int AdminHelperTestsMain();
int UdpBlockLogLimiterTestsMain();
int UdpBlockLogProbe(const char* output);
int ExitProcessCleanupTestsMain();
int ScopedProcessSuspensionTestsMain();
int TrafficStatisticsTestsMain();
int SshSessionLifetimeTestsMain();

int DetourHooksTestsMain();

int DetourHooksTestCase(const char* name);

namespace
{
int RunTest(const char* name, int (*test)())
{
	std::cout << "Running " << name << "..." << std::endl;
	const int result = test();
	std::cout << name << (result == 0 ? " passed" : " failed") << std::endl;
	return result;
}
}

int main(int argc, char** argv)
{
    if (RunTest("DoH wakeup tests", DohWakeupTestsMain) != 0) return 1;
    if (RunTest("SSH session lifetime tests", SshSessionLifetimeTestsMain) != 0) return 1;
    if (argc == 2 && std::strcmp(argv[1], "--update-release") == 0)
        return UpdateReleaseTestsMain();
    if (RunTest("Update release tests", UpdateReleaseTestsMain) != 0) return 1;
    if (RunTest("Profile share codec tests", ProfileShareCodecTestsMain) != 0) return 1;
	if (argc == 3 && std::strcmp(argv[1], "--udp-block-probe") == 0)
		return UdpBlockLogProbe(argv[2]);
    if (RunTest("Monitor log format tests", MonitorLogFormatTestsMain) != 0) return 1;
	if (argc == 3 && std::strcmp(argv[1], "--detours-case") == 0)
		return DetourHooksTestCase(argv[2]);
	if (RunTest("Process architecture tests", ProcessArchitectureTestsMain) != 0) return 1;
	if (RunTest("Detours tests", DetourHooksTestsMain) != 0) return 1;
	if (RunTest("Traffic statistics tests", TrafficStatisticsTestsMain) != 0)
		return 1;
	if (RunTest("SOCKS5 UDP codec tests", Socks5UdpCodecTestsMain) != 0)
		return 1;
	if (RunTest("Bounded log queue tests", BoundedLogQueueTestsMain) != 0)
		return 1;
	if (RunTest("UDP association policy tests", UdpAssociationPolicyTestsMain) != 0)
		return 1;
	if (RunTest("UDP payload policy tests", UdpPayloadPolicyTestsMain) != 0)
		return 1;
	if (RunTest("DNS redirect policy tests", DnsRedirectPolicyTestsMain) != 0)
		return 1;
	if (RunTest("Target rules tests", TargetRulesTestsMain) != 0)
		return 1;
	if (RunTest("Proxy transport policy tests", ProxyTransportPolicyTestsMain) != 0)
		return 1;
	if (RunTest("Internet compatibility tests", InetCompatTestsMain) != 0)
		return 1;
	if (RunTest("Direct IPv6 route tests", DirectIpv6RouteTestsMain) != 0) return 1;
	if (RunTest("IPv6 block policy tests", Ipv6BlockPolicyTestsMain) != 0)
		return 1;
	if (RunTest("DNS address family policy tests", DnsAddressFamilyPolicyTestsMain) != 0)
		return 1;
	if (RunTest("DNS name policy tests", DnsNamePolicyTestsMain) != 0)
		return 1;
	if (RunTest("DNS query policy tests", DnsQueryPolicyTestsMain) != 0)
		return 1;
	if (RunTest("Deferred mitigation policy tests", DeferredMitigationPolicyTestsMain) != 0)
		return 1;
	if (RunTest("AppContainer pipe access tests", AppContainerPipeAccessTestsMain) != 0)
		return 1;
	if (RunTest("Async snapshot tests", AsyncSnapshotTestsMain) != 0) return 1;
	if (RunTest("Process actions tests", ProcessActionsTestsMain) != 0)
		return 1;
	if (RunTest("Process registry tests", ProcessRegistryTestsMain) != 0)
		return 1;
	if (RunTest("Browser launch watch tests", BrowserLaunchWatchTestsMain) != 0) return 1;
	if (RunTest("Store launch history tests", StoreLaunchHistoryTestsMain) != 0) return 1;
	if (RunTest("Hooked child watch tests", HookedChildWatchTestsMain) != 0) return 1;
	if (RunTest("TLS SNI sniffer tests", TlsSniSnifferTestsMain) != 0) return 1;
	if (RunTest("Admin helper tests", AdminHelperTestsMain) != 0) return 1;
	if (RunTest("UDP block log limiter tests", UdpBlockLogLimiterTestsMain) != 0)
		return 1;
	if (RunTest("Exit process cleanup tests", ExitProcessCleanupTestsMain) != 0)
		return 1;
	if (RunTest("Scoped process suspension tests", ScopedProcessSuspensionTestsMain) != 0)
		return 1;
	std::cout << "ProxyLane tests passed" << std::endl;
	return 0;
}
