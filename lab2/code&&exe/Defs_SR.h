#ifndef DEFS_H
#define DEFS_H

#include <iostream>
#include <WinSock2.h>
#include <stdlib.h>
#include <fstream>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <time.h>
#include <cmath>
#include <sys/time.h>
#include <windows.h>
#include <atomic>
#include <mutex>
#include <thread>

using namespace std;

#pragma comment(lib, "Ws2_32.lib")

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

SOCKADDR_IN RouterAddr;
string RouterIP = "127.0.0.2";
int RouterAddrLen = sizeof(RouterAddr);

SOCKET ServerSocket;
SOCKADDR_IN ServerAddr;
string ServerIP = "127.0.0.3";
int ServerAddrLen = sizeof(ServerAddr);

SOCKET ClientSocket;
SOCKADDR_IN ClientAddr;
string ClientIP = "127.0.0.1";
int ClientAddrLen = sizeof(ClientAddr);

uint32_t file_length;

#define MSS 8168
#define FIN 0b1
#define CFH 0b10
#define ACK 0b100
#define SYN 0b1000

// #define Router_Port 12345
// #define Server_Port 65432
// #define Client_Port 54321
#define Wait_Time 1000
#define Windows_Size 20

// 拥塞控制相关常量
#define SLOW_START 0
#define CONGESTION_AVOIDANCE 1
#define FAST_RECOVERY 2
#define INITIAL_CWND 1
#define INITIAL_SSTHRESH 65535

#define _CRT_SECURE_NO_WARNINGS         // 禁止使用不安全的函数报错
#define _WINSOCK_DEPRECATED_NO_WARNINGS // 禁止使用旧版本的函数报错

/* * 消息头部设计
 * |0            15|16            31|
 * ----------------------------------
 * |            SrcPort             | 源端口
 * ----------------------------------
 * |            DstPort             | 目的端口
 * ----------------------------------
 * |              Seq               | 序列号
 * ----------------------------------
 * |              Ack               | 确认号
 * ----------------------------------
 * |            Length              | 数据长度
 * ----------------------------------
 * |      Flag     |      Check     | 标志位和校验和
 * ----------------------------------
 * |              Data              | 数据部分
 * ----------------------------------
 *
 * Flag
 * |0  |1  |2  |3  |4              15|
 * -----------------------------------
 * |FIN|CFH|ACK|SYN|                 |
 * -----------------------------------
 * FIN: 结束连接标志
 * CFH: 文件头部标志
 * ACK: 确认标志
 * SYN: 同步标志
 */
#pragma pack(1)

// 消息结构体定义
typedef struct Message {
    uint32_t SrcPort;     // 源端口号
    uint32_t DstPort;     // 目的端口号
    uint32_t Seq;         // 序列号
    uint32_t Ack;         // 确认号
    uint32_t Length;      // 数据长度
    uint16_t Flag;        // 标志位
    uint16_t Check;       // 校验和
    char Data[MSS];       // 数据部分

    // 构造函数，初始化所有字段为0
    Message() : SrcPort(0), DstPort(0), Seq(0), Ack(0), Length(0), Flag(0), Check(0) {
        memset(this->Data, 0, MSS);
    }

    // 设置和检查CFH标志（文件头部）
    void Set_CFH() { this->Flag |= CFH; }
    bool Is_CFH() { return this->Flag & CFH; }
    
    // 设置和检查ACK标志（确认）
    void Set_ACK() { this->Flag |= ACK; }
    bool Is_ACK() { return this->Flag & ACK; }
    
    // 设置和检查SYN标志（同步）
    void Set_SYN() { this->Flag |= SYN; }
    bool Is_SYN() { return this->Flag & SYN; }
    
    // 设置和检查FIN标志（结束）
    void Set_FIN() { this->Flag |= FIN; }
    bool Is_FIN() { return this->Flag & FIN; }

    void Set_Check();      // 设置校验和
    bool CheckValid();     // 检查校验和是否有效
    void Set_Data(char *data); // 设置数据部分
    void Print_Message();  // 打印消息信息
} Message;

#pragma pack()

void Message::Set_Check()
{
    this->Check = 0;
    uint32_t sum = 0;
    uint16_t *p = (uint16_t *)this;
    for (int i = 0; i < sizeof(*this) / 2; i++)
    {
        sum += *p++;
        while (sum >> 16)
        {
            sum = (sum & 0xffff) + (sum >> 16);
        }
    }
    this->Check = ~(sum & 0xffff);
}
bool Message::CheckValid()
{
    uint32_t sum = 0;
    uint16_t *p = (uint16_t *)this;
    for (int i = 0; i < sizeof(*this) / 2; i++)
    {
        sum += *p++;
        while (sum >> 16)
        {
            sum = (sum & 0xffff) + (sum >> 16);
        }
    }
    return (sum & 0xffff) == 0xffff;
}

void Message::Set_Data(char *data)
{
    memset(this->Data, 0, MSS);
    memcpy(this->Data, data, sizeof(data));
}

void Message::Print_Message()
{
    std::cout << "Message "
         << "[SrcPort: " << this->SrcPort << " ] "
         << "[DstPort: " << this->DstPort << " ] "
         << "[Length: " << this->Length << " ] "
         << "[Seq: " << this->Seq << " ] ";
    if (this->Is_ACK())
    {
        std::cout << "[Ack: " << this->Ack << " ] ";
        std::cout << " ACK ";
    }
    if (this->Is_CFH())
    {
        std::cout << " CFH ";
    }
    if (this->Is_SYN())
    {
        std::cout << " SYN ";
    }
    if (this->Is_FIN())
    {
        std::cout << " FIN ";
    }
    std::cout << endl;
}

#endif