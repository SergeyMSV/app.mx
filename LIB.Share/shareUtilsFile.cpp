#include "shareUtilsFile.h"

#include <utilsFile.h>
#include <utilsTime.h>

#include <filesystem>
#include <fstream>

namespace share
{

void RemoveFilesOutdated(const share::config::tOutFile& conf)
{
	if (conf.IsWrong())
		return;
	utils::file::RemoveFilesOutdated(conf.Path, conf.Prefix, ".json", conf.QtyMax);
	utils::file::RemoveFilesOutdated(conf.Path, "_" + conf.Prefix, ".tmp", 0); // It removes temp-files.
}

bool SaveOutFile(const share::config::tOutFile& a_conf, const std::string& a_data)
{
	const std::string dtStr = utils::time::tDateTime::Now().ToStringPath();

	const std::filesystem::path path = a_conf.Path;
	const std::string filename = a_conf.Prefix + dtStr + ".json";
	const std::string filenameTemp = "_" + filename + ".tmp";

	std::filesystem::path filepathTemp = path / filenameTemp;
	std::fstream File = std::fstream(filepathTemp, std::ios::out);
	if (!File.good())
		return false;
	File << a_data;
	File.close();

	std::filesystem::path filepath = path / filename;
	std::error_code ec;
	std::filesystem::rename(filepathTemp, filepath, ec);
	share::RemoveFilesOutdated(a_conf);
	return true;
}

}
