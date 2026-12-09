#include "state_init.h"
#include "state_policy.h"

#include <utilsPacketNMEAPayload.h>
#include <utilsPacketNMEAPayloadPSRF.h>
#include <utilsString.h>

namespace dev
{
namespace state
{

using namespace utils::packet::nmea;

std::optional<tDataSetHW> TrySiRF_Parse_Legacy(const std::vector<sirf_legacy::tContentPSRF_TXT>& a_rsp, tDataSetHW a_dsHW)
{
	if (a_rsp.empty())
		return {};
	for (auto& i : a_rsp)
	{
		if (i.Value.size() != 3)
			continue;
		if (utils::string::Contains(i.Value[2], "Version ")) // $PSRFTXTVersion ...*XX
		{
			a_dsHW.Manufacturer = "LEADTEK";
			std::vector<std::string_view> strs = utils::string::SplitTrimString(i.Value[2], ' ');
			if (strs.size() == 2)
				a_dsHW.Firmware = strs[1];
			a_dsHW.Model = "LR9548S";
			a_dsHW.ModelID = tReceiverModel::SiRF_LR9548S;
		}
	}
	if (a_dsHW.Model.empty())
		return {};
	return a_dsHW;
}

std::optional<tDataSetHW> TrySiRF_Parse(const std::vector<sirf_legacy::tContentPSRF_TXT>& a_rsp, tDataSetHW a_dsHW)
{
	if (a_rsp.empty())
		return {};
	for (auto& i : a_rsp)
	{
		if (i.Value.size() < 3)
			continue;
		std::vector<std::string_view> strs = utils::string::SplitTrimString(i.Value[2], ':');
		if (strs.size() < 2)
			continue;
		if (utils::string::Contains(strs[0], "GSU"))
		{
			a_dsHW.Model = strs[0];
			a_dsHW.ModelID = tReceiverModel::SiRF_GSU7x;
			a_dsHW.Manufacturer = strs[1];
			if (i.Value.size() == 4)
				a_dsHW.Manufacturer += "," + i.Value[3];
		}
		else if (strs[0] == "Firmware Checksum")
		{
			a_dsHW.FirmwareID = strs[1];
		}
	}
	if (a_dsHW.Model.empty())
		return {};
	return a_dsHW;
}

std::optional<std::pair<tDataSetHW, tStatus>> TrySiRF(tPortUART& a_port, const tConfig& a_config)
{
	a_port.Flush(); // Discard stale data.
	a_port.Send("$PSRF101,0,0,0,0,0,0,12,1*15\xd\xa"); // Hot Restart
	//a_port.Send("$PSRF101,0,0,0,0,0,0,12,2*16\xd\xa"); // Warm Restart
	//a_port.Send("$PSRF101,0,0,0,0,0,0,12,4*10\xd\xa"); // Cold Restart
	//a_port.Send("$PSRF101,0,0,0,0,0,0,12,8*1C\xd\xa"); // Full Cold Restart (old receivers can ignore that)
	std::vector<sirf_legacy::tContentPSRF_TXT> rsp = ReceiveResponse<tPacketNMEANoCRC, sirf_legacy::tContentPSRF_TXT>(a_port, 9);
	if (rsp.empty())
		return {};
	tDataSetHW dsHW{};
	dsHW.Chip = chip_id::SiRF;
	std::optional<tDataSetHW> dsHWOpt = TrySiRF_Parse_Legacy(rsp, dsHW);
	if (!dsHWOpt.has_value())
		dsHWOpt = TrySiRF_Parse(rsp, dsHW);
	if (!dsHWOpt.has_value())
		return {};

	if (!SetSerialPortBR<tPolicySiRF>(a_port, a_config))
		return { { dsHW, tStatus::InitSetBaudrate } };

	if (dsHWOpt->ModelID == tReceiverModel::SiRF_LR9548S)
	{
		a_port.Send("$PSRF103,02,00,01,01*27\xd\xa"); // GSA is send each second with checksum enabled.
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
		a_port.Send("$PSRF103,03,00,01,01*26\xd\xa"); // GSV is send each second with checksum enabled.
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
		// Message ZDA is not supported by LR9548S.
	}
	return { { *dsHWOpt, tStatus::None } };
}

}
}
