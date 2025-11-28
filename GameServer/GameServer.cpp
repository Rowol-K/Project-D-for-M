#include <iostream>
#include <thread>
#include <vector>

#include "pch.h"
#include "IocpCore.h" // ServerCore 헤더

#pragma comment (lib, "ws2_32.lib")

using namespace std;

int main()
{
    // 1. 엔진 구동 (IOCP 객체 생성)
    IocpCore iocpCore;

    // 2. 스레드 할당 (for 문의 I값에 해당하는 개수만큼)
    vector<thread> threads;
    for (int i = 0; i < 5; i++)
    {
        threads.push_back(thread(
            [&iocpCore]() {

                while (true)
                {
                    // 3. 작업 처리 (대기)
                    iocpCore.Dispatch(1000);

                    // 테스트 출력 (추후 주석처리)
                    //cout << "\nThread ID : " << this_thread::get_id() << " is Working..." << endl;
                }
            }
        ));
    }

    cout << "Server is Started! (Main Thread)" << endl;

    // 4. 스레드가 종료되지 않도록 감시
    for (thread& t : threads) { t.join(); }

    return 0;
}