#include "dataset_gnss.h"

#include <iomanip>
#include <sstream>

namespace dev
{

std::string tDataSetGNSS::ToString() const
{
	std::stringstream SStr;
	SStr << "DT: " << ToString(DateTime.value_or({})) << ", Lat: " << Latitude.value_or(0) << ", Lon: " << Longitude.value_or(0) << ", Spd: " << Speed.value_or(0) << ", Crs: " << Course.value_or(0);
	SStr << '\n' << ToJSON(); // [TEST]
	return SStr.str();
}

std::string tDataSetGNSS::ToJSON() const
{
	std::stringstream SStr;
	SStr.setf(std::ios::fixed);
	SStr.fill('0');
	SStr << "{\n";
	SStr << " \"utc\": \"" << ToString(DateTime.value_or({})) << "\"";
	//SStr << ",\n \"utc_raw\": \"" << ToStringOutdated(DateTime.value_or({})) << "\",\n";
	SStr << ",\n \"valid\": \"" << (Valid ? 'A' : 'V') << "\"";
	if (!Mode.empty())
		SStr << ",\n \"mode\": \"" << Mode << "\""; // mode_indicator
	if (Latitude.has_value() && Longitude.has_value())
	{
		SStr.precision(6);
		SStr << ",\n \"lat\": " << *Latitude;
		SStr << ",\n \"lon\": " << *Longitude;
	}
	if (Altitude.has_value())
	{
		SStr.precision(3);
		SStr << ",\n \"msl\": " << *Altitude;
	}
	SStr.precision(2);
	if (Speed.has_value())
		SStr << ",\n \"spd\": " << *Speed;
	if (Course.has_value())
		SStr << ",\n \"crs\": " << *Course;
	SStr.precision(1);
	if (GnHDOP.has_value())
		SStr << ",\n \"hdop\": " << *GnHDOP;
	if (GpHDOP.has_value())
		SStr << ",\n \"gps_hdop\": " << *GpHDOP;
	if (GlHDOP.has_value())
		SStr << ",\n \"glo_hdop\": " << *GlHDOP;

	SStr << ",\n \"sats\": [";
	if (!Satellites.empty())
	{
		SStr << "\n";
		for (std::size_t i = 0; i < Satellites.size(); ++i)
		{
			SStr << "{";
			SStr << " \"id\": " << static_cast<int>(Satellites[i].ID) << ",";
			SStr << " \"elv\": " << static_cast<int>(Satellites[i].Elevation) << ",";
			SStr << " \"azm\": " << static_cast<int>(Satellites[i].Azimuth) << ",";
			SStr << " \"snr\": " << static_cast<int>(Satellites[i].SNR);
			SStr << " }";
			if (i < Satellites.size() - 1)
				SStr << ",";
			SStr << "\n";
		}
	}
	SStr << " ]";

	/*SStr << ",\n \"jamming\": [\n";
	SStr.precision(6); // for jamming frequency
	std::size_t counter = 0;
	for (const auto& i : Jamming)
	{
		SStr << "  {\n";
		SStr << "   \"index\": " << i.first << ",\n";
		SStr << "   \"frequency\": " << i.second << "\n";
		SStr << "  }";
		if (++counter < Jamming.size())
		{
			SStr << ",";
		}
		SStr << "\n";
	}
	SStr << " ]";*/
	if (!ReceiverModel.empty())
		SStr << ",\n \"model\": \"" << ReceiverModel << "\"";
	if (ReceiverUptime.count() > 0)
		SStr << ",\n \"uptime\": \"" << ToString(ReceiverUptime) << "\"";
	SStr << "\n}";
	return SStr.str();
}

std::string tDataSetGNSS::ToString(tDateTime time) const
{
	std::stringstream SStr;
	SStr << ToString(time.Seconds) << ".";
	SStr << std::setw(3) << std::setfill('0') << std::to_string(time.Milliseconds);
	return SStr.str();
}

std::string tDataSetGNSS::ToString(std::time_t time) const
{
	char TempStr[30];
	if (std::strftime(TempStr, sizeof(TempStr), "%F %T", std::gmtime(&time)))
		return TempStr;
	return {};
}

std::string tDataSetGNSS::ToString(std::chrono::seconds uptime) const
{
	std::uint64_t total = uptime.count();

	int days = static_cast<int>(total / 86400);
	int hours = static_cast<int>((total % 86400) / 3600);
	int minutes = static_cast<int>((total % 3600) / 60);
	int seconds = static_cast<int>(total % 60);

	return std::format("{}d {:02}:{:02}:{:02}", days, hours, minutes, seconds);
}

}
