#pragma once

#include "state_receive.h"

namespace dev
{
namespace state
{

template <typename TPolicy>
class tContentSetUBlox : public tContentSet<TPolicy>
{
	// Linear state machine: 0=u-blox, 1=ANTARIS, 2=EXT, 3=INT, 4=LIC, 5=QDS
	int m_ResetSequence = 0;

protected:
	tContentType HandleContentP(const typename TPolicy::tContentP& a_content) override
	{
		if constexpr (!std::is_same_v<typename TPolicy::tContentP, tContentNotSupported>)
		{
			if (a_content.Value.size() < 3 || !a_content.Value[1].starts_with("TXT"))
				return tContentType::None;

			if constexpr (TPolicy::ReceiverModel == tReceiverModel::SiRF_GSU_7x)
			{
				static constexpr const char* Expected[] = { "u-blox", "ANTARIS", "EXT", "INT", "LIC", "QDS" };
				static constexpr int ExpectedQty = sizeof(Expected) / sizeof(Expected[0]);
				if (IsRestartDetected(Expected, ExpectedQty, a_content.Value[2]))
					return tContentType::Restart;
			}
			else if constexpr (TPolicy::ReceiverModel == tReceiverModel::SiRF_LR9548S)
			{
				static constexpr const char* Expected[] = { "Version", "TOW:", "WK:", "POS:", "CLK:", "CHNL:" };
				static constexpr int ExpectedQty = sizeof(Expected) / sizeof(Expected[0]);
				if (IsRestartDetected(Expected, ExpectedQty, a_content.Value[2]))
					return tContentType::Restart;
			}
			else
			{
#ifdef GNSS_TEST
				std::cout << a_content.Value.size() << '\n';
#endif // GNSS_TEST
			}
		}

		return tContentType::None;
	}

private:
	bool IsRestartDetected(const char* const* expected, int expectedQty, const std::string& value)
	{
		if (m_ResetSequence >= 0 && m_ResetSequence < expectedQty && value.starts_with(expected[m_ResetSequence]))
		{
			++m_ResetSequence;
			if (m_ResetSequence == expectedQty)
				return true;
		}
		else
		{
			m_ResetSequence = value.starts_with(expected[0]) ? 1 : 0;
		}
		return false;
	}
};

}
}
