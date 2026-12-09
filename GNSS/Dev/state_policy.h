#pragma once

#include <utilsPacketNMEA.h>
#include <utilsPacketNMEAPayload.h>
#include <utilsPacketNMEAPayloadPMTK.h>
#include <utilsPacketNMEAPayloadPSRF.h>

namespace dev
{
namespace state
{

class tContentNotSupported {};

constexpr int tContentSet_Msg_Last = 100;
constexpr int tContentSet_Msg_Skip = -1;

struct tPolicyMTK
{
	static std::vector<std::uint8_t> MakePacketNMEA_SetSerialPort(std::uint32_t baudrate)
	{
		return utils::packet::nmea::tPacketNMEA_Common_CRC(utils::packet::nmea::mtk::tContentPMTK_SetSerialPort(baudrate).GetPayload()).ToVector();
	}
};

struct tPolicyMTK_EB800A : public tPolicyMTK
{
	static constexpr tReceiverModel ReceiverModel = tReceiverModel::MTK_EB800A;
	static constexpr bool FindMsgsPropNoCRC = false;
	static constexpr int NumGGA = 0;
	static constexpr int NumGLL = 1;
	static constexpr int NumGSA = tContentSet_Msg_Skip; // GPGSA, GLGSA
	static constexpr int NumGSV = tContentSet_Msg_Skip;
	static constexpr int NumRMC = 2;
	static constexpr int NumVTG = 3;
	static constexpr int NumZDA = tContentSet_Msg_Last;
	using tContentGGA = utils::packet::nmea::mtk_eb800a::tContentGGA;
	using tContentGLL = utils::packet::nmea::mtk_eb800a::tContentGLL;
	using tContentGSA = utils::packet::nmea::mtk_eb800a::tContentGSA;
	using tContentGSV = utils::packet::nmea::mtk_eb800a::tContentGSV;
	using tContentRMC = utils::packet::nmea::mtk_eb800a::tContentRMC;
	using tContentVTG = utils::packet::nmea::mtk_eb800a::tContentVTG;
	using tContentZDA = utils::packet::nmea::mtk_eb800a::tContentZDA;
	using tContentP = utils::packet::nmea::mtk_eb800a::tContentP;
};

struct tPolicyMTK_SC872A : public tPolicyMTK
{
	static constexpr tReceiverModel ReceiverModel = tReceiverModel::MTK_SC872A;
	static constexpr bool FindMsgsPropNoCRC = false;
	static constexpr int NumGGA = 0;
	static constexpr int NumGLL = tContentSet_Msg_Skip;
	static constexpr int NumGSA = tContentSet_Msg_Skip; // GPGSA, GLGSA
	static constexpr int NumGSV = tContentSet_Msg_Skip;
	static constexpr int NumRMC = 1;
	static constexpr int NumVTG = 2;
	static constexpr int NumZDA = tContentSet_Msg_Last;
	using tContentGGA = utils::packet::nmea::mtk_sc872a::tContentGGA;
	using tContentGLL = utils::packet::nmea::mtk_sc872a::tContentGLL;
	using tContentGSA = utils::packet::nmea::mtk_sc872a::tContentGSA;
	using tContentGSV = utils::packet::nmea::mtk_sc872a::tContentGSV;
	using tContentRMC = utils::packet::nmea::mtk_sc872a::tContentRMC;
	using tContentVTG = utils::packet::nmea::mtk_sc872a::tContentVTG;
	using tContentZDA = utils::packet::nmea::mtk_sc872a::tContentZDA;
	using tContentP = utils::packet::nmea::mtk_sc872a::tContentP;
};

struct tPolicySiRF
{
	static std::vector<std::uint8_t> MakePacketNMEA_SetSerialPort(std::uint32_t baudrate)
	{
		return utils::packet::nmea::tPacketNMEA_Common_CRC(utils::packet::nmea::sirf::tContentPSRF_SetSerialPort(baudrate).GetPayload()).ToVector();
	}
};

struct tPolicySiRF_GSU7x : public tPolicySiRF
{
	static constexpr tReceiverModel ReceiverModel = tReceiverModel::SiRF_GSU7x;
	static constexpr bool FindMsgsPropNoCRC = true;
	static constexpr int NumGGA = 0;
	static constexpr int NumGLL = 1;
	static constexpr int NumGSA = 2;
	static constexpr int NumGSV = tContentSet_Msg_Skip;
	static constexpr int NumRMC = 3;
	static constexpr int NumVTG = 4;
	static constexpr int NumZDA = tContentSet_Msg_Last;
	using tContentGGA = utils::packet::nmea::sirf_gsu7x::tContentGGA;
	using tContentGLL = utils::packet::nmea::sirf_gsu7x::tContentGLL;
	using tContentGSA = utils::packet::nmea::sirf_gsu7x::tContentGSA;
	using tContentGSV = utils::packet::nmea::sirf_gsu7x::tContentGSV;
	using tContentRMC = utils::packet::nmea::sirf_gsu7x::tContentRMC;
	using tContentVTG = utils::packet::nmea::sirf_gsu7x::tContentVTG;
	using tContentZDA = utils::packet::nmea::sirf_gsu7x::tContentZDA;
	using tContentP = utils::packet::nmea::sirf_gsu7x::tContentP;
};

struct tPolicySiRF_LR9548S : public tPolicySiRF
{
	static constexpr tReceiverModel ReceiverModel = tReceiverModel::SiRF_LR9548S;
	static constexpr bool FindMsgsPropNoCRC = false;
	static constexpr int NumGGA = 0;
	static constexpr int NumGLL = tContentSet_Msg_Skip;
	static constexpr int NumGSA = 1;
	static constexpr int NumGSV = tContentSet_Msg_Skip;
	static constexpr int NumRMC = 2;
	static constexpr int NumVTG = tContentSet_Msg_Last;
	static constexpr int NumZDA = tContentSet_Msg_Skip;
	using tContentGGA = utils::packet::nmea::sirf_lr9548s::tContentGGA;
	using tContentGLL = utils::packet::nmea::sirf_lr9548s::tContentGLL;
	using tContentGSA = utils::packet::nmea::sirf_lr9548s::tContentGSA;
	using tContentGSV = utils::packet::nmea::sirf_lr9548s::tContentGSV;
	using tContentRMC = utils::packet::nmea::sirf_lr9548s::tContentRMC;
	using tContentVTG = utils::packet::nmea::sirf_lr9548s::tContentVTG;
	using tContentZDA = tContentNotSupported;
	using tContentP = utils::packet::nmea::sirf_lr9548s::tContentP;
};

struct tPolicyUBlox
{
	static std::vector<std::uint8_t> MakePacketNMEA_SetSerialPort(std::uint32_t baudrate)
	{
		return utils::packet::nmea::tPacketNMEA_Common_CRC(utils::packet::nmea::sirf::tContentPSRF_SetSerialPort(baudrate).GetPayload()).ToVector();
	}
};

struct tPolicyUBlox_TIM4H : public tPolicyUBlox
{
	static constexpr tReceiverModel ReceiverModel = tReceiverModel::SiRF_LR9548S;
	static constexpr bool FindMsgsPropNoCRC = false;
	static constexpr int NumGGA = 0;
	static constexpr int NumGLL = 1;
	static constexpr int NumGSA = 2;
	static constexpr int NumGSV = tContentSet_Msg_Skip;
	static constexpr int NumRMC = 3;
	static constexpr int NumVTG = 4;
	static constexpr int NumZDA = tContentSet_Msg_Last;
	using tContentGGA = utils::packet::nmea::ublox_tim4h::tContentGGA;
	using tContentGLL = utils::packet::nmea::ublox_tim4h::tContentGLL;
	using tContentGSA = utils::packet::nmea::ublox_tim4h::tContentGSA;
	using tContentGSV = utils::packet::nmea::ublox_tim4h::tContentGSV;
	using tContentRMC = utils::packet::nmea::ublox_tim4h::tContentRMC;
	using tContentVTG = utils::packet::nmea::ublox_tim4h::tContentVTG;
	using tContentZDA = utils::packet::nmea::ublox_tim4h::tContentZDA;
	using tContentP = tContentNotSupported; //  utils::packet::nmea::ublox_tim4h::tContentP;
};

}
}
