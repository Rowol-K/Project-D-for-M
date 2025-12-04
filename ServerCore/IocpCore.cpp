#include "pch.h"
#include "IocpCore.h"
#include "IocpEvent.h"


IocpCore::IocpCore() {
	
	// IOCP 객체 만들기 (처리 대기열)
	// 인자 : (기존핸들, 키, 동시실행 스레드 갯수)
	// INVALID_HANDLE_VALUE: 새로 만들기
	// 0 : 동시 실행 스레드 갯수 (0 - CPU 코어 개수만큼)
	_iocpHandle = ::CreateIoCompletionPort(INVALID_HANDLE_VALUE, 0, 0, 0);

	if (_iocpHandle == NULL) std::cout << "IOCP 객체 생성 실패" << std::endl;
}


IocpCore::~IocpCore() {
	
	if (_iocpHandle != INVALID_HANDLE_VALUE) ::CloseHandle(_iocpHandle);
}


bool IocpCore::Register(HANDLE handle, IocpObject* iocpobject)
{
	// ★[핵심] : Completionkey(3번째 인자)에 iocpObject 포인터를 담음
	// 이렇게 해야 나중에 Dispatch에서 처리할때 누가 보낸 작업인지 알 수 있음.
	return ::CreateIoCompletionPort(handle, _iocpHandle, (ULONG_PTR)iocpobject, 0);
}


// 작업을 하나씩 처리하는 함수
bool IocpCore::Dispatch(DWORD timeoutMs) {
	
	DWORD numOfBytes = 0;	// 전송된 데이터 크기
	ULONG_PTR key = 0;		// 작업을 요청한 세션객체 포인터 (= 누구거?)

	/*
	LPOVERLAPPED overlapped = nullptr;	// 작업 내용에 대한 정보를 담은 포인터 (= 무슨 작업?)
	
	// ★ 여기서 스레드는 일감이 올 때까지 대기 (OS)
	// GetQueuedCompletionStatus: 큐에서 완료된 항목 하나 꺼내옴
	BOOL ret = ::GetQueuedCompletionStatus(_iocpHandle, &numOfBytes, &key, &overlapped, timeoutMs);

	// 작업 처리 과정
	if (ret)
	{
		// 처리 로직 구현


		// 테스트 출력 (추후 주석 처리)
		std::cout << "작업 처리 완료. <" << numOfBytes << "Bytes>" << std::endl;

		// 처리 성공
		return true;
	}
	else
	{
		// 타임아웃 or 에러
		return false;
	}
	*/
	// 수정 : IocpEvent를 통하여 작업 수신 (기존의 LPOVERLAPPED 대체)
	IocpEvent* iocpEvent = nullptr;

	if (::GetQueuedCompletionStatus(_iocpHandle,&numOfBytes,&key,reinterpret_cast<LPOVERLAPPED*>(&iocpEvent), timeoutMs))
	{// [성공] 일감을 큐에서 꺼냄

		// 1. 이벤트 발생 주체 추적 (Listner? Session?)
		IocpObject* iocpObject = iocpEvent->owner;

		// 2. 해당 주체에게 처리 명령 (Dispatch 호출)
		// 여기서 Listener::Dispatch 혹은 Session::Dispatch가 호출됨
		iocpObject->Dispatch(iocpEvent, numOfBytes);
	}
	else
	{// 타임아웃 or 에러
		
		INT32 errCode = ::WSAGetLastError();

		switch (errCode)
		{
		case WAIT_TIMEOUT:
			// 타임아웃의 경우는 다시 루프 돌면 됨
			return false;
		default:
			// 심각한 에러 상황 (로그 남기거나 처리하기)
			// 그래도 iocpObject가 있다면 메모리 해제 등 처리는 해야 함 (나중에 구현)
			break;
		}
	}

	return true;
}