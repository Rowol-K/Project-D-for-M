#include "pch.h"
#include "NetAddress.h"

NetAddress::NetAddress(SOCKADDR_IN sockAddr) : _sockAddr(sockAddr) {}


NetAddress::NetAddress(wstring ip, uint16 port)
{
	::memset(&_sockAddr, 0, sizeof(_sockAddr));
	_sockAddr.sin_family = AF_INET;
	_sockAddr.sin_addr = Ip2Address(ip);
	_sockAddr.sin_port = ::htons(port);
}


wstring NetAddress::GetIpAddress()
{
	WCHAR buffer[100];
	::InetNtopW(AF_INET, &_sockAddr.sin_addr, buffer, sizeof(buffer) / sizeof(WCHAR)); // len32 대신 sizeof 사용
	return wstring(buffer);
}


uint16 NetAddress::GetPort() { return ::ntohs(_sockAddr.sin_port); }


IN_ADDR NetAddress::Ip2Address(const wstring& ip)
{
	IN_ADDR address;
	::InetPtonW(AF_INET, ip.c_str(), &address);
	return address;
}