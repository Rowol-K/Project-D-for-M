#include "pch.h"
#include "IocpCore.h"


IocpCore::IocpCore() {
	
	// IOCP 객체 만들기 (처리 대기열)
	// 인자 : (기존핸들, 키, 동시실행 스레드 갯수)
	// INVALID_HANDLE_VALUE: 새로 만들기
	// 0 : 동시 실행 스레드 갯수 (0 - CPU 코어 개수만큼)
	_iocpHandle = ::CreateIoCompletionPort(INVALID_HANDLE_VALUE, 0, 0, 0);

	if (_iocpHandle == NULL) cout << "IOCP 객체 생성 실패" << endl;
}


IocpCore::~IocpCore() {
	
	if (_iocpHandle != INVALID_HANDLE_VALUE) ::CloseHandle(_iocpHandle);
}


// 작업을 하나씩 처리하는 함수
bool IocpCore::Dispatch(DWORD timeoutMs) {
	
	DWORD numOfBytes = 0;
	ULONG_PTR key = 0;
	LPOVERLAPPED overlapped = nullptr;

	// ★ 여기서 스레드는 일감이 올 때까지 대기 (OS)
	// GetQueuedCompletionStatus: 큐에서 완료된 항목 하나 꺼내옴
	BOOL ret = ::GetQueuedCompletionStatus(_iocpHandle, &numOfBytes, &key, &overlapped, timeoutMs);

	// 작업 처리 과정
	if (ret)
	{
		// 처리 로직 구현


		// 테스트 출력 (추후 주석 처리)
		cout << "작업 처리 완료. <" << numOfBytes << "Bytes>" << endl;

		// 처리 성공
		return true;
	}
	else
	{
		// 타임아웃 or 에러
		return false;
	}
}