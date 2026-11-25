#pragma once
#include <devConfig.h>

#ifdef MXTWR_CLIENT

#include <atomic>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "sharePort.h"
#include <boost/asio.hpp>
namespace asio_ip = boost::asio::ip;

namespace share
{
namespace port
{

class tUART_JSON : public tTWRClient
{
	std::thread m_ThreadReceive;
	std::atomic<bool> m_ThreadReceiveExit = false;

	std::uint32_t m_BaudRate; // [TBD] it is to be on the other side. THAT'S NOT CORRECT.

public:
	tUART_JSON(boost::asio::io_context& ioc, const std::string& id, std::uint32_t baudRate)
		:tTWRClient(ioc), m_BaudRate(baudRate)
	{
		TransactionJSON_UART_Open(MXTWR_EP_UART);

		// [TBD] set baudrate

		m_ThreadReceive = std::thread([this]() { Receiving(); });
	}

	tUART_JSON(const tUART_JSON&) = delete;
	~tUART_JSON()
	{
		m_ThreadReceiveExit = true;
		m_ThreadReceive.join();
		TransactionJSON_UART_Close(MXTWR_EP_UART);
	}

	bool Send(const std::vector<std::uint8_t>& data)
	{
		if (data.empty())
			return false;
		TransactionJSON_UART_Send(MXTWR_EP_UART, data);
		return true;
	}

	bool Send(const std::string& data)
	{
		if (data.empty())
			return false;
		TransactionJSON_UART_Send(MXTWR_EP_UART, data);
		return true;
	}

	bool SendBin(const std::vector<std::uint8_t>& data)
	{
		if (data.empty())
			return false;
		TransactionJSON_UART_SendBin(MXTWR_EP_UART, data);
		return true;
	}

	std::uint32_t GetBaudRate() const
	{
		return m_BaudRate;
	}

	void SetBaudRate(std::uint32_t val)
	{
		std::cout << "SetBaudRate is not supported : " << std::to_string(val) << '\n';
	}

protected:
	virtual void OnReceived(const std::vector<std::uint8_t>& data) = 0;

	void Receiving()
	{
		while (!m_ThreadReceiveExit)
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(100)); // [#]
			std::vector<std::uint8_t> Received = TransactionJSON_UART_Receive(MXTWR_EP_UART);
			if (!m_ThreadReceiveExit && !Received.empty())
				OnReceived(Received);
		}
	}
};

}
}

#endif // MXTWR_CLIENT
