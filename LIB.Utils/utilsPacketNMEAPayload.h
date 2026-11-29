///////////////////////////////////////////////////////////////////////////////////////////////////
// utilsPacketNMEAPayload
// 2020-01-31 - 2026-11-03
// C++20
///////////////////////////////////////////////////////////////////////////////////////////////////
#pragma once

#include "utilsPacketNMEAType.h"

#include <chrono>

namespace utils
{
namespace packet
{
namespace nmea
{
namespace wnro
{

std::chrono::year_month_day GetCorrectedDateWNRO(std::time_t a_tm, std::chrono::year_month_day a_dateNow);

}
namespace base
{
///////////////////////////////////////////////////////////////////////////////////////////////////
template
<
	typename TTime,
	typename TLatitude,
	typename TLongitude,
	typename TSatQty,
	typename THDOP,
	typename TAltitude,
	typename TGeoidSeparation,
	typename TDiffAge,
	typename TDiffStation
>
struct tContentGGA : public type::tTypeVerified	// Global Positioning System Fix Data
{
	using tQuality = type::tQualityNoNull;	// 0

	type::tGNSS GNSS;
	TTime Time;								// UTC Time
	TLatitude Latitude;
	TLongitude Longitude;
	tQuality Quality = tQuality(0);			// GPS Quality Indicator (Position Fix Indicator, 1 digit)
	TSatQty SatUsed = TSatQty(0);			// Satellites Used
	THDOP HDOP;								// Horizontal Dilution of Precision 
	TAltitude Altitude;						// Altitude re: mean-sea-level (geoid), meters
	TGeoidSeparation GeoidSeparation;		// Geoidal Separation: the difference between the WGS-84 earth ellipsoid surface and mean-sea-level (geoid) surface, "-" = mean-sea-level surface below WGS - 84 ellipsoid surface.
	TDiffAge DiffAge;						// Age of Differential Corrections
	TDiffStation DiffStation;				// Diff. Reference Station ID

	tContentGGA() = default;
	explicit tContentGGA(const std::vector<std::string>& val)
	{
		if (val.size() != 15 || !val[0].ends_with(GetID()))
		{
			SetVerified(false);
			return;
		}
		GNSS = type::tGNSS(val[0]);
		Time = TTime(val[1]);
		Latitude = TLatitude(val[2], val[3]);
		Longitude = TLongitude(val[4], val[5]);
		Quality = tQuality(val[6]);
		SatUsed = TSatQty(val[7]);
		HDOP = THDOP(val[8]);
		Altitude = TAltitude(val[9], val[10]);
		GeoidSeparation = TGeoidSeparation(val[11], val[12]);
		DiffAge = TDiffAge(val[13]);
		DiffStation = TDiffStation(val[14]);
	}

	static const char* GetID() { return "GGA"; }

	bool IsVerified() const { return type::tTypeVerified::IsVerified() && type::IsVerified(GNSS, Time, Latitude, Longitude, Quality, SatUsed, HDOP, Altitude, GeoidSeparation, DiffAge, DiffStation); }

	std::vector<std::string> GetPayload() const
	{
		if (!IsVerified())
			return {};
		std::vector<std::string> Data;
		Data.push_back(GNSS.ToString() + GetID());
		Data.push_back(Time.ToString());
		Data.push_back(Latitude.ToStringValue());
		Data.push_back(Latitude.ToStringHemisphere());
		Data.push_back(Longitude.ToStringValue());
		Data.push_back(Longitude.ToStringHemisphere());
		Data.push_back(Quality.ToString());
		Data.push_back(SatUsed.ToString());
		Data.push_back(HDOP.ToString());
		Data.push_back(Altitude.ToStringValue());
		Data.push_back(Altitude.ToStringUnit());
		Data.push_back(GeoidSeparation.ToStringValue());
		Data.push_back(GeoidSeparation.ToStringUnit());
		Data.push_back(DiffAge.ToString());
		Data.push_back(DiffStation.ToString());
		return Data;
	}
};
///////////////////////////////////////////////////////////////////////////////////////////////////
template
<
	typename TLatitude,
	typename TLongitude,
	typename TTime
>
struct tContentGLL7 : public type::tTypeVerified	// Geographic Position - Latitude/Longitude
{
	type::tGNSS GNSS;
	TLatitude Latitude;
	TLongitude Longitude;
	TTime Time;								// UTC Time
	type::tStatusNoNull Status;				// A = Data valid, V = Navigation receiver warning

	tContentGLL7() = default;
	explicit tContentGLL7(const std::vector<std::string>& val)
	{
		if (val.size() < 7 || !val[0].ends_with(GetID()))
		{
			SetVerified(false);
			return;
		}
		GNSS = type::tGNSS(val[0]);
		Latitude = TLatitude(val[1], val[2]);
		Longitude = TLongitude(val[3], val[4]);
		Time = TTime(val[5]);
		Status = type::tStatusNoNull(val[6]);
	}

	static const char* GetID() { return "GLL"; }

	bool IsVerified() const { return type::tTypeVerified::IsVerified() && type::IsVerified(GNSS, Latitude, Longitude, Time, Status); }

	std::vector<std::string> GetPayload() const
	{
		if (!IsVerified())
			return {};
		std::vector<std::string> Data;
		Data.push_back(GNSS.ToString() + GetID());
		Data.push_back(Latitude.ToStringValue());
		Data.push_back(Latitude.ToStringHemisphere());
		Data.push_back(Longitude.ToStringValue());
		Data.push_back(Longitude.ToStringHemisphere());
		Data.push_back(Time.ToString());
		Data.push_back(Status.ToString());
		return Data;
	}
};

template
<
	typename TLatitude,
	typename TLongitude,
	typename TTime,
	typename TMode
>
struct tContentGLL8 : public tContentGLL7<TLatitude, TLongitude, TTime> // NMEA version 2.3 and later
{
	using tBase = tContentGLL7<TLatitude, TLongitude, TTime>;

	TMode Mode;								// Positioning system Mode Indicator

	tContentGLL8() = default;
	explicit tContentGLL8(const std::vector<std::string>& val)
		:tBase(val)
	{
		if (val.size() != 8)
		{
			tBase::SetVerified(false);
			return;
		}
		Mode = TMode(val[7]);
	}

	bool IsVerified() const { return tBase::IsVerified() && type::IsVerified(Mode); }

	std::vector<std::string> GetPayload() const
	{
		if (!IsVerified())
			return {};
		std::vector<std::string> Data = tBase::GetPayload();
		Data.push_back(Mode.ToString());
		return Data;
	}
};
///////////////////////////////////////////////////////////////////////////////////////////////////
template
<
	typename THDOP
>
struct tContentGSA : public type::tTypeVerified	// GNSS DOP and Active Satellites
{
	using tFixStatus = type::tUIntFixedNoNull<1>;
	using tSatID = type::tUIntFixed<2>;				// 00		Satellite ID (GPS: 1-32, SBAS 33-64 (33=PRN120), GLONASS: 65-96) 

	static constexpr std::size_t ChannelQty = 12;

	type::tGNSS GNSS;
	char OperMode = 0;						// M = Manual, forced to operate in 2D or 3D mode; A = Automatic, allowed to automatically switch 2D/3D
	tFixStatus FixStatus = tFixStatus(0);	// 1 = Fix not available, 2 = 2D, 3 = 3D
	tSatID SatsOnChannels[ChannelQty];		// ID numbers of satellites used in solution
	THDOP PDOP;
	THDOP HDOP;
	THDOP VDOP;

	tContentGSA() = default;
	explicit tContentGSA(const std::vector<std::string>& val)
	{
		if (val.size() != 18 || !val[0].ends_with(GetID()) || val[1].size() != 1 || val[2].size() != 1)
		{
			SetVerified(false);
			return;
		}
		GNSS = type::tGNSS(val[0]);
		OperMode = val[1][0];
		FixStatus = tFixStatus(val[2]);
		for (std::size_t i = 0; i < ChannelQty; ++i)
		{
			SatsOnChannels[i] = tSatID(val[3 + i]);
		}
		PDOP = THDOP(val[15]);
		HDOP = THDOP(val[16]);
		VDOP = THDOP(val[17]);
	}

	static const char* GetID() { return "GSA"; }

	bool IsVerified() const
	{
		if (!type::tTypeVerified::IsVerified() || !type::IsVerified(GNSS, FixStatus, PDOP, HDOP, VDOP) || (OperMode != 'M' && OperMode != 'A')
			|| FixStatus.GetValue() > 3)
			return false;
		for (const auto& i : SatsOnChannels)
		{
			if (!i.IsVerified())
				return false;
		}
		return true;
	}

	std::vector<std::string> GetPayload() const
	{
		if (!IsVerified())
			return {};
		std::vector<std::string> Data;
		Data.push_back(GNSS.ToString() + GetID());
		Data.push_back(OperMode ? std::string(1, OperMode) : "");
		Data.push_back(FixStatus.ToString());
		for (const auto& i : SatsOnChannels)
		{
			Data.push_back(i.ToString());
		}
		Data.push_back(PDOP.ToString());
		Data.push_back(HDOP.ToString());
		Data.push_back(VDOP.ToString());
		return Data;
	}
};
///////////////////////////////////////////////////////////////////////////////////////////////////
template
<
	typename TElevation,
	typename TAzimuth,
	typename TSNR
>
struct tContentGSV : public type::tTypeVerified	// GNSS Satellites in View
{
	using tMsgQty = type::tUIntFixedNoNull<1>;			// 0		Total number of messages, 1 to 9
	using tMsgNum = type::tUIntFixedNoNull<1>;			// 0		Message number, 1 to 9
	using tSatInViewQty = type::tUIntFixedNoNull<2>;	// 00 - 99
	using tSatID = type::tUIntFixedNoNull<2>;			// 00		Satellite ID (GPS: 1-32, SBAS 33-64 (33=PRN120), GLONASS: 65-96) 

	struct tSatellite
	{
		tSatID ID;							// Satellite ID (GPS: 1-32, SBAS 33-64 (33=PRN120), GLONASS: 65-96) 
		TElevation Elevation;				// Degree (Maximum 90)
		TAzimuth Azimuth;					// Degree (Range 0 to 359)
		TSNR SNR;							// SNR (C/No) 00-99 dB-Hz, null when not tracking
	};

	type::tGNSS GNSS;
	tMsgQty MsgQty;							// Total number of messages, 1 to 9
	tMsgNum MsgNum;							// Message number, 1 to 9
	tSatInViewQty SatInView;				// Satellites in View 
	std::vector<tSatellite> Sats;

	tContentGSV() = default;
	explicit tContentGSV(const std::vector<std::string>& val)
	{
		if (val.size() < 4 || !val[0].ends_with(GetID()))
		{
			SetVerified(false);
			return;
		}
		GNSS = type::tGNSS(val[0]);
		MsgQty = tMsgQty(val[1]);
		MsgNum = tMsgNum(val[2]);
		SatInView = tSatInViewQty(val[3]);
		const int SatQtyMsg = static_cast<int>((val.size() - 3) / 4);
		for (int i = 1; i <= SatQtyMsg; ++i)
		{
			int Index = 4 * i;
			tSatellite Sat{};
			Sat.ID = tSatID(val[Index]);
			Sat.Elevation = TElevation(val[Index + 1]);
			Sat.Azimuth = TAzimuth(val[Index + 2]);
			Sat.SNR = TSNR(val[Index + 3]);
			Sats.push_back(Sat);
		}
	}

	static const char* GetID() { return "GSV"; }

	bool IsVerified() const
	{
		if (!type::tTypeVerified::IsVerified() || !type::IsVerified(GNSS, MsgQty, MsgNum, SatInView))
			return false;
		for (const auto& i : Sats)
		{
			if (!type::IsVerified(i.ID, i.Elevation, i.Azimuth, i.SNR))
				return false;
		}
		return true;
	}

	std::vector<std::string> GetPayload() const
	{
		if (!IsVerified())
			return {};
		std::vector<std::string> Data;
		Data.push_back(GNSS.ToString() + GetID());
		Data.push_back(MsgQty.ToString());
		Data.push_back(MsgNum.ToString());
		Data.push_back(SatInView.ToString());
		for (auto& i : Sats)
		{
			Data.push_back(i.ID.ToString());
			Data.push_back(i.Elevation.ToString());
			Data.push_back(i.Azimuth.ToString());
			Data.push_back(i.SNR.ToString());
		}
		return Data;
	}
};
///////////////////////////////////////////////////////////////////////////////////////////////////
template
<
	typename TTime,
	typename TLatitude,
	typename TLongitude,
	typename TSpeed,
	typename TCourse,
	typename TDate
>
struct tContentRMC12 : public type::tTypeVerified	// Recommended Minimum Specific GNSS Data
{
	type::tGNSS GNSS;
	TTime Time;								// UTC Time
	type::tStatusNoNull Status;				// A = Data valid, V = Navigation receiver warning
	TLatitude Latitude;
	TLongitude Longitude;
	TSpeed Speed;							// Speed Over Ground, knots
	TCourse Course;							// Course Over Ground, degrees
	TDate Date;

	tContentRMC12() = default;
	explicit tContentRMC12(const std::vector<std::string>& val)
	{
		if (val.size() < 12 || !val[0].ends_with(GetID()) || !val[10].empty() || !val[11].empty()) // 10 and 11 stand for Magnetic variation (not supported by receiver))
		{
			SetVerified(false);
			return;
		}
		GNSS = type::tGNSS(val[0]);
		Time = TTime(val[1]);
		Status = type::tStatusNoNull(val[2]);
		Latitude = TLatitude(val[3], val[4]);
		Longitude = TLongitude(val[5], val[6]);
		Speed = TSpeed(val[7]);
		Course = TCourse(val[8]);
		Date = TDate(val[9]);
	}

	static const char* GetID() { return "RMC"; }

	bool IsVerified() const { return type::tTypeVerified::IsVerified() && type::IsVerified(GNSS, Time, Status, Latitude, Longitude, Speed, Course, Date); }

	std::pair<std::time_t, std::uint32_t> GetDateTime() const
	{
		if (!IsVerified())
			return {};
		auto [DtSec, Milliseconds] = utils::packet::nmea::type::hide::SplitDouble(Time.GetValue(), 3); // 3 -> milliseconds
		std::time_t DateTime = Date.GetValue() + DtSec;
		return { DateTime, Milliseconds };
	}

	std::vector<std::string> GetPayload() const
	{
		if (!IsVerified())
			return {};
		std::vector<std::string> Data;
		Data.push_back(GNSS.ToString() + GetID());
		Data.push_back(Time.ToString());
		Data.push_back(Status.ToString());
		Data.push_back(Latitude.ToStringValue());
		Data.push_back(Latitude.ToStringHemisphere());
		Data.push_back(Longitude.ToStringValue());
		Data.push_back(Longitude.ToStringHemisphere());
		Data.push_back(Speed.ToString());
		Data.push_back(Course.ToString());
		Data.push_back(Date.ToString());
		Data.push_back("");
		Data.push_back("");
		return Data;
	}
};

template
<
	typename TTime,
	typename TLatitude,
	typename TLongitude,
	typename TSpeed,
	typename TCourse,
	typename TDate,
	typename TMode
>
struct tContentRMC13 : public tContentRMC12<TTime, TLatitude, TLongitude, TSpeed, TCourse, TDate> // NMEA version 2.3 and later
{
	using tBase = tContentRMC12<TTime, TLatitude, TLongitude, TSpeed, TCourse, TDate>;

	TMode Mode;								// Positioning system Mode Indicator

	tContentRMC13() = default;
	explicit tContentRMC13(const std::vector<std::string>& val)
		:tBase(val)
	{
		if (val.size() != 13)
		{
			tBase::SetVerified(false);
			return;
		}
		Mode = TMode(val[12]);
	}

	bool IsVerified() const { return tBase::IsVerified() && type::IsVerified(Mode); }

	std::vector<std::string> GetPayload() const
	{
		if (!IsVerified())
			return {};
		std::vector<std::string> Data = tBase::GetPayload();
		Data.push_back(Mode.ToString());
		return Data;
	}
};
///////////////////////////////////////////////////////////////////////////////////////////////////
template
<
	typename TCourse,
	typename TSpeed,
	bool ConstFixedFields = true
>
struct tContentVTG9 : public type::tTypeVerified	// Course Over Ground and Ground Speed
{
	type::tGNSS GNSS;
	TCourse Course;							// Course Over Ground, degrees
	TSpeed Speed;							// Speed Over Ground, knots
	TSpeed SpeedKmH;						// Speed Over Ground, km/h

	tContentVTG9() = default;
	explicit tContentVTG9(const std::vector<std::string>& val)
	{
		if (val.size() < 9 || !val[0].ends_with(GetID()) || val[3] != "")
		{
			SetVerified(false);
			return;
		}

		if constexpr (ConstFixedFields)
		{
			if (val[2] != "T" || val[4] != "M" || val[6] != "N" || val[8] != "K")
			{
				SetVerified(false);
				return;
			}
		}
		// Some receivers can leave fixed fields empty if there is no other data included in the message.
		else if ((val[1] != "" && val[2] != "T" && val[4] != "M") || (val[5] != "" && val[6] != "N") || (val[7] != "" && val[8] != "K"))
		{
			SetVerified(false);
			return;
		}

		GNSS = type::tGNSS(val[0]);
		Course = TCourse(val[1]);
		Speed = TSpeed(val[5]);
		SpeedKmH = TSpeed(val[7]);
	}

	static const char* GetID() { return "VTG"; }

	bool IsVerified() const { return type::tTypeVerified::IsVerified() && type::IsVerified(GNSS, Course, Speed, SpeedKmH); }

	std::vector<std::string> GetPayload() const
	{
		if (!IsVerified())
			return {};
		std::vector<std::string> Data;
		Data.push_back(GNSS.ToString() + GetID());
		Data.push_back(Course.ToString());
		Data.push_back(ConstFixedFields || !Course.IsEmpty() ? "T" : "");
		Data.push_back("");
		Data.push_back(ConstFixedFields || !Course.IsEmpty() ? "M" : "");
		Data.push_back(Speed.ToString());
		Data.push_back(ConstFixedFields || !Speed.IsEmpty() ? "N" : "");
		Data.push_back(SpeedKmH.ToString());
		Data.push_back(ConstFixedFields || !SpeedKmH.IsEmpty() ? "K" : "");
		return Data;
	}
};

template
<
	typename TCourse,
	typename TSpeed,
	typename TMode,
	bool ConstFixedFields = true
>
struct tContentVTG10 : public tContentVTG9<TCourse, TSpeed, ConstFixedFields>
{
	using tBase = tContentVTG9<TCourse, TSpeed, ConstFixedFields>;

	TMode Mode;								// Positioning system Mode Indicator

	tContentVTG10() = default;
	explicit tContentVTG10(const std::vector<std::string>& val)
		:tBase(val)
	{
		if (val.size() != 10)
		{
			tBase::SetVerified(false);
			return;
		}
		Mode = TMode(val[9]);
	}

	bool IsVerified() const { return tBase::IsVerified() && type::IsVerified(Mode); }

	std::vector<std::string> GetPayload() const
	{
		if (!IsVerified())
			return {};
		std::vector<std::string> Data = tBase::GetPayload();
		Data.push_back(Mode.ToString());
		return Data;
	}
};
///////////////////////////////////////////////////////////////////////////////////////////////////
template
<
	typename TTime,
	typename TDay,
	typename TMonth,
	typename TYear,
	typename TLocalZoneHours,
	typename TLocalZoneMinutes
>
struct tContentZDA : public type::tTypeVerified	// Time & Date
{
	type::tGNSS GNSS;
	TTime Time;								// UTC Time
	TDay Day;								// Day, 01 to 31
	TMonth Month;							// Month, 01 to 12
	TYear Year;								// Year, (for MTK 3333 from 1980 to 2079)
	TLocalZoneHours LocalZoneHours;			// Offset from UTC, 00 to �13 hrs
	TLocalZoneMinutes LocalZoneMinutes;		// Offset from UTC, 00 to +59

	tContentZDA() = default;
	explicit tContentZDA(const std::vector<std::string>& val)
	{
		if (val.size() != 7 || !val[0].ends_with(GetID()))
		{
			SetVerified(false);
			return;
		}
		GNSS = type::tGNSS(val[0]);
		Time = TTime(val[1]);
		Day = TDay(val[2]);
		Month = TMonth(val[3]);
		Year = TYear(val[4]);
		LocalZoneHours = TLocalZoneHours(val[5]);
		LocalZoneMinutes = TLocalZoneMinutes(val[6]);
	}

	static const char* GetID() { return "ZDA"; }

	bool IsVerified() const { return type::tTypeVerified::IsVerified() && type::IsVerified(GNSS, Time, Day, Month, Year, LocalZoneHours, LocalZoneMinutes); }

	std::pair<std::time_t, std::uint32_t> GetDateTime() const
	{
		if (!IsVerified())
			return {};
		auto [DtSec, Milliseconds] = utils::packet::nmea::type::hide::SplitDouble(Time.GetValue(), 3); // 3 -> milliseconds
		std::chrono::year_month_day date(std::chrono::year(Year.GetValue()), std::chrono::month(Month.GetValue()), std::chrono::day(Day.GetValue()));
		if (!date.ok())
			return {};
		auto dateTime = std::chrono::sys_days(date) + std::chrono::seconds(DtSec);
		return { std::chrono::system_clock::to_time_t(dateTime), Milliseconds};
	}

	std::vector<std::string> GetPayload() const
	{
		if (!IsVerified())
			return {};
		std::vector<std::string> Data;
		Data.push_back(GNSS.ToString() + GetID());
		Data.push_back(Time.ToString());
		Data.push_back(Day.ToString());
		Data.push_back(Month.ToString());
		Data.push_back(Year.ToString());
		Data.push_back(LocalZoneHours.ToString());
		Data.push_back(LocalZoneMinutes.ToString());
		return Data;
	}
};
///////////////////////////////////////////////////////////////////////////////////////////////////
struct tContentTXT : public type::tTypeVerified
{
	using tMsgQty = type::tUIntFixedNoNull<2>;			// 00	Total number of sentences, 01 to 99
	using tMsgNum = type::tUIntFixedNoNull<2>;			// 00	Sentence number, 01 to 99
	using tMsgID = type::tUIntFixedNoNull<2>;			// 00	Text identifier
	
	//enum class tID : std::uint8_t
	//{
	//	ERROR,
	//	WARNING,
	//	NOTICE,
	//	USER = 0x07,
	//};

	type::tGNSS GNSS;
	tMsgQty MsgQty;
	tMsgNum MsgNum;
	tMsgID MsgID;
	std::string Msg;

	tContentTXT() = default;
	explicit tContentTXT(const std::vector<std::string>& val)
	{
		if (val.size() != 5 || !val[0].ends_with(GetID()))
		{
			SetVerified(false);
			return;
		}
		GNSS = type::tGNSS(val[0]);
		MsgQty = tMsgQty(val[1]);
		MsgNum = tMsgNum(val[2]);
		MsgID = tMsgID(val[3]);
		Msg = val[4];
	}

	static const char* GetID() { return "TXT"; }

	bool IsVerified() const { return type::tTypeVerified::IsVerified() && type::IsVerified(GNSS, MsgQty, MsgNum, MsgID); }

	std::vector<std::string> GetPayload() const
	{
		if (!IsVerified())
			return {};
		std::vector<std::string> Data;
		Data.push_back(GNSS.ToString() + GetID());
		Data.push_back(MsgQty.ToString());
		Data.push_back(MsgNum.ToString());
		Data.push_back(MsgID.ToString());
		Data.push_back(Msg);
		return Data;
	}
};
///////////////////////////////////////////////////////////////////////////////////////////////////
}
///////////////////////////////////////////////////////////////////////////////////////////////////
template<typename T, typename TArg>
std::optional<T> Parse(const TArg& value)
{
	T Pack = T(value);
	if (!Pack.IsVerified())
		return {};
	return Pack;
}
///////////////////////////////////////////////////////////////////////////////////////////////////

namespace mtk_eb500 // MT3329	AXN_1.30
{
	// Not valid
	// $GPGGA,000000.000,0000.0000,N,00000.0000,E,0,0,,1.0,M,10.0,M,,*??
	// $GPRMC,000000.000,V,0000.0000,N,00000.0000,E,0.00,0.00,000000,,,N*??
	//
	// Valid (DIFF)
	// $GPGGA,000000.000,0000.0000,N,00000.0000,E,0,0,1.23,123.4,M,12.3,M,0000,0000*??
	// $GPRMC,000000.000,A,0000.0000,N,00000.0000,E,123.00,123.00,000000,,,D*??
	//
	// $GPGSV,1,1,00*79
	// $GPGSV,4,1,13,01,01,001,,02,02,002,22,03,33,003,33,04,04,004,*??

	using tTime = type::tTimeNoNull<3>;										// 000000.000
	using tDate = type::tDateNoNull;										// 000000
	using tLatitude = type::tLatitudeNoNull<4>;								// 0000.0000,?
	using tLongitude = type::tLongitudeNoNull<4>;							// 00000.0000,?
	using tSatQty = type::tUIntNoNull<2>;									// 0 - 99
	using tHDOP = type::tUFloatPrecisionFixed<2, 2>;						// ?.00
	using tAltitude = type::tFloatPrecisionFixedUnitNoNull<5, 1>;			// ?.0,M			[?] tFloatPrecisionFixed maybe NoNull too
	using tGeoidSeparation = type::tFloatPrecisionFixedUnitNoNull<4, 1>;	// ?.0,M			[?] tFloatPrecisionFixed maybe NoNull too
	using tDiffAge = type::tUFloatPrecisionFixed<3, 1>;						// 0.0 - 999.9				[?]
	using tDiffStation = type::tUIntFixed<4>;								// 0000 - 9999
	using tElevation = type::tUIntFixedNoNull<2>;							// 00		Degree (Maximum 90)
	using tAzimuth = type::tUIntFixedNoNull<3>;								// 000		Degree (Range 0 to 359)
	using tSNR = type::tUIntFixed<2>;										// 00		SNR (C/No) 00-99 dB-Hz, null when not tracking
	using tSpeed = type::tUFloatPrecisionFixedNoNull<4, 2>;					// 0.00 - 9999.99
	using tCourse = type::tUFloatPrecisionFixedNoNull<3, 2>;				// 0.00 - 999.99
	using tMode = type::tModeNoNull;										// A

	using tContentGGA = base::tContentGGA<tTime, tLatitude, tLongitude, tSatQty, tHDOP, tAltitude, tGeoidSeparation, tDiffAge, tDiffStation>;
	using tContentGSV = base::tContentGSV<tElevation, tAzimuth, tSNR>;
	using tContentRMC = base::tContentRMC13<tTime, tLatitude, tLongitude, tSpeed, tCourse, tDate, tMode>;
}

namespace mtk_eb800a // MT3339	AXN_3.8
{
	//$GNGLL,,,,,000106.799,V,N*64
	//$GNRMC,210805.445,V,,,,,-0.01,260.46,081126,,,N*7E\xd\xa"); - ER: GNRMC 210805.445 V     -0.01 260.46 081126   N (speed over ground is negative) - [such messages are ignored]
	//$GNZDA,000106.799,06,01,1980,,*4F

	using tTime = type::tTimeNoNull<3>;										// 000000.000
	using tDate = type::tDateNoNull;										// 000000
	using tLatitude = type::tLatitude<6>;									// 0000.000000,?
	using tLongitude = type::tLongitude<6>;									// 00000.000000,?
	using tSatQty = type::tUIntNoNull<2>;									// 0 - 99
	using tHDOP = type::tUFloatPrecisionFixed<2, 2>;						// ?.00
	using tAltitude = type::tFloatPrecisionFixedUnitNoNull<5, 3>;			// ?.000,M
	using tGeoidSeparation = type::tFloatPrecisionFixedUnitNoNull<4, 3>;	// ?.000,M
	using tDiffAge = type::tUFloatPrecisionFixed<3, 1>;						// 0.0 - 999.9			[?]
	using tDiffStation = type::tUIntFixed<4>;								// 0000 - 9999
	using tElevation = type::tUIntFixed<2>;									// 00		Degree (Maximum 90)
	using tAzimuth = type::tUIntFixed<3>;									// 000		Degree (Range 0 to 359)
	using tSNR = type::tUIntFixed<2>;										// 00		SNR (C/No) 00-99 dB-Hz, null when not tracking
	using tSpeed = type::tUFloatPrecisionFixedNoNull<4, 2>;					// 0.00 - 9999.99
	using tCourse = type::tUFloatPrecisionFixedNoNull<3, 2>;				// 0.00 - 999.99
	using tMode = type::tModeNoNull;										// A
	using tDay = type::tUIntFixedNoNull<2>;									// 00
	using tMonth = type::tUIntFixedNoNull<2>;								// 00
	using tYear = type::tUIntFixedNoNull<4>;								// 1980
	using tLocalZoneHours = type::tIntFixed<2>;								// 00 to �13 hrs
	using tLocalZoneMinutes = type::tUIntFixed<2>;							// 00 to +59

	using tContentGGA = base::tContentGGA<tTime, tLatitude, tLongitude, tSatQty, tHDOP, tAltitude, tGeoidSeparation, tDiffAge, tDiffStation>;
	using tContentGLL = base::tContentGLL8<tLatitude, tLongitude, tTime, tMode>;
	using tContentGSA = base::tContentGSA<tHDOP>;
	using tContentGSV = base::tContentGSV<tElevation, tAzimuth, tSNR>;
	using tContentRMC = base::tContentRMC13<tTime, tLatitude, tLongitude, tSpeed, tCourse, tDate, tMode>;
	using tContentVTG = base::tContentVTG10<tCourse, tSpeed, tMode>;
	using tContentZDA = base::tContentZDA<tTime, tDay, tMonth, tYear, tLocalZoneHours, tLocalZoneMinutes>;
}

namespace mtk_sc872a // MT3333 AXN_3.84
{
	// $GNGGA,235949.799,,,,,0,0,,,M,,M,,*51
	// $GPGSV,1,1,04,01,,,44,02,,,30,03,,,45,17,,,38*72
	// $GLGSV,1,1,00*65
	// $GNRMC,235949.799,V,,,,,0.00,0.00,050180,,,N*58
	// $GNGGA,235950.277,,,,,0,0,,,M,,M,,*5C
	// $GPGSV,1,1,04,01,,,44,02,,,31,03,,,45,04,,,04*??
	// $GLGSV,1,1,00*65

	// $GNRMC,225721.000,A,1234.567890,N,01234.567890,E,0.80,337.72,120126,,,A*??
	// $GNGGA,225722.000,1234.567890,N,01234.567890,E,1,4,1.23,123.456,M,12.456,M,,*??
	// $GPGSV,2,1,06,01,01,001,01,02,02,002,02,03,03,003,,04,,,04*??
	// $GPGSV,2,2,06,05,,,05,06,,,06*??
	// $GLGSV,2,1,05,65,65,065,65,66,66,066,66,67,67,067,,68,68,068,68*??
	// $GLGSV,2,2,05,69,69,069,69*??

	//$GNRMC,000015.799,V,,,,,0.00,0.00,060180,,,N*5F
	//$GNVTG,0.00,T,,M,0.00,N,0.00,K,N*2C
	//$PTWS,JAM,SIGNAL,VAL,INDEX,9,FREQ,1575.135010*66
	//$PTWS,JAM,SIGNAL,VAL,INDEX,10,FREQ,1575.264771*59
	//$GNGGA,000016.799,,,,,0,0,,,M,,M,,*56
	//$GPGSA,A,1,,,,,,,,,,,,,,,*1E
	//$GLGSA,A,1,,,,,,,,,,,,,,,*02
	//$GPGSV,1,1,00*79
	//$GLGSV,1,1,00*65
	//$GNRMC,000016.799,V,,,,,0.00,0.00,060180,,,N*5C
	//$PTWS,JAM,SIGNAL,VAL,INDEX,8,FREQ,1575.198853*6F
	//$PTWS,JAM,SIGNAL,VAL,INDEX,9,FREQ,1575.133911*68
	//$PTWS,JAM,SIGNAL,VAL,INDEX,10,FREQ,1575.264771*59
	//$GNGGA,000017.799,,,,,0,0,,,M,,M,,*57
	//$GPGSA,A,1,,,,,,,,,,,,,,,*1E
	//$GLGSA,A,1,,,,,,,,,,,,,,,*02

	//$GNVTG,0.00,T,,M,0.00,N,0.00,K,N*2C
	//$GNVTG,87.26,T,,M,2.16,N,4.01,K,A*18

	using tTime = type::tTimeNoNull<3>;										// 000000.000
	using tDate = type::tDateNoNull;										// 000000
	using tLatitude = type::tLatitude<4>;									// 0000.0000,?
	using tLongitude = type::tLongitude<4>;									// 00000.0000,?
	using tSatQty = type::tUIntNoNull<2>;									// 0 - 99
	using tHDOP = type::tUFloatPrecisionFixed<2, 2>;						// ?.00
	using tAltitude = type::tFloatPrecisionFixedUnitNoNull<5, 1>;			// ?.0,M
	using tGeoidSeparation = type::tFloatPrecisionFixedUnitNoNull<4, 1>;	// ?.0,M
	using tDiffAge = type::tUFloatPrecisionFixed<3, 1>;						// 0.0 - 999.9			[?]
	using tDiffStation = type::tUIntFixed<4>;								// 0000 - 9999
	using tElevation = type::tUIntFixed<2>;									// 00		Degree (Maximum 90)
	using tAzimuth = type::tUIntFixed<3>;									// 000		Degree (Range 0 to 359)
	using tSNR = type::tUIntFixed<2>;										// 00		SNR (C/No) 00-99 dB-Hz, null when not tracking
	using tSpeed = type::tUFloatPrecisionFixedNoNull<4, 2>;					// 0.00 - 9999.99
	using tCourse = type::tUFloatPrecisionFixedNoNull<3, 2>;				// 0.00 - 999.99
	using tMode = type::tModeNoNull;										// A
	using tDay = type::tUIntFixedNoNull<2>;									// 00
	using tMonth = type::tUIntFixedNoNull<2>;								// 00
	using tYear = type::tUIntFixedNoNull<4>;								// 1980
	using tLocalZoneHours = type::tIntFixed<2>;								// 00 to �13 hrs
	using tLocalZoneMinutes = type::tUIntFixed<2>;							// 00 to +59

	using tContentGGA = base::tContentGGA<tTime, tLatitude, tLongitude, tSatQty, tHDOP, tAltitude, tGeoidSeparation, tDiffAge, tDiffStation>;
	using tContentGLL = base::tContentGLL8<tLatitude, tLongitude, tTime, tMode>;
	using tContentGSA = base::tContentGSA<tHDOP>;
	using tContentGSV = base::tContentGSV<tElevation, tAzimuth, tSNR>;
	using tContentRMC = base::tContentRMC13<tTime, tLatitude, tLongitude, tSpeed, tCourse, tDate, tMode>;
	using tContentVTG = base::tContentVTG10<tCourse, tSpeed, tMode>;
	using tContentZDA = base::tContentZDA<tTime, tDay, tMonth, tYear, tLocalZoneHours, tLocalZoneMinutes>;
}

namespace sirf_gsu7x
{
	using tTime = type::tTimeNoNull<3>;									// 000000.000
	using tDate = type::tDateNoNull;									// 000000
	using tLatitude = type::tLatitudeNoNull<4>;							// 0000.0000,?
	using tLongitude = type::tLongitudeNoNull<4>;						// 00000.0000,?
	using tSatQty = type::tUIntFixedNoNull<2>;							// 00
	using tHDOP = type::tUFloatFixedNoNull<2, 1>;						// 00.0
	using tAltitude = type::tFloatFixedStrictNoNullUnitNoNull<5, 1>;	// 00000.0,M		-0014.2,M
	using tGeoidSeparation = type::tFloatFixedNoNullUnitNoNull<4, 1>;	// 0000.0,M			-014.2,M
	using tDiffAge = type::tUFloatFixedNoNull<3, 1>;					// 000.0
	using tDiffStation = type::tUIntFixedNoNull<4>;						// 0000
	using tElevation = type::tIntFixedNoNull<2>;						// 00, -1, -12	Degree (Maximum 90) (can be negative)
	using tAzimuth = type::tUIntFixedNoNull<3>;							// 000			Degree (Range 0 to 359)
	using tSNR = type::tUIntFixed<2>;									// 00			SNR (C/No) 00-99 dB-Hz, null when not tracking
	using tSpeed = type::tUFloatFixedNoNull<4, 2>;						// 9999.99
	using tCourse = type::tUFloatFixedNoNull<3, 2>;						// 999.99
	using tDay = type::tUIntFixedNoNull<2>;								// 00
	using tMonth = type::tUIntFixedNoNull<2>;							// 00
	using tYear = type::tUIntFixedNoNull<4>;							// 1980
	using tLocalZoneHours = type::tIntFixed<2>;							// 00 to �13 hrs	(not supported)
	using tLocalZoneMinutes = type::tUIntFixed<2>;						// 00 to +59		(not supported)
	
	using tContentGGA = base::tContentGGA<tTime, tLatitude, tLongitude, tSatQty, tHDOP, tAltitude, tGeoidSeparation, tDiffAge, tDiffStation>;
	using tContentGLL = base::tContentGLL7<tLatitude, tLongitude, tTime>;
	using tContentGSA = base::tContentGSA<tHDOP>;
	using tContentGSV = base::tContentGSV<tElevation, tAzimuth, tSNR>;
	using tContentRMC = base::tContentRMC12<tTime, tLatitude, tLongitude, tSpeed, tCourse, tDate>;
	using tContentVTG = base::tContentVTG9<tCourse, tSpeed>;
	using tContentZDA = base::tContentZDA<tTime, tDay, tMonth, tYear, tLocalZoneHours, tLocalZoneMinutes>;
}

namespace sirf_lr9548s
{
	using tTime = type::tTimeNoNull<3>;									// 000000.000
	using tDate = type::tDateNoNull;									// 000000
	using tLatitude = type::tLatitudeNoNull<4>;							// 0000.0000,?
	using tLongitude = type::tLongitudeNoNull<4>;						// 00000.0000,?
	using tSatQty = type::tUIntFixedNoNull<2>;							// 00
	using tHDOP = type::tFloatPrecisionFixedNoNull<2, 1>;				// ?.0
	using tAltitude = type::tFloatPrecisionFixedUnitNoNull<5, 1>;		// ?.0,M		-14.2,M
	using tGeoidSeparation = type::tFloatPrecisionFixedUnitNoNull<4, 1>;// ?.0,M
	using tDiffAge = type::tFloatPrecisionFixedNoNull<3, 1>;			// ?.0
	using tDiffStation = type::tUIntFixedNoNull<4>;						// 0000
	using tElevation = type::tIntFixedNoNull<2>;						// 00, -1, -12	Degree (Maximum 90) (can be negative)
	using tAzimuth = type::tUIntFixedNoNull<3>;							// 000			Degree (Range 0 to 359)
	using tSNR = type::tUIntFixed<2>;									// 00			SNR (C/No) 00-99 dB-Hz, null when not tracking
	using tSpeed = type::tUFloatNoNull<4, 2>;							// ?.?
	using tCourse = type::tUFloatPrecisionFixedNoNull<3, 2>;			// ?.00
	using tMode = type::tModeNoNull;									// A

	using tContentGGA = base::tContentGGA<tTime, tLatitude, tLongitude, tSatQty, tHDOP, tAltitude, tGeoidSeparation, tDiffAge, tDiffStation>;
	using tContentGLL = base::tContentGLL7<tLatitude, tLongitude, tTime>;
	using tContentGSA = base::tContentGSA<tHDOP>;
	using tContentGSV = base::tContentGSV<tElevation, tAzimuth, tSNR>;
	using tContentRMC = base::tContentRMC13<tTime, tLatitude, tLongitude, tSpeed, tCourse, tDate, tMode>;
	using tContentVTG = base::tContentVTG10<tCourse, tSpeed, tMode>;
}

namespace ublox_tim4h
{
	using tTime = type::tTime<2>;										// 000000.00
	using tDate = type::tDate;											// 000000
	using tLatitude = type::tLatitude<5>;								// 0000.00000,?
	using tLongitude = type::tLongitude<5>;								// 00000.00000,?
	using tSatQty = type::tUIntFixedNoNull<2>;							// 00
	using tHDOP = type::tUFloatPrecisionFixed<2, 2>;					// ?.00
	using tAltitude = type::tFloatPrecisionFixedUnit<5, 1>;				// ?.0,M		-14.2,M
	using tGeoidSeparation = type::tFloatPrecisionFixedUnit<4, 1>;		// ?.0,M
	using tDiffAge = type::tFloatPrecisionFixed<3, 1>;					// ?.0
	using tDiffStation = type::tUIntFixed<4>;							// 0000
	using tElevation = type::tIntFixed<2>;								// 00, -1, -12	Degree (Maximum 90) (can be negative)
	using tAzimuth = type::tUIntFixed<3>;								// 000			Degree (Range 0 to 359)
	using tSNR = type::tUIntFixed<2>;									// 00			SNR (C/No) 00-99 dB-Hz, null when not tracking
	using tSpeed = type::tUFloatPrecisionFixed<4, 3>;					// ?.000
	using tCourse = type::tUFloatPrecisionFixed<3, 2>;					// ?.00
	using tMode = type::tModeNoNull;									// A
	using tDay = type::tUIntFixed<2>;									// 00
	using tMonth = type::tUIntFixed<2>;									// 00
	using tYear = type::tUIntFixed<4>;									// 1980
	using tLocalZoneHours = type::tIntFixed<2>;							// 00 to �13 hrs	(not supported)
	using tLocalZoneMinutes = type::tUIntFixed<2>;						// 00 to +59		(not supported)

	using tContentGGA = base::tContentGGA<tTime, tLatitude, tLongitude, tSatQty, tHDOP, tAltitude, tGeoidSeparation, tDiffAge, tDiffStation>;
	using tContentGLL = base::tContentGLL8<tLatitude, tLongitude, tTime, tMode>;
	using tContentGSA = base::tContentGSA<tHDOP>;
	using tContentGSV = base::tContentGSV<tElevation, tAzimuth, tSNR>;
	using tContentRMC = base::tContentRMC13<tTime, tLatitude, tLongitude, tSpeed, tCourse, tDate, tMode>;
	using tContentVTG = base::tContentVTG10<tCourse, tSpeed, tMode, false>; // Statements in fixed fields can disappear in empty messages. This is not the most useful message.
	using tContentZDA = base::tContentZDA<tTime, tDay, tMonth, tYear, tLocalZoneHours, tLocalZoneMinutes>;
	using tContentTXT = base::tContentTXT;
}
///////////////////////////////////////////////////////////////////////////////////////////////////
}
}
}
