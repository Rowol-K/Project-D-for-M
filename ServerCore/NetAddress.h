#pragma once

#include <WinSock2.h>
#include <string>
using std::wstring;

class NetAddress
{
public:
	NetAddress() = default;
	NetAddress(SOCKADDR_IN sockAddr);
	NetAddress(wstring ip, uint16 port);

	SOCKADDR_IN& GetSockAddr() { return _sockAddr; }
	wstring	GetIpAddress();
	uint16	GetPort();

	// 편의를 위한 정적 함수
	static IN_ADDR Ip2Address(const wstring& ip);

private:
	SOCKADDR_IN _sockAddr = {};
};