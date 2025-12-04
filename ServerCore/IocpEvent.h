#pragma once

class IocpObject; // 전방 선언 (순환 참조 방지)

enum class EventType : uint8
{
	Connect,
	Disconnect,
	Accept,
	Recv,
	Send
};


class IocpEvent :public OVERLAPPED
{
public:
	IocpEvent(EventType type);
	
	void Init();	// 재사용을 위한 초기화 함수

	EventType	eventType;	// 이벤트 종류
	IocpObject*	owner;		// 이벤트 발생 주체

	char buffer[100];		// AcceptEx 등에서 사용할 임시 버퍼
};