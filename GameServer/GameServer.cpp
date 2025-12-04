#include "pch.h"
#include "IocpCore.h" // ServerCore 헤더
#include "NetAddress.h"
#include "Listener.h"

using namespace std;

int main()
{
    // 윈도우 소켓 초기화
    WSADATA wsaData;
    if (::WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) return 0;


    // 1. 엔진 구동 (IOCP 객체 생성)
    IocpCore* iocpCore = new IocpCore();


    // 2. 리스너 생성
    Listener* listener = new Listener();
    NetAddress address(L"127.0.0.1", 7777); // 로컬호스트, 7777포트

    // 2-1. 결과
    if (listener->StartAccept(iocpCore, address) == false)
    {
        std::cout << "Listener 생성 실패" << std::endl;
        return 0;
    }   std::cout << "Server Listening on 127.0.0.1:7777 ..." << std::endl;


    // 3. 스레드 할당
    std::vector<thread> threads;
    unsigned int threadCount = thread::hardware_concurrency(); // 하드웨어의 코어 개수만큼!

    for (unsigned int i = 0; i < threadCount; i++)
    {
        threads.push_back(thread([iocpCore]()
            {
                // 4. 작업 개시 (무한 대기)
                while (true) { iocpCore->Dispatch(); }
            }
        ));
    } std::cout << "Server is Started! (Main Thread)" << std::endl; // 서버 시작

    // 4. 스레드가 종료되지 않도록 감시
    for (thread& t : threads) { t.join(); }

    // 5. 서버 종료 처리
    ::WSACleanup();

    return 0;
}