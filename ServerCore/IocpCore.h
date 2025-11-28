#pragma once

/*
    IOCP Core
    - 커널 오브젝트(Completion Port)를 생성하고 관리함.
    - 소켓을 이 포트에 '등록(Register)'함.
    - 완료된 일감을 '확인(Dispatch)'함.
*/

class IocpCore {

public:
	IocpCore();
	~IocpCore();

    // 1. 관찰 대상(소켓) 등록
    bool Register(HANDLE iocpHandle);

    // 2. 작업 처리 (스레드가 이 함수를 실행하며 대기함)
    bool Dispatch(DWORD timeoutMs = INFINITE);

private:
    HANDLE _iocpHandle; // 입출력 패킷의 ID 개념?
};

