#pragma once

class IocpEvent; // 전방선언 (순환참조 방지)


class IocpObject
{
public:
    virtual ~IocpObject() { }
    // 가상 함수
    virtual void Dispatch(class IocpEvent* iocpEvent, int32 numofBytes) = 0;
    virtual HANDLE GetHandle() = 0;
};


/*
    IOCP Core
    - 커널 오브젝트(Completion Port)를 생성하고 관리함.
    - 소켓을 이 포트에 '등록(Register)'함.
    - 완료된 일감을 '확인(Dispatch)'함.
*/
class IocpCore
{
public:
	IocpCore();
	~IocpCore();

    // 1. 관찰 대상(소켓) 등록
    bool Register(HANDLE handle, IocpObject* iocpobject);

    // 2. 작업 처리 (스레드가 이 함수를 실행하며 대기함)
    bool Dispatch(DWORD timeoutMs = INFINITE);

private:
    HANDLE _iocpHandle; // 입출력 패킷의 ID 개념?
};