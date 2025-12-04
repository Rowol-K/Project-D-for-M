#include "pch.h"
#include "IocpEvent.h"

IocpEvent::IocpEvent(EventType type) :eventType(type) { Init(); }

void IocpEvent::Init()
{
	// OVERLAPPED 구조체 초기화 (hEvent는 0으로 밀어버림)
	Internal = 0;
	InternalHigh = 0;
	Offset = 0;
	OffsetHigh = 0;
	hEvent = 0;

	owner = nullptr;
}