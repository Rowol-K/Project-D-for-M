#include "pch.h"
#include "Session.h"
#include "IocpEvent.h"

Session::Session() : _recvEvent(EventType::Recv) { _recvEvent.owner = this; } // 이벤트 발생 주체 = Session

Session::~Session() { if (_socket != INVALID_SOCKET) ::closesocket(_socket); } // 문제 생기면 소켓 닫아라


// 연결 성공
void Session::ProcessConnect()
{
	// 1. 세션 등록

	// 2. 연결 이벤트 호출
	OnConnected();

	// 3. 수신 대기
	RegisterRecv();
}


// 연결 종료
void Session::Disconnect(const wstring& cause)
{
	if (_socket == INVALID_SOCKET) return;

	// 종료 로그 기록
	std::wcout << L"Disconnect : " << cause << std::endl;
	::closesocket(_socket);
	_socket = INVALID_SOCKET;

	OnDisconnected();
}


// 세션 제어권 획득
HANDLE Session::GetHandle() { return (HANDLE)_socket; }


// 작업
void Session::Dispatch(IocpEvent* iocpEvent, int32 numOfBytes)
{
	switch (iocpEvent->eventType)
	{
	// 수신 처리
	case EventType::Recv:
		OnRecv(numOfBytes);
		break;
	
	// 송신 처리
	case EventType::Send:
		OnSend(numOfBytes);
		break;

	default:
		break;
	}
}


void Session::RegisterRecv()
{
	if (_socket == INVALID_SOCKET) return;

	// 재사용대비 초기화
	_recvEvent.Init();
	_recvEvent.owner = this;

	// WSARecv는 버퍼를 배열로 받음.
	WSABUF	wsaBuf;
	wsaBuf.buf = _recvEvent.buffer;		// Iocp의 데이터 확인
	wsaBuf.len = 100;					// 버퍼 크기

	DWORD numOfBytes = 0;
	DWORD flags = 0;

	// 비동기 수신요청 (WSARecv)
	if (SOCKET_ERROR == ::WSARecv(_socket, &wsaBuf, 1, &numOfBytes, &flags,&_recvEvent,NULL))
	{
		int32 errCode = ::WSAGetLastError();
		if (errCode != WSA_IO_PENDING) { Disconnect(L"RegisterRecv Failed"); } // Pending이 아닐경우 에러
	}
}


// 연결 성공
void Session::OnConnected()
{
	std::cout << "Connect Sucsess!" << std::endl;

	RegisterRecv();
}


// 연결 종료
void Session::OnDisconnected() { } 


// 데이터 수신
void Session::OnRecv(int32 numOfBytes)
{
	if (numOfBytes == 0)
	{
		Disconnect(L"Client Disconnected (0 Bytes Recieved)");
		return;
	}

	// [Debug] 수신 데이터 출력 테스트
	std::cout << "[Client] : " << _recvEvent.buffer << " (" << numOfBytes << " Bytes)" << std::endl;

	// 데이터 처리 (패킷 파싱)


	// 재수신 대기
	RegisterRecv();
}


// 데이터 송신
void Session::OnSend(int32 numOfBytes)
{

}

