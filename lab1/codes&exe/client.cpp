#include <iostream>
#include <WinSock2.h>
#include <ws2tcpip.h>
#include <cstring>
#include <string>
#include <thread>
#include <atomic>
#include <chrono>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

// 配置常量
const int PORT = 8000;
const int BUFFER_SIZE = 1024;
const string SERVER_IP = "127.0.0.1";

// 全局变量
SOCKET clientSocket;
atomic<bool> isConnected(false);
atomic<bool> shouldExit(false);

// 聊天协议消息类型
enum MessageType {
    MSG_LOGIN = 1,
    MSG_LOGOUT = 2,
    MSG_MESSAGE = 3,
    MSG_SYSTEM = 4,
    MSG_ERROR = 5
};

// 获取当前时间字符串
string getCurrentTime() {
    auto now = chrono::system_clock::now();
    time_t time = chrono::system_clock::to_time_t(now);
    char timeStr[20];
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", localtime(&time));
    return string(timeStr);
}

// 初始化Winsock
bool initializeWinsock() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "WSAStartup failed!" << endl;
        return false;
    }
    
    if (LOBYTE(wsaData.wVersion) != 2 || HIBYTE(wsaData.wVersion) != 2) {
        cerr << "Winsock version not supported!" << endl;
        WSACleanup();
        return false;
    }
    
    cout << "Winsock initialized successfully!" << endl;
    return true;
}

// 创建并连接Socket
bool connectToServer() {
    clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (clientSocket == INVALID_SOCKET) {
        cerr << "Socket creation failed: " << WSAGetLastError() << endl;
        return false;
    }

    sockaddr_in servAddr;
    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(PORT);
    
    if (inet_pton(AF_INET, SERVER_IP.c_str(), &servAddr.sin_addr) != 1) {
        cerr << "Invalid server IP address!" << endl;
        closesocket(clientSocket);
        return false;
    }

    if (connect(clientSocket, (SOCKADDR*)&servAddr, sizeof(servAddr)) == SOCKET_ERROR) {
        cerr << "Connection failed: " << WSAGetLastError() << endl;
        closesocket(clientSocket);
        return false;
    }

    cout << "Connected to server successfully!" << endl;
    return true;
}

// 接收消息线程
void receiveMessages() {
    char buffer[BUFFER_SIZE];
    
    while (isConnected && !shouldExit) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';
            
            // 解析协议消息
            string message(buffer);
            size_t pos1 = message.find('|');
            size_t pos2 = message.find('|', pos1 + 1);
            size_t pos3 = message.find('|', pos2 + 1);
            
            if (pos1 != string::npos && pos2 != string::npos && pos3 != string::npos) {
                int msgType = stoi(message.substr(0, pos1));
                string sender = message.substr(pos1 + 1, pos2 - pos1 - 1);
                string timestamp = message.substr(pos2 + 1, pos3 - pos2 - 1);
                string content = message.substr(pos3 + 1);
                
                // 根据消息类型显示不同格式
                switch (msgType) {
                    case MSG_SYSTEM:
                        cout << "[系统消息][" << timestamp << "] " << content << endl;
                        break;
                    case MSG_ERROR:
                        cout << "[错误][" << timestamp << "] " << content << endl;
                        break;
                    default:
                        cout << "[" << sender << "][" << timestamp << "] " << content << endl;
                }
            } else {
                cout << message << endl;
            }
        } 
        else if (bytesReceived == 0) {
            cout << "服务器连接已关闭" << endl;
            break;
        } 
        else {
            if (WSAGetLastError() != WSAEWOULDBLOCK) {
                cerr << "接收错误: " << WSAGetLastError() << endl;
                break;
            }
        }
        
        this_thread::sleep_for(chrono::milliseconds(100));
    }
    
    isConnected = false;
}

// 发送消息
bool sendMessage(const string& message) {
    if (!isConnected) return false;
    
    // 构造协议消息
    string protocolMsg = to_string(MSG_MESSAGE) + "|Client|" + 
                        getCurrentTime() + "|" + message;
    
    if (send(clientSocket, protocolMsg.c_str(), protocolMsg.length(), 0) == SOCKET_ERROR) {
        cerr << "发送失败: " << WSAGetLastError() << endl;
        return false;
    }
    return true;
}

// 用户输入处理
void handleUserInput() {
    string input;
    
    cout << "\n=== 聊天室客户端 ===" << endl;
    cout << "输入消息开始聊天，输入 'exit' 退出" << endl;
    cout << "=================================" << endl;
    
    while (!shouldExit) {
        cout << "> ";
        getline(cin, input);
        
        if (input == "exit") {
            shouldExit = true;
            // 发送退出消息
            string logoutMsg = to_string(MSG_LOGOUT) + "|Client|" + 
                              getCurrentTime() + "|用户退出";
            send(clientSocket, logoutMsg.c_str(), logoutMsg.length(), 0);
            break;
        }
        
        if (!input.empty()) {
            if (!sendMessage(input)) {
                break;
            }
        }
    }
}

// 清理资源
void cleanup() {
    shouldExit = true;
    isConnected = false;
    
    if (clientSocket != INVALID_SOCKET) {
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
    }
    
    WSACleanup();
}

int main() {
    // 设置控制台编码支持中文
    system("chcp 65001");
    
    cout << "正在启动聊天客户端..." << endl;
    
    if (!initializeWinsock()) {
        return -1;
    }
    
    if (!connectToServer()) {
        WSACleanup();
        return -1;
    }
    
    isConnected = true;
    
    // 启动接收消息线程
    thread recvThread(receiveMessages);
    
    // 处理用户输入
    handleUserInput();
    
    // 等待接收线程结束
    if (recvThread.joinable()) {
        recvThread.join();
    }
    
    cleanup();
    cout << "客户端已退出" << endl;
    
    return 0;
}