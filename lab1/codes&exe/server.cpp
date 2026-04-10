#include <iostream>
#include <WinSock2.h>
#include <ws2tcpip.h>
#include <cstring>
#include <string>
#include <thread>
#include <vector>
#include <atomic>
#include <chrono>
#include <mutex>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

// 配置常量
const int PORT = 8000;
const int BUFFER_SIZE = 1024;
const int MAX_CLIENTS = 10;

// 消息类型定义
enum MessageType {
    MSG_LOGIN = 1,
    MSG_LOGOUT = 2,
    MSG_MESSAGE = 3,
    MSG_SYSTEM = 4,
    MSG_ERROR = 5
};

// 客户端信息结构体
struct ClientInfo {
    SOCKET socket;
    sockaddr_in address;
    string id;
    bool connected;
};

// 全局变量
vector<ClientInfo> clients;
mutex clientsMutex;
atomic<bool> serverRunning(false);
SOCKET serverSocket = INVALID_SOCKET;

// 获取当前时间字符串
string getCurrentTime() {
    auto now = chrono::system_clock::now();
    time_t time = chrono::system_clock::to_time_t(now);
    char timeStr[20];
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", localtime(&time));
    return string(timeStr);
}

// 生成客户端ID
string generateClientId(const sockaddr_in& addr) {
    char ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &addr.sin_addr, ip, INET_ADDRSTRLEN);
    return string(ip) + ":" + to_string(ntohs(addr.sin_port));
}

// 广播消息给所有客户端
void broadcastMessage(const string& message, SOCKET excludeSocket = INVALID_SOCKET) {
    lock_guard<mutex> lock(clientsMutex);
    
    for (auto it = clients.begin(); it != clients.end(); ) {
        if (it->connected && it->socket != excludeSocket) {
            if (send(it->socket, message.c_str(), message.length(), 0) == SOCKET_ERROR) {
                // 发送失败，移除客户端
                cout << "发送失败，移除客户端: " << it->id << endl;
                it->connected = false;
                closesocket(it->socket);
                it = clients.erase(it);
            } else {
                ++it;
            }
        } else {
            ++it;
        }
    }
}

// 处理客户端消息
void handleClient(ClientInfo clientInfo) {
    char buffer[BUFFER_SIZE];
    string clientId = clientInfo.id;
    
    cout << "客户端连接: " << clientId << " 时间: " << getCurrentTime() << endl;
    
    // 发送欢迎消息
    string welcomeMsg = to_string(MSG_SYSTEM) + "|Server|" + 
                       getCurrentTime() + "|欢迎 " + clientId + " 加入聊天室! 当前在线人数: " + to_string(clients.size());
    broadcastMessage(welcomeMsg);
    
    while (clientInfo.connected && serverRunning) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytesReceived = recv(clientInfo.socket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';
            string receivedMsg(buffer);
            
            // 解析协议消息
            size_t pos1 = receivedMsg.find('|');
            size_t pos2 = receivedMsg.find('|', pos1 + 1);
            size_t pos3 = receivedMsg.find('|', pos2 + 1);
            
            if (pos1 != string::npos && pos2 != string::npos && pos3 != string::npos) {
                int msgType = stoi(receivedMsg.substr(0, pos1));
                string timestamp = receivedMsg.substr(pos2 + 1, pos3 - pos2 - 1);
                string content = receivedMsg.substr(pos3 + 1);
                
                if (msgType == MSG_LOGOUT) {
                    // 客户端退出
                    cout << "客户端退出: " << clientId << " 时间: " << getCurrentTime() << endl;
                    string logoutMsg = to_string(MSG_SYSTEM) + "|Server|" + 
                                     getCurrentTime() + "|用户 " + clientId + " 离开了聊天室";
                    broadcastMessage(logoutMsg, clientInfo.socket);
                    break;
                } else {
                    // 广播普通消息
                    string broadcastMsg = to_string(MSG_MESSAGE) + "|" + clientId + "|" + 
                                        timestamp + "|" + content;
                    cout << "消息转发: " << clientId << " -> " << content << " 时间: " << timestamp << endl;
                    broadcastMessage(broadcastMsg, clientInfo.socket);
                }
            } else {
                // 非协议格式消息，直接广播
                string broadcastMsg = to_string(MSG_MESSAGE) + "|" + clientId + "|" + 
                                    getCurrentTime() + "|" + receivedMsg;
                cout << "非协议消息: " << clientId << " -> " << receivedMsg << endl;
                broadcastMessage(broadcastMsg, clientInfo.socket);
            }
        } 
        else if (bytesReceived == 0) {
            cout << "客户端断开连接: " << clientId << " 时间: " << getCurrentTime() << endl;
            break;
        } 
        else {
            int error = WSAGetLastError();
            if (error != WSAEWOULDBLOCK) {
                cerr << "接收错误: " << error << endl;
                break;
            }
        }
        
        this_thread::sleep_for(chrono::milliseconds(100));
    }
    
    // 清理客户端
    {
        lock_guard<mutex> lock(clientsMutex);
        clientInfo.connected = false;
        closesocket(clientInfo.socket);
        
        // 从客户端列表中移除
        for (auto it = clients.begin(); it != clients.end(); ++it) {
            if (it->id == clientId) {
                clients.erase(it);
                break;
            }
        }
    }
    
    // 发送用户离开消息
    string leaveMsg = to_string(MSG_SYSTEM) + "|Server|" + 
                     getCurrentTime() + "|用户 " + clientId + " 已离开。当前在线人数: " + to_string(clients.size());
    broadcastMessage(leaveMsg);
    
    cout << "客户端处理结束: " << clientId << " 时间: " << getCurrentTime() << endl;
}

// 初始化服务器
bool initializeServer() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "WSAStartup failed!" << endl;
        return false;
    }
    
    // 使用 SOCK_STREAM
    serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) {
        cerr << "Socket creation failed: " << WSAGetLastError() << endl;
        return false;
    }
    
    // 设置SO_REUSEADDR选项，避免地址被占用
    int yes = 1;
    if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (char*)&yes, sizeof(yes)) == SOCKET_ERROR) {
        cerr << "Set socket option failed: " << WSAGetLastError() << endl;
    }
    
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    
    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        cerr << "Bind failed: " << WSAGetLastError() << endl;
        closesocket(serverSocket);
        return false;
    }
    
    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
        cerr << "Listen failed: " << WSAGetLastError() << endl;
        closesocket(serverSocket);
        return false;
    }
    
    cout << "服务器初始化成功，监听端口: " << PORT << endl;
    return true;
}

// 接受客户端连接
void acceptClients() {
    while (serverRunning) {
        sockaddr_in clientAddr;
        int clientAddrSize = sizeof(clientAddr);
        
        SOCKET clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &clientAddrSize);
        if (clientSocket == INVALID_SOCKET) {
            if (serverRunning) {
                cerr << "Accept failed: " << WSAGetLastError() << endl;
            }
            continue;
        }
        
        // 检查客户端数量限制
        {
            lock_guard<mutex> lock(clientsMutex);
            if (clients.size() >= MAX_CLIENTS) {
                string errorMsg = to_string(MSG_ERROR) + "|Server|" + 
                               getCurrentTime() + "|服务器已满，无法连接";
                send(clientSocket, errorMsg.c_str(), errorMsg.length(), 0);
                closesocket(clientSocket);
                cout << "拒绝连接，服务器已满，当前客户端数: " << clients.size() << endl;
                continue;
            }
        }
        
        // 创建客户端信息
        ClientInfo newClient;
        newClient.socket = clientSocket;
        newClient.address = clientAddr;
        newClient.id = generateClientId(clientAddr);
        newClient.connected = true;
        
        // 添加到客户端列表
        {
            lock_guard<mutex> lock(clientsMutex);
            clients.push_back(newClient);
        }
        
        // 创建线程处理客户端
        thread clientThread(handleClient, newClient);
        clientThread.detach();
        
        cout << "新客户端连接，当前客户端数: " << clients.size() << " 时间: " << getCurrentTime() << endl;
    }
}

// 清理资源
void cleanup() {
    serverRunning = false;
    
    // 关闭服务器socket
    if (serverSocket != INVALID_SOCKET) {
        closesocket(serverSocket);
        serverSocket = INVALID_SOCKET;
    }
    
    // 关闭所有客户端连接
    {
        lock_guard<mutex> lock(clientsMutex);
        for (auto& client : clients) {
            if (client.connected) {
                string goodbyeMsg = to_string(MSG_SYSTEM) + "|Server|" + 
                                  getCurrentTime() + "|服务器关闭";
                send(client.socket, goodbyeMsg.c_str(), goodbyeMsg.length(), 0);
                closesocket(client.socket);
            }
        }
        clients.clear();
    }
    
    WSACleanup();
    cout << "服务器已关闭，时间: " << getCurrentTime() << endl;
}

int main() {
    // 设置控制台编码支持中文
    system("chcp 65001");
    
    cout << "正在启动聊天服务器..." << endl;
    cout << "服务器配置: 端口=" << PORT << ", 最大客户端数=" << MAX_CLIENTS << endl;
    
    if (!initializeServer()) {
        cerr << "服务器初始化失败!" << endl;
        return -1;
    }
    
    serverRunning = true;
    cout << "=== 聊天服务器启动成功 ===" << endl;
    cout << "输入 'exit' 关闭服务器" << endl;
    cout << "输入 'clients' 查看当前客户端列表" << endl;
    cout << "输入 'status' 查看服务器状态" << endl;
    cout << "=============================" << endl;
    
    // 启动接受客户端连接的线程
    thread acceptThread(acceptClients);
    
    // 处理控制台输入
    string input;
    while (serverRunning) {
        cout << "服务器> ";
        getline(cin, input);
        
        if (input == "exit" || input == "quit") {
            break;
        } else if (input == "clients") {
            lock_guard<mutex> lock(clientsMutex);
            cout << "当前客户端数量: " << clients.size() << endl;
            for (const auto& client : clients) {
                cout << " - " << client.id << (client.connected ? " (在线)" : " (离线)") << endl;
            }
        } else if (input == "status") {
            lock_guard<mutex> lock(clientsMutex);
            cout << "服务器状态: 运行中" << endl;
            cout << "运行时间: " << getCurrentTime() << endl;
            cout << "当前客户端数: " << clients.size() << "/" << MAX_CLIENTS << endl;
        } else if (!input.empty()) {
            // 发送服务器消息
            string serverMsg = to_string(MSG_SYSTEM) + "|Server|" + 
                              getCurrentTime() + "|" + input;
            broadcastMessage(serverMsg);
            cout << "已发送服务器消息: " << input << endl;
        }
    }
    
    // 关闭服务器
    cleanup();
    
    if (acceptThread.joinable()) {
        acceptThread.join();
    }
    
    cout << "服务器程序退出" << endl;
    return 0;
}