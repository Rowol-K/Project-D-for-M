#pragma once
#include "IocpCore.h"
#include "IocpEvent.h"
#include "NetAddress.h"

#include <vector>

class Session;		// 전방선언 - Session 클래스의 존재 각인


// AcceptEvent 클래스 [IocpEvent로부터 상속]
class AcceptEvent : public IocpEvent
{
public:
	AcceptEvent() : IocpEvent(EventType::Accept) { }
	class Session* session = nullptr;
};


// Listener 클래스 [IocpObject로부터 상속]
class Listener : public IocpObject
{
public:
	Listener() = default;
	~Listener();

public:
	// IocpObject의 상속함수 구현
	virtual void Dispatch(class IocpEvent* iocpevent, int32 numOfBytes = 0) override;
	virtual HANDLE GetHandle() override;

public:
	bool StartAccept(class IocpCore* core, NetAddress netAddress, int32 backlog = SOMAXCONN, int32 acceptCount = 100);
	void CloseSocket();

private:
	void RegisterAccept(AcceptEvent* acceptEvent);	// 비동기 Accept 요청 (작업 예약)

protected:
	SOCKET _socket = INVALID_SOCKET;
	std::vector<AcceptEvent*> _acceptEvents;
	NetAddress _targetAddress;

	class IocpCore* _iocpCore = nullptr;
};