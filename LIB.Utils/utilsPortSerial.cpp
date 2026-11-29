#include "utilsPortSerial.h"

#include <algorithm>
#include <chrono>
#include <thread>

#include <cmath>

#ifdef LIB_UTILS_TEST_LOG
#include "utilsTest.h"
#include <iostream>
#endif // LIB_UTILS_TEST_LOG

namespace utils
{
namespace port
{
namespace serial
{

tPortOneWireSync::tPort::tPort(boost::asio::io_context& ioc, const std::string& id, std::uint32_t baudRate, tCharSize charSize, tStopBits stopBits, tParity parity, tFlowControl flowControl)
	: tPortSerialAsync(ioc, id, baudRate, charSize, stopBits, parity, flowControl)
{
}

tPortOneWireSync::tPort::~tPort()
{
	Close();
}

bool tPortOneWireSync::tPort::WaitReceived(std::size_t qty, std::chrono::microseconds timeout)
{
	std::unique_lock<std::mutex> Lock(m_Mtx);
	return m_Cv.wait_for(Lock, timeout, [this, qty]() { return m_DataRcv.size() >= qty; });
}

std::vector<std::uint8_t> tPortOneWireSync::tPort::GetReceived(std::size_t qty)
{
	std::lock_guard<std::mutex> Lock(m_Mtx);
	const std::size_t Size = std::min(qty, m_DataRcv.size());
	std::vector<std::uint8_t> Data(m_DataRcv.begin(), m_DataRcv.begin() + Size);
	m_DataRcv.erase(m_DataRcv.begin(), m_DataRcv.begin() + Size);
	return Data;
}

void tPortOneWireSync::tPort::ResetReceived()
{
	std::lock_guard<std::mutex> Lock(m_Mtx);
	m_DataRcv.clear();
}

void tPortOneWireSync::tPort::OnReceived(const std::vector<std::uint8_t>& data)
{
	{
		std::lock_guard<std::mutex> Lock(m_Mtx);
		m_DataRcv.insert(m_DataRcv.end(), data.begin(), data.end());
	}
	m_Cv.notify_all();
}

tPortOneWireSync::tGuardBR::tGuardBR(tPort* port, std::uint32_t baudRate) :m_pPort(port)
{
	if (!m_pPort)
		return;
	m_BR = m_pPort->GetBaudRate();
	m_pPort->SetBaudRate(baudRate);
}
tPortOneWireSync::tGuardBR::~tGuardBR()
{
	if (!m_pPort || m_BR == 0)
		return;
	m_pPort->SetBaudRate(m_BR);
}

tPortOneWireSync::tPortOneWireSync(boost::asio::io_context& ioc, const std::string& id, tSpeed speed)
	: m_Port(ioc, id, ToBaudRate(speed), tCharSize(8), tStopBits::one, tParity::none, tFlowControl::none)
{}

tPortOneWireSync::tStatus tPortOneWireSync::Reset()
{
	m_Port.ResetReceived();
	tGuardBR BR(&m_Port, 9600);

	m_Port.Send({ 0xF0 }); // Reset pulse: DQ low for 4 bits (LSB first), then released.

	constexpr std::size_t RspSize = 1;
	std::vector<std::uint8_t> Data = GetReceived(RspSize);
	if (Data.size() != RspSize)
		return tStatus::NoRsp;
	if (Data[0] == 0x00)
		return tStatus::ShortCircuit;
	if (Data[0] == 0xF0)
		return tStatus::Presence; // Echo unchanged - no presence pulse.
	return tStatus::Success;
}

std::vector<std::uint8_t> tPortOneWireSync::Transaction(std::vector<std::uint8_t> tx, std::size_t rxSize)
{
	if (tx.empty())
		return {};
	const std::size_t TxSize = tx.size();
	tx.resize(TxSize + rxSize, 0xFF);
	std::vector<std::uint8_t> Rx = OW_Transaction(tx);
	if (Rx.size() != tx.size())
		return {};
#ifdef LIB_UTILS_TEST_LOG
	std::cout << '\n'
		<< "Transaction TX: " << utils::test::ToStringHEX(tx, true) << '\n'
		<< " <>         RX: " << utils::test::ToStringHEX(Rx, true) << '\n';
#endif // LIB_UTILS_TEST_LOG
	Rx.erase(Rx.begin(), Rx.begin() + TxSize);
	return Rx;
}

bool tPortOneWireSync::SendBit(bool tx)
{
	m_Port.ResetReceived();
	const std::vector<std::uint8_t> DataSend(1, tx ? 0xFF : 0x00);
	m_Port.Send(DataSend);
	std::vector<std::uint8_t> Rx = GetReceived(DataSend.size());
#ifdef LIB_UTILS_TEST_LOG
	std::cout << '\n'
		<< "SendBit     TX: " << utils::test::ToStringHEX(DataSend, true) << '\n'
		<< " <>         RX: " << utils::test::ToStringHEX(Rx, true) << '\n';
#endif // LIB_UTILS_TEST_LOG
	if (Rx.size() != DataSend.size())
		return false;
	return tx || Rx[0] == 0x00; // For bit 1 only the echo presence is checked (a device may pull DQ low in the slot).
}

std::vector<bool> tPortOneWireSync::ReceiveBits(std::size_t rxSize)
{
	m_Port.ResetReceived();
	std::vector<std::uint8_t> DataSend(rxSize, 0xFF);
	m_Port.Send(DataSend);
	std::vector<std::uint8_t> Rx = GetReceived(DataSend.size());
#ifdef LIB_UTILS_TEST_LOG
	std::cout << '\n'
		<< "ReceiveBits TX: " << utils::test::ToStringHEX(DataSend, true) << '\n'
		<< " <>         RX: " << utils::test::ToStringHEX(Rx, true) << '\n';
#endif // LIB_UTILS_TEST_LOG
	std::vector<bool> Res;
	for (std::uint32_t i = 0; i < Rx.size(); ++i)
	{
		Res.push_back(BitToByte(Rx[i]));
	}
	return Res;
}

std::vector<std::uint8_t> tPortOneWireSync::OW_Transaction(const std::vector<std::uint8_t>& tx)
{
	m_Port.ResetReceived();
	const std::vector<std::uint8_t> DataSend = ByteToBit(tx);
	m_Port.Send(DataSend);
	return BitToByte(GetReceived(DataSend.size()));
}

std::vector<std::uint8_t> tPortOneWireSync::GetReceived(std::size_t rxSize)
{
	const std::uint32_t BaudRate = m_Port.GetBaudRate();
	if (BaudRate == 0)
		return {};

	constexpr int increaseMul = 100; // Reset doesn't work without increased timeout.
	constexpr double BitsPerByte = 10.0; // [1 Start Bit] + [8 DataBits] + [1 StopBit]
	const double ByteTime_us = increaseMul * BitsPerByte * 1000000.0 / BaudRate;
	const auto Timeout = std::chrono::microseconds(static_cast<std::int64_t>(std::ceil(ByteTime_us * rxSize))) + std::chrono::milliseconds(20); // + margin for asynchronous reading operation

	m_Port.WaitReceived(rxSize, Timeout);
	return m_Port.GetReceived(rxSize);
}

std::vector<std::uint8_t> tPortOneWireSync::ByteToBit(const std::vector<std::uint8_t>& data)
{
	std::vector<std::uint8_t> DataBits;
	for (auto& k : data)
	{
		for (int i = 0; i < 8; ++i)
		{
			DataBits.push_back((k & (1 << i)) ? 0xFF : 0x00);
		}
	}
	return DataBits;
}

std::vector<std::uint8_t> tPortOneWireSync::BitToByte(const std::vector<std::uint8_t>& data)
{
	std::vector<std::uint8_t> DataBytes;
	std::uint8_t Byte = 0;
	for (std::size_t i = 0; i < data.size(); ++i)
	{
		std::uint8_t bitIdx = i % 8;
		Byte |= BitToByte(data[i]) << bitIdx;

		if (bitIdx == 7)
		{
			DataBytes.push_back(Byte);
			Byte = 0;
		}
	}
	return DataBytes;
}

std::uint32_t tPortOneWireSync::ToBaudRate(tSpeed val)
{
	switch (val)
	{
	case tSpeed::Slow: return 57600;
	case tSpeed::Norm: return 115200;
	case tSpeed::Fast: return 230400;
	}
	return 57600;
}

}
}
}
