#pragma once

#include <chrono>
#include <string>

namespace dev
{

namespace chip_id
{

constexpr char MTK[] = "MTK";
constexpr char SiRF[] = "SiRF";
constexpr char ublox[] = "ublox";

}

enum class tReceiverModel
{
	None,
	MTK_EB800A,
	MTK_SC872A,
	SiRF_GSU7x,
	SiRF_LR9548S,
	UBlox_TIM4H,
};

struct tDataSetHW
{
	std::chrono::steady_clock::time_point m_StartTimePoint;
	std::string Manufacturer;
	std::string Model;
	std::string Firmware;
	std::string FirmwareID; // ID/CRC
	std::string Chip;
	//std::string ChipModel;
	//std::string Status;
	tReceiverModel ModelID;

	tDataSetHW()
		:m_StartTimePoint(std::chrono::steady_clock::now()),
		ModelID(tReceiverModel::None)
	{
	}

	std::chrono::seconds GetUptime() const
	{
		auto now = std::chrono::steady_clock::now();
		auto diff = now - m_StartTimePoint;
		return std::chrono::duration_cast<std::chrono::seconds>(diff);
	}

	std::string ToString() const
	{
		std::string Str;
		Str +=   "Manufacturer: " + Manufacturer;
		Str += "\nModel:        " + Model;
		Str += "\nFirmware:     " + Firmware;
		Str += "\nFirmware ID:  " + FirmwareID;
		Str += "\nChip:         " + Chip;
		//Str += "\nStatus:       " + Status;
		return Str;
	}
};

}
