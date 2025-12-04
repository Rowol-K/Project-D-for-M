#pragma once
#include "IocpCore.h"
#include "IocpEvent.h"
#include "NetAddress.h"

class Session : public IocpObject
{
public:
	Session();
	virtual ~Session();

public:
	// [접속 처리] - 클라이언트를 위한 방 (객실)
	void SetSocket(SOCKET socket) { _socket = socket; }
	void SetNetAddress(NetAddress address) { _netAddress = address; }

	// 연결 상태 관리
	void ProcessConnect();
	void Disconnect(const wstring& cause);

	// 패킷 송수신 (비동기)
	void RegisterRecv();

public:
	// IocpObject 인터페이스
	virtual void Dispatch(class IocpEvent* iocpEvent, int32 numOfBytes = 0) override;
	virtual HANDLE GetHandle() override;

public:
	// 이벤트 처리
	virtual void OnConnected();
	virtual void OnDisconnected();
	virtual void OnRecv(int32 numOfBytes);
	virtual void OnSend(int32 numOfBytes);

private:
	SOCKET _socket = INVALID_SOCKET;
	NetAddress _netAddress = { };

	// 수신함
	IocpEvent _recvEvent;
};