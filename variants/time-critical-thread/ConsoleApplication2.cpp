// ConsoleApplication2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <stdint.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

#define sample_piont 1000
#define exe_point 10000

bool succuss;
DWORD64 dwProcessAffinity, dwSystemAffinity, dwThreadAffinity;
uint64_t PRC_AFNT,CPU_CNT;
HANDLE process;

int32_t cnt,FRQ_S=1000;
LARGE_INTEGER tick,li;
int64_t tim[100];
int64_t QP_FRQ, QP_CNT, QP_PRD, QP_CNT_PRE, QP_CNT_DIF;
int64_t QP_CNT_START, QP_CNT_NEXT;
int64_t LOOP_PRD;
int32_t RUN=1;
int32_t k, m, n;
int64_t Delay_Log[sample_piont],delay,delay_max;
int64_t Jitter_Log[sample_piont],jitter,jitter_max;
int64_t Max_Jitter = 0, Max_Total = 0;


void init(void)
{
    succuss = GetProcessAffinityMask(GetCurrentProcess(), &dwProcessAffinity, &dwSystemAffinity);
    if (succuss) {
        std::cout << "GetProcessAffinityMask succussful\r\n";
        std::cout << "dwSystemAffinity: " << std::hex << dwSystemAffinity << "\r\n";
        std::cout << "dwProcessAffinity: " << std::hex << dwProcessAffinity << "\r\n";
    }
    else {
        std::cout << "GetProcessAffinityMask failure\r\n";
    }
    PRC_AFNT = dwSystemAffinity;
    CPU_CNT = 0;
    while ((PRC_AFNT > 1)||(CPU_CNT>=64)) {
        PRC_AFNT = PRC_AFNT >> 1;
        CPU_CNT++;
    }
    dwProcessAffinity = 1ull << (CPU_CNT);
    succuss = SetProcessAffinityMask(GetCurrentProcess(), dwProcessAffinity);
    if (succuss) {
        std::cout << "SetProcessAffinityMask succussful\r\n";
        std::cout << "dwProcessAffinity: " << std::hex << dwProcessAffinity << "\r\n";
    }
    else {
        std::cout << "SetProcessAffinityMask failure\r\n";
    }
    dwThreadAffinity=dwProcessAffinity;
    succuss = SetThreadAffinityMask(GetCurrentThread(), dwThreadAffinity);
    if (succuss) {
        std::cout << "SetThreadAffinityMask succussful\r\n";
        std::cout << "dwThreadAffinity: " << std::hex << dwProcessAffinity << "\r\n";
    }
    else {
        std::cout << "SetProcessAffinityMask failure\r\n";
    }
    succuss = SetPriorityClass(GetCurrentProcess(), REALTIME_PRIORITY_CLASS);
    if (succuss) {
        std::cout << "SetPriorityClass succussful\r\n";
        std::cout << "CurrentProcess: REALTIME_PRIORITY_CLASS\r\n";
    }
    else {
        std::cout << "SetPriorityClass failure\r\n";
    }
    if (SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL)) {
        std::cerr << "SetThreadPriority successful\r\n";
    }
    else {
        std::cerr << "SetThreadPriority failed: " << GetLastError() << '\n';
    }
    QueryPerformanceFrequency((LARGE_INTEGER*)&QP_FRQ);
    LOOP_PRD = QP_FRQ / FRQ_S;
    QueryPerformanceCounter((LARGE_INTEGER*)&QP_CNT_START);
    QP_CNT_NEXT = QP_CNT_START + LOOP_PRD;
    QP_CNT_PRE = QP_CNT_START;
}

void time_init(void)
{
    QueryPerformanceCounter((LARGE_INTEGER*)&QP_CNT_START);
    QP_CNT_NEXT = QP_CNT_START + LOOP_PRD;
    QP_CNT_PRE = QP_CNT_START;
}

int main()
{
    init();
    k = 0;
    m = 0;

    RUN = 1;

    timeBeginPeriod(1);  // Request 1 ms system timer resolution

    //// Create a high-resolution periodic timer
    //HANDLE hTimer = CreateWaitableTimer(NULL, FALSE, NULL);
    //if (!hTimer) {
    //    printf("Timer creation failed\n");
    //    return 1;
    //}

    //LARGE_INTEGER liDueTime;
    //liDueTime.QuadPart = -10000LL;  // Start in 1 ms

    //// Set to fire every 1 ms
    //if (!SetWaitableTimer(hTimer, &liDueTime, 1, NULL, NULL, TRUE)) {
    //    printf("Failed to set timer\n");
    //    return 1;
    //}
    //double tmax = 0.0;
    //double tmax_total = 0.0;

    //int64_t counter = 0;
    //LARGE_INTEGER freq, t_start, t_now;
    //QueryPerformanceFrequency(&freq);
    //QueryPerformanceCounter(&t_start);

    //int cnt = 0;
    //while (true) {
    //    WaitForSingleObject(hTimer, INFINITE);
    //    QueryPerformanceCounter(&t_now);
    //    double interval = 1000.0 * (double)(t_now.QuadPart - t_start.QuadPart) / ((double)freq.QuadPart);
    //    t_start = t_now;
    //    if (tmax < interval) {
    //        tmax = interval;
    //    }
    //    if (tmax_total < interval) {
    //        tmax_total = interval;
    //    }
    //    cnt++;
    //    if (cnt > 1000) {
    //        std::cout << "Maximum Jitter in 1sec: " << tmax << std::endl;
    //        std::cout << "Total Maximum Jitter: " << tmax_total << std::endl;
    //        tmax = 0;
    //        cnt = 0;
    //    }

    //    //printf("Tick %lld at %.3f ms\n", counter++, t_ms);
    //}

    //CancelWaitableTimer(hTimer);
    //CloseHandle(hTimer);

    //timeEndPeriod(1);    // Restore original resolution
    //return 0;

    LARGE_INTEGER freq, t_start, t_now;

    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&t_start);

    int64_t switch_interval_ticks = freq.QuadPart / 10000;  // 100 µs
    int64_t next_switch = t_start.QuadPart + switch_interval_ticks;

    DWORD_PTR cores[2] = { 1ULL << 10, 1ULL << 11 };
    int current = 0;


    while (RUN) {
        while (QP_CNT < QP_CNT_NEXT) {
            QueryPerformanceCounter((LARGE_INTEGER*)&QP_CNT);
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
            _mm_pause();
        }
        QP_CNT_NEXT += LOOP_PRD;
        QP_CNT_DIF = QP_CNT - QP_CNT_PRE;
        QP_CNT_PRE = QP_CNT;
        delay = QP_CNT_DIF;
        jitter = QP_CNT_DIF - LOOP_PRD;
        if (jitter > 5000) {
            std::cout << "LAG!\r\n";
        }
        if (delay_max < delay) {
            delay_max = delay;
        }
        if (jitter_max < jitter) {
            jitter_max = jitter;
        }
        k++;
        m++;
        if (m >= 10) {
            m = 0;
            Delay_Log[k / 10] = delay_max;
            Jitter_Log[k / 10] = jitter_max;
            if (Max_Jitter < jitter_max) {
                Max_Jitter = jitter_max;
                if (Max_Total < Max_Jitter) {
                    Max_Total = Max_Jitter;
                }
            }
            delay_max = 0;
            jitter_max = 0;
        }
        if (k >= exe_point) {
            RUN = 0;

            RUN = 1;
            k = 0;
            m = 0;
            //std::cout << "Hello World :D\r\n";
            //for (k = 0; k < sample_piont; k++) {
            //    std::cout << std::dec << Delay_Log[k] << "\t" << Jitter_Log[k] << "\r\n";
            //}
            double num1 = ((float)Max_Jitter) * 0.1;
            std::cout << "Maximum Jitter in 10sec: " << num1 << std::endl;
            double num2 = ((float)Max_Total) * 0.1;
            std::cout << "Total Maximum Jitter: " << num2 << std::endl;
            //Sleep(100);
            Max_Jitter = 0;
            time_init();
        }
        
    }
    
    

    
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
