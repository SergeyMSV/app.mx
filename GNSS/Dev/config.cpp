#include "config.h"

#include <utilsPath.h>

#include <boost/property_tree/json_parser.hpp>

namespace dev
{

tConfig::tConfig(const std::filesystem::path& a_path)
{
	const std::string appName = utils::path::GetAppNameMain(a_path);
	const std::string mxConfPath = utils::path::GetPathConfigExc("mx").string();

	boost::property_tree::ptree mxPTree;
	try
	{
		boost::property_tree::json_parser::read_json(mxConfPath, mxPTree);
	}
	catch (const boost::property_tree::file_parser_error& e)
	{
		throw std::runtime_error(std::string("Config parse error: ") + e.what());
	}
	catch (const std::exception& e)
	{
		throw std::runtime_error(std::string("Config error: ") + e.what());
	}

	m_Platform = share::config::tPlatform(mxPTree);
	m_UART = share::config::port::tUART_Config("port.uart_" + appName, m_Platform.ID, mxPTree);

	m_OutFile = share::config::tOutFile("out", mxPTree, appName);
	m_Log = share::config::tOutFileCap("log", mxPTree, appName);
}

}
