#pragma once

#include "state_receive.h"

namespace dev
{
namespace state
{

template <typename TPolicy>
class tContentSetMTK : public tContentSet<TPolicy>
{
	int m_ResetSequence = 0;

protected:
	tContentType HandleContentP(const typename TPolicy::tContentP& a_content) override
	{
		if constexpr (!std::is_same_v<typename TPolicy::tContentP, tContentNotSupported>)
		{
			if (a_content.Value.size() != 3)
				return tContentType::None;

			const bool IsStart = a_content.Value[1] == "011" && a_content.Value[2] == "MTKGPS";
			bool Match = false;
			switch (m_ResetSequence)
			{
			case 0:
			case 2: Match = IsStart; break;
			case 1: Match = a_content.Value[1] == "010" && a_content.Value[2] == "001"; break;
			case 3: Match = a_content.Value[1] == "010" && a_content.Value[2] == "002"; break;
			}
			if (Match)
				++m_ResetSequence;
			else
				m_ResetSequence = IsStart ? 1 : 0;

			if (m_ResetSequence == 4)
				return tContentType::Restart;
		}
		return tContentType::None;
	}
};

}
}
