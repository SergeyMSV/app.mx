#include "state_init.h"

namespace dev
{
namespace state
{

std::optional<std::pair<tDataSetHW, tStatus>> TryMTK(tPortUART& port, const tConfig& dsConfig);
std::optional<std::pair<tDataSetHW, tStatus>> TrySiRF(tPortUART& port, const tConfig& dsConfig);
std::optional<std::pair<tDataSetHW, tStatus>> TryUBlox(tPortUART& a_port, const tConfig& a_config);

std::uint32_t AutoSelectBR(tPortUART& port)
{
	const std::uint32_t BR = port.GetBaudRate();
	if (ReceiveAnyNMEA<tPacketNMEA>(port)) // It tests at the default baudrate.
		return BR;
	const std::uint32_t BRs[] = { 4800, 9600, 19200, 38400 };
	for (auto i : BRs)
	{
		port.SetBaudRate(i);
		port.Flush(); // Discard data received at the previous baudrate.
		if (ReceiveAnyNMEA<tPacketNMEA>(port))
			return i;
	}
	port.SetBaudRate(BR); // The baudrate shall be restored if no packets found.
	return 0;
}

std::pair<tDataSetHW, tStatus> Init(tPortUART& port, const tConfig& dsConfig)
{
	if (AutoSelectBR(port) == 0)
		return { {}, tStatus::InitNotResponded };

	std::optional<std::pair<tDataSetHW, tStatus>> DsHWStatusOpt;
	DsHWStatusOpt = TrySiRF(port, dsConfig);
	if (!DsHWStatusOpt.has_value())
		DsHWStatusOpt = TryMTK(port, dsConfig);
	if (!DsHWStatusOpt.has_value())
		DsHWStatusOpt = TryUBlox(port, dsConfig);
	if (!DsHWStatusOpt.has_value())
		return { {}, tStatus::InitNotSupported };

	return *DsHWStatusOpt;
}

}
}
