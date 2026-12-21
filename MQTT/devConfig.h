#pragma once

#ifdef _WIN32
#define MQTT_TEST
#define _WIN32_WINNT 0x0601
#endif // _WIN32

#include <utilsLog.h>
#ifndef MQTT_TEST
using tLog = utils::log::tLogFile;
#else // MQTT_TEST
class tLog : public utils::log::tLogFile
{
public:
	tLog(const std::string& filesPath, std::uint32_t filesQtyMax, const std::string& filenamePrefix, std::uint32_t fileCapacity);
protected:
	void WriteLog(const std::string& a_text) override;
};
#endif // MQTT_TEST
