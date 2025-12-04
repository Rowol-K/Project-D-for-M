#include "pch.h"
#include "Listener.h"
#include "IocpEvent.h"
#include "Session.h"


// AcceptEx 함수 포인터 (전역 변수)
LPFN_ACCEPTEX lpfnAcceptEx = NULL;


Listener::~Listener()
{
	CloseSocket();
	for (AcceptEvent* event : _acceptEvents) delete event;
}


bool Listener::StartAccept(IocpCore* core, NetAddress netAddress, int32 backlog, int32 acceptCount)
{
	_iocpCore = core;
	_targetAddress = netAddress;

	_socket = ::WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, WSA_FLAG_OVERLAPPED);
	if (_socket == INVALID_SOCKET) return false; // 소켓 생성 실패

	// [Core와 연결] Register 함수 호출
	if (core->Register((HANDLE)_socket, this) == false) return false; // ?

	// AcceptEx 함수 주소 로딩
	GUID guidAcceptEx = WSAID_ACCEPTEX;
	DWORD bytes = 0;
	if (::WSAIoctl(
		_socket,
		SIO_GET_EXTENSION_FUNCTION_POINTER,
		&guidAcceptEx,
		sizeof(guidAcceptEx),
		&lpfnAcceptEx,
		sizeof(lpfnAcceptEx),
		&bytes,
		NULL,
		NULL
	) == SOCKET_ERROR) return false;


	// Bind 과정 (주소 연결)
	if (::bind(_socket, (SOCKADDR*)&_targetAddress.GetSockAddr(), sizeof(SOCKADDR_IN)) == SOCKET_ERROR)
	{
		std::cout << "Binding Initialize Failed." << std::endl;
		return false;
	}


	// Listen 과정 (수신 대기)
	if (::listen(_socket, backlog)==SOCKET_ERROR)
	{
		std::cout << "Listening Initialize Failed." << std::endl;
		return false;
	}


	// 작업 예약
	for (int32 i = 0; i < acceptCount; i++)
	{
		AcceptEvent* acceptEvent = new AcceptEvent();
		acceptEvent->owner = this; // 주인은 나 (Listener)
		_acceptEvents.push_back(acceptEvent);

		RegisterAccept(acceptEvent);
	}

	return true;
}


void Listener::CloseSocket()
{
	if (_socket != INVALID_SOCKET)
	{
		::closesocket(_socket);
		_socket = INVALID_SOCKET;
	}
}


void Listener::RegisterAccept(AcceptEvent* acceptEvent)
{
	// 세션 추가
	Session* session = new Session();

	// 클라이언트용 소켓 생성
	SOCKET clientSocket = ::WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, WSA_FLAG_OVERLAPPED);

	// 클라이언트 소켓을 세션에 연결
	session->SetSocket(clientSocket);

	// 담당자 지정
	acceptEvent->Init();
	acceptEvent->owner = this;
	acceptEvent->session = session;

	DWORD bytesReceived = 0;

	// 비동기 Accept 호출
	if (false == lpfnAcceptEx(
		_socket,
		clientSocket,
		acceptEvent->buffer,
		0,
		sizeof(SOCKADDR_IN) + 16,
		sizeof(SOCKADDR_IN) + 16,
		&bytesReceived,
		static_cast<LPOVERLAPPED>(acceptEvent)))
	{
		const int32 errCode = ::WSAGetLastError();
		if (errCode != WSA_IO_PENDING) // 에러 발생 상황
		{
			// 원인 분석
			std::cout << "RegisterAccept Error Code : " << errCode << std::endl;
			
			// 자원 반환
			::closesocket(clientSocket);
			delete session;
			acceptEvent->session = nullptr;

			// RegisterAccept(acceptEvent); // 재시도
		}
	}
}


void Listener::Dispatch(IocpEvent* iocpEvent, int32 numOfBytes)
{
	// Iocp가 호출시 작업 수행
	AcceptEvent* acceptEvent = static_cast<AcceptEvent*>(iocpEvent);
	if (acceptEvent->eventType == EventType::Accept)
	{
		std::cout << "클라이언트가 연결되었습니다." << std::endl;

		Session* session = acceptEvent->session;
		if (_iocpCore->Register(session->GetHandle(), session) == false)
		{
			std::cout << "Session Register Failed" << std::endl;
			return;
		}

		session->OnConnected();
		
		acceptEvent->session = nullptr;
		RegisterAccept(acceptEvent);	// 진동벨 반납
	}
}


HANDLE Listener::GetHandle() { return (HANDLE)_socket; }