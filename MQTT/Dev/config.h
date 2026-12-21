#pragma once

#include <devConfig.h>

#include <shareConfig.h>

#include <filesystem>

namespace dev
{

class tConfig
{
	share::config::tPlatform m_Platform;
	share::config::tUID m_UID;
	share::config::tFamily m_Family;
	share::config::tOutFile m_OutFile;
	share::config::tOutFileCap m_Log;

public:
	explicit tConfig(const std::filesystem::path& a_path);

	share::config::tUID GetUID() const { return m_UID; }
	share::config::tFamily GetFamily() const { return m_Family; }
	share::config::tOutFile GetOutFile() const { return m_OutFile; }
	share::config::tOutFileCap GetLog() const { return m_Log; }
};

}
