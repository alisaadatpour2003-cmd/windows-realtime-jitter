// ConsoleApplication2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <stdint.h>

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
int64_t Max_Jitter = 0;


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
    dwProcessAffinity = 1ull << CPU_CNT;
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
    while (RUN) {
        while (QP_CNT < QP_CNT_NEXT) {
            QueryPerformanceCounter((LARGE_INTEGER*)&QP_CNT);
        }
        QP_CNT_NEXT += LOOP_PRD;
        QP_CNT_DIF = QP_CNT - QP_CNT_PRE;
        QP_CNT_PRE = QP_CNT;
        delay = QP_CNT_DIF;
        jitter = QP_CNT_DIF - LOOP_PRD;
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
            }
            delay_max = 0;
            jitter_max = 0;
        }
        if (k >= exe_point) {
            RUN = 0;

            RUN = 1;
            k = 0;
            m = 0;
            std::cout << "Hello World :D\r\n";
            for (k = 0; k < sample_piont; k++) {
                std::cout << std::dec << Delay_Log[k] << "\t" << Jitter_Log[k] << "\r\n";
            }
            std::cout << "10 seconds elapsed and maximum Jitter was: " << Max_Jitter << std::endl;
            Sleep(100);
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
