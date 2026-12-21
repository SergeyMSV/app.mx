#include "main.h"

#include "dev/connection.h"

#include <iostream>
#include <iterator> // std::size()
#include <future>
#include <thread>

#include <utilsExits.h>
#include <utilsTime.h>

#include <shareLog.h>
#include <shareUtilsFile.h>

#include "dev/config.h"

static int GetPeriod(bool success)
{
	struct tStage
	{
		int period; // seconds
		int count;  // how many times it is to be repeated (-1  means unlimited)
	};

	static constexpr tStage stages[] =
	{
		{    60,  10 }, // 1 min  × 10  = 10 min
		{   600,   6 }, // 10 min ×  6  = 1 hour
		{  3600,  24 }, // 1 hour × 24  = 1 day
		{ 86400,  -1 }, // 1 day — forever (-1 means unlimited)
	};
	constexpr std::size_t stagesQty = std::size(stages);

	static std::size_t stage = 0;
	static int step = 0;

	if (success)
	{
		stage = 0;
		step = 0;
		return stages[stage].period;
	}

	if (stage == stagesQty - 1)
		return stages[stage].period;

	if (step >= stages[stage].count)
	{
		++stage;
		step = 0;
	}
	else if (stages[stage].count > 0)
	{
		++step;
	}
	return stages[stage].period;
}

static void SaveOut(const share::config::tOutFile& a_confOut, bool a_isOK, const utils::time::tDateTime& a_lastTrans)
{
	std::string json = "{";
	json += "\"status\":\"";
	json += a_isOK ? "ok" : "er";
	json += "\",\"time\":\"" + a_lastTrans.ToString();
	json += "\"}\n";
#ifdef MQTT_TEST
	std::cout << json;
#else // MQTT_TEST
	share::SaveOutFile(a_confOut, json);
#endif // MQTT_TEST
}

void mx_main(const dev::tConfig& a_config)
{
	const share::config::tOutFileCap logConfig = a_config.GetLog();
	tLog log(logConfig.Path, logConfig.QtyMax, logConfig.Prefix, logConfig.Capacity);
	log.WriteLine("Start");

	utils::time::tDateTime lastTransaction;
	int period = GetPeriod(true);

	std::shared_ptr<dev::tConfig> config = std::make_shared<dev::tConfig>(a_config);
	while (true)
	{
		try
		{
			share::tMeasureDuration Measure("Sending measurements...");

			const std::string SensorData = utils::time::tDateTime::Now().ToString();

			try
			{
				std::future<void> TaskConnectionFuture = std::async(std::launch::async, dev::TaskConnectionHandler, "test.mosquitto.org", "1883", config);
				//std::future<void> TaskConnectionFuture = std::async(std::launch::async, TaskConnectionHandler, "test.mosquitto.org", "1883", SensorData);
				//std::future<void> TaskConnectionFuture = std::async(std::launch::deferred, TaskConnectHandler, std::ref(Socket)); // a task is not started by wait_for(..), it'll be deferred forever
				TaskConnectionFuture.get();
				period = GetPeriod(true);
				lastTransaction = utils::time::tDateTime::Now();
				SaveOut(a_config.GetOutFile(), true, lastTransaction);
			}
			catch (std::exception& ex)
			{
				g_Log.Exception(ex.what());
				log.WriteLine(ex.what());
				period = GetPeriod(false);
				SaveOut(a_config.GetOutFile(), false, lastTransaction);
			}
		}
		catch (std::exception& ex)
		{
			g_Log.Exception(ex.what());
			log.WriteLine(ex.what());
			period = GetPeriod(false);
			SaveOut(a_config.GetOutFile(), false, lastTransaction);
		}

		g_Log.TestMessage("NO CONNECTION");

		share::tMeasureDuration Measure("Sleeping...");
		std::this_thread::sleep_for(std::chrono::seconds(period)); // [#] pause - it can be in the settings
	}
}

int main(int argc, char* argv[])
{
	try
	{
		dev::tConfig config = dev::tConfig(argv[0]);
		share::RemoveFilesOutdated(config.GetOutFile());
		mx_main(config);
	}
	catch (std::exception& e)
	{
		std::cerr << e.what() << '\n';
		return utils::exit_code::EX_SOFTWARE;
	}
	return utils::exit_code::EX_OK;
}
