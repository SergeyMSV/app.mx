#pragma once

#include "shareConfig.h"

#include <string>

namespace share
{

void RemoveFilesOutdated(const share::config::tOutFile& conf);

bool SaveOutFile(const share::config::tOutFile& a_conf, const std::string& a_data);

}
