#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <Winsock2.h>
#include <iphlpapi.h>
#include "pcap.h"
#include "stdio.h"
#include <string.h>
#include "log.h"//日志

#pragma comment(lib,"ws2_32.lib")
#pragma comment(lib, "packet.lib")
#pragma comment(lib,"wpcap.lib")
#pragma comment(lib,"wsock32.lib")
#pragma comment(lib,"iphlpapi.lib")
#pragma warning(disable : 4996)


char interface_ips[10][20]; // 网络接口IP地址
char interface_masks[10][20]; // 网络接口子网掩码
BYTE router_mac[6]; // 路由器本地MAC地址
pcap_t* adhandle;
//多线程
HANDLE hThread;
DWORD dwThreadId;
int n;
int Routerlog::num = 0;
Routerlog Routerlog::diary[50] = {};
FILE* Routerlog::fp = nullptr;
Routerlog LT;
BYTE broadcast[6] = { 0xff,0xff,0xff,0xff,0xff,0xff };

void GetOtherMac(DWORD ip0, BYTE mac[])
{
	memset(mac, 0, 6); // 修复：MAC地址固定为6字节
	ARPFrame_t ARPFrame;
	//将APRFrame.FrameHeader.DesMAC设置为广播地址
	memset(ARPFrame.FrameHeader.DesMAC, 0xff, 6); // 使用memset优化
	//将APRFrame.FrameHeader.SrcMAC设置为本机网卡的MAC地址
	memcpy(ARPFrame.FrameHeader.SrcMAC, router_mac, 6); // 使用memcpy优化
	memcpy(ARPFrame.SendHa, router_mac, 6); // 使用memcpy优化
	
	ARPFrame.FrameHeader.FrameType = htons(0x0806);//帧类型为ARP
	ARPFrame.HardwareType = htons(0x0001);//硬件类型为以太网
	ARPFrame.ProtocolType = htons(0x0800);//协议类型为IP
	ARPFrame.HLen = 6;//硬件地址长度为6
	ARPFrame.PLen = 4;//协议地址长为4
	ARPFrame.Operation = htons(0x0001);//操作为ARP请求
	//将ARPFrame.SendIP设置为本机网卡上绑定的IP地址
	ARPFrame.SendIP = inet_addr(interface_ips[0]);
	//将ARPFrame.RecvHa设置为0
	memset(ARPFrame.RecvHa, 0, 6); // 使用memset优化
	//将ARPFrame.RecvIP设置为请求的IP地址
	ARPFrame.RecvIP = ip0;
	
	if (adhandle == nullptr)
	{
		printf("网卡接口打开错误\n");
		return;
	}
	
	if (pcap_sendpacket(adhandle, (u_char*)&ARPFrame, sizeof(ARPFrame_t)) != 0)
	{
		//发送错误处理
		printf("发送错误\n");
		return;
	}
	
	//发送成功，添加超时机制
	int timeout = 50; // 最多等待50次
	while (timeout-- > 0)
	{
		pcap_pkthdr* pkt_header;
		const u_char* pkt_data;
		int rtn = pcap_next_ex(adhandle, &pkt_header, &pkt_data);
		
		if (rtn == 1)
		{
			ARPFrame_t* IPPacket = (ARPFrame_t*)pkt_data;
			if (ntohs(IPPacket->FrameHeader.FrameType) == 0x0806)
			{//输出目的MAC地址
				if (ntohs(IPPacket->Operation) == 0x0002)//如果帧类型为ARP并且操作为ARP应答
				{
					LT.WritelogARP(IPPacket);
					//输出源MAC地址
					memcpy(mac, IPPacket->FrameHeader.SrcMAC, 6); // 使用memcpy优化
					return;
				}
			}
		}
		else if (rtn == -1)
		{
			printf("捕获数据包错误\n");
			return;
		}
	}
	
	//超时处理
	printf("获取MAC地址超时\n");
}

// 获取路由器本地MAC地址
bool GetRouterMacAddress()
{
	memset(router_mac, 0, sizeof(router_mac));
	
	// 使用Windows API直接获取本地MAC地址
	ULONG ulOutBufLen = sizeof(IP_ADAPTER_INFO);
	IP_ADAPTER_INFO* pAdapterInfo = (IP_ADAPTER_INFO*)malloc(ulOutBufLen);
	
	// 获取适配器信息
	if (GetAdaptersInfo(pAdapterInfo, &ulOutBufLen) == ERROR_BUFFER_OVERFLOW)
	{
		free(pAdapterInfo);
		pAdapterInfo = (IP_ADAPTER_INFO*)malloc(ulOutBufLen);
	}
	
	if (GetAdaptersInfo(pAdapterInfo, &ulOutBufLen) == NO_ERROR)
	{
		IP_ADAPTER_INFO* pAdapter = pAdapterInfo;
		
		// 遍历所有适配器，找到与当前接口IP匹配的适配器
		while (pAdapter)
		{
			// 检查适配器的IP地址是否与当前接口IP匹配
			IP_ADDR_STRING* pIpAddr = &(pAdapter->IpAddressList);
			while (pIpAddr)
			{
				if (strcmp(pIpAddr->IpAddress.String, interface_ips[0]) == 0)
				{
					// 找到匹配的适配器，获取其MAC地址
					memcpy(router_mac, pAdapter->Address, 6);
					printf("本机MAC地址：%02x:%02x:%02x:%02x:%02x:%02x\n",
						router_mac[0], router_mac[1], router_mac[2],
						router_mac[3], router_mac[4], router_mac[5]);
					free(pAdapterInfo);
					return true;
				}
				pIpAddr = pIpAddr->Next;
			}
			pAdapter = pAdapter->Next;
		}
	}
	
	free(pAdapterInfo);
	
	// 如果Windows API方法失败，使用ARP请求作为后备方案
	printf("使用Windows API获取MAC地址失败，尝试使用ARP请求...\n");
	
	ARPFrame_t ARPFrame;
	// 设置以太网帧头
	memset(ARPFrame.FrameHeader.DesMAC, 0xff, 6); // 广播地址
	memset(ARPFrame.FrameHeader.SrcMAC, 0x00, 6); // 源MAC暂时设为全0
	ARPFrame.FrameHeader.FrameType = htons(0x0806); // ARP帧类型
	
	// 设置ARP字段
	ARPFrame.HardwareType = htons(0x0001); // 以太网
	ARPFrame.ProtocolType = htons(0x0800); // IP协议
	ARPFrame.HLen = 6; // MAC地址长度
	ARPFrame.PLen = 4; // IP地址长度
	ARPFrame.Operation = htons(0x0001); // ARP请求
	memset(ARPFrame.SendHa, 0x00, 6); // 发送端硬件地址
	ARPFrame.SendIP = inet_addr(interface_ips[0]); // 发送端IP地址
	memset(ARPFrame.RecvHa, 0x00, 6); // 目标端硬件地址
	
	// 目标端IP地址（使用网关IP，动态计算：网络地址+1）
	struct in_addr addr;
	struct in_addr mask_addr;
	
	// 获取当前接口的IP和掩码
	addr.s_addr = ARPFrame.SendIP;
	mask_addr.s_addr = inet_addr(interface_masks[0]);
	
	// 计算网络地址：IP & 掩码
	struct in_addr network_addr;
	network_addr.s_addr = addr.s_addr & mask_addr.s_addr;
	
	// 网关IP通常是网络地址+1
	struct sockaddr_in* gateway_ip = (struct sockaddr_in*)&network_addr;
	gateway_ip->sin_addr.S_un.S_un_b.s_b4 += 1;
	
	ARPFrame.RecvIP = network_addr.s_addr;
	
	// 发送ARP请求
	if (pcap_sendpacket(adhandle, (u_char*)&ARPFrame, sizeof(ARPFrame_t)) != 0)
	{
		printf("发送ARP请求失败\n");
		return false;
	}
	
	// 捕获ARP响应
	int timeout = 50;
	while (timeout-- > 0)
	{
		pcap_pkthdr* pkt_header;
		const u_char* pkt_data;
		int rtn = pcap_next_ex(adhandle, &pkt_header, &pkt_data);
		if (rtn == 1)
		{
			FrameHeader_t* frame_header = (FrameHeader_t*)pkt_data;
			// 检查是否是ARP帧
			if (ntohs(frame_header->FrameType) == 0x0806)
			{
				ARPFrame_t* arp_packet = (ARPFrame_t*)pkt_data;
				// 检查是否是ARP响应
				if (ntohs(arp_packet->Operation) == 0x0002)
				{
					// 直接获取响应中的源MAC地址作为本机MAC
					memcpy(router_mac, arp_packet->FrameHeader.SrcMAC, 6);
					printf("通过ARP获取本机MAC地址：%02x:%02x:%02x:%02x:%02x:%02x\n",
						router_mac[0], router_mac[1], router_mac[2],
						router_mac[3], router_mac[4], router_mac[5]);
					return true;
				}
			}
		}
	}
	
	printf("获取本机MAC地址失败，退出程序\n");
	return false;
}

#pragma pack(1)
class RouterItem//路由表表项
{
public:
	DWORD mask;//掩码
	DWORD net;//目的网络
	DWORD nextip;//下一跳
	BYTE nextmac[6];
	int index;//第几条
	int type;//0为直接连接，1为用户添加
	RouterItem* nextitem;//采用链表形式存储
	RouterItem()
	{
		memset(this, 0, sizeof(*this));//全部初始化为0
	}
	void PrintItem()//打印表项内容：掩码、目的网络、下一跳IP、类型
	{
		in_addr addr;
		printf("%d ", index);
		addr.s_addr = mask;
		char* temp = inet_ntoa(addr);
		printf("%s\t", temp);
		addr.s_addr = net;
		temp = inet_ntoa(addr);
		printf("%s\t", temp);
		addr.s_addr = nextip;
		temp = inet_ntoa(addr);
		printf("%s\t", temp);
		printf("%d\n", type);
	}
};
#pragma pack()

#pragma pack(1)
class RouterTable//路由表
{
public:
	RouterItem* head, * tail;
	int num;//数量
	RouterTable()//初始化路由表直接添加两条路由
	{
		head = new RouterItem;
		tail = new RouterItem;
		head->nextitem = tail;
		num = 0;
		for (int i = 0; i < 2; i++)
		{
			RouterItem* temp = new RouterItem;
			temp->net = (inet_addr(interface_ips[i])) & (inet_addr(interface_masks[i]));//本机网卡的ip和掩码进行按位与即为所在网络
			temp->mask = inet_addr(interface_masks[i]);
			temp->type = 0;//0表示直接路由，不能删除
			this->RouterAdd(temp);
		}
	}
	
	~RouterTable()//析构函数，释放内存
	{
		RouterItem* current = head;
		while (current != nullptr)
		{
			RouterItem* next = current->nextitem;
			delete current;
			current = next;
		}
	}
	void RouterAdd(RouterItem* a)//路由表的添加
	{
		RouterItem* pointer;
		if (!a->type)
		{
			a->nextitem = head->nextitem;
			head->nextitem = a;
			a->type = 0;
		}
		else//按照掩码由长至短找到合适的位置
		{
			for (pointer = head->nextitem; pointer != tail && pointer->nextitem != tail; pointer = pointer->nextitem)
			{
				if (a->mask < pointer->mask && a->mask >= pointer->nextitem->mask || pointer->nextitem == tail)
				{
					break;
				}
			}
			a->nextitem = pointer->nextitem;
			pointer->nextitem = a;
		}
		RouterItem* p = head->nextitem;
		for (int i = 0; p != tail; p = p->nextitem, i++)
		{
			p->index = i;
		}
		num++;
	}
	void RouterRemove(int index)//路由表项删除
	{
		for (RouterItem* t = head; t->nextitem != tail; t = t->nextitem)
		{
			if (t->nextitem->index == index)
			{
				if (t->nextitem->type == 0)
				{
					printf("该条不能删除\n");
					return;
				}
				else
				{
					RouterItem* temp = t->nextitem;
					t->nextitem = temp->nextitem;
					delete temp; // 释放内存
					num--;
					// 更新索引
					RouterItem* p = head->nextitem;
					for (int i = 0; p != tail; p = p->nextitem, i++)
					{
						p->index = i;
					}
					return;
				}
			}
		}
		printf("无该条目\n");
	}
	void print()
	{
		for (RouterItem* p = head->nextitem; p != tail; p = p->nextitem)
		{
			p->PrintItem();
		}
	}
	DWORD RouterFind(DWORD ip)//查找最长前缀，返回下一跳的ip
	{
		for (RouterItem* t = head->nextitem; t != tail; t = t->nextitem)
		{
			if ((t->mask & ip) == t->net)
			{
				return t->nextip;
			}
		}
		return -1;
	}
};
#pragma pack()

#pragma pack(1)
class ArpTable//ARP表（将IP和MAC的对应关系存储在一张表里）
{
public:
	DWORD ip;
	BYTE mac[6];
	static int num;
	static ArpTable arptable[50];
	static void InsertArp(DWORD ip, BYTE mac[6])
	{
		arptable[num].ip = ip;
		GetOtherMac(ip, arptable[num].mac);
		memcpy(mac, arptable[num].mac, 6);
		num++;
	}
	static int FindArp(DWORD ip, BYTE mac[6])
	{
		memset(mac, 0, 6);
		for (int i = 0; i < num; i++)
		{
			if (ip == arptable[i].ip)
			{
				memcpy(mac, arptable[i].mac, 6);
				return 1;
			}
		}
		return 0;
	}
};
#pragma pack()

int ArpTable::num = 0;
ArpTable ArpTable::arptable[50] = {};

void SetCheckSum(Data_t* temp)
{
	temp->IPHeader.Checksum = 0;
	unsigned int sum = 0;
	WORD* t = (WORD*)&temp->IPHeader;//每16位为一组
	for (int i = 0; i < sizeof(IPHeader_t) / 2; i++)
	{
		sum += t[i];
		while (sum >= 0x10000)//如果溢出，则进行回卷
		{
			int s = sum >> 16;
			sum -= 0x10000;
			sum += s;
		}
	}
	temp->IPHeader.Checksum = ~sum;//结果取反
}

bool CheckSum(Data_t* temp)
{
	unsigned int sum = 0;
	WORD* t = (WORD*)&temp->IPHeader;
	for (int i = 0; i < sizeof(IPHeader_t) / 2; i++)
	{
		sum += t[i];
		while (sum >= 0x10000)//如果溢出，则进行回卷
		{
			int s = sum >> 16;
			sum -= 0x10000;
			sum += s;
		}
	}
	if (sum == 65535)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

bool Compare(BYTE a[6], BYTE b[6])
{
	for (int i = 0; i < 6; i++)
	{
		if (a[i] != b[i])
		{
			return 0;
		}
	}
	return 1;
}

void resend(ICMP_t data, BYTE desmac[])
{
	printf("原来源MAC：\t");
	for (int i = 0; i < 6; i++)
		printf("%02x:", data.FrameHeader.SrcMAC[i]);
	printf("\n");
	printf("原来目的MAC：\t");
	for (int i = 0; i < 6; i++)
		printf("%02x:", data.FrameHeader.DesMAC[i]);
	printf("\n");
	Data_t* temp = (Data_t*)&data;
	memcpy(temp->FrameHeader.SrcMAC, temp->FrameHeader.DesMAC, 6);//源MAC为本机MAC
	memcpy(temp->FrameHeader.DesMAC, desmac, 6);//目的MAC为下一跳MAC

	printf("改后源MAC：\t");
	for (int i = 0; i < 6; i++)
		printf("%02x:", temp->FrameHeader.SrcMAC[i]);
	printf("\n");

	printf("改后目的MAC：\t");
	for (int i = 0; i < 6; i++)
		printf("%02x:", temp->FrameHeader.DesMAC[i]);
	printf("\n");


	temp->IPHeader.TTL -= 1;
	if (temp->IPHeader.TTL < 0)
	{
		return;
	}
	SetCheckSum(temp);//重新设置校验和
	int rtn = pcap_sendpacket(adhandle, (const u_char*)temp, 74);//发送数据报
	if (rtn == 0)
	{
		LT.WritelogIP("转发", temp);
	}
}

//线程函数
DWORD WINAPI Thread(LPVOID lparam)
{
	RouterTable RT = *(RouterTable*)(LPVOID)lparam;
	pcap_pkthdr* pkt_header;
	const u_char* pkt_data;
	
	while (1)
	{
		int rtn = pcap_next_ex(adhandle, &pkt_header, &pkt_data);
		if (rtn != 1) // 只处理成功接收到的数据包
		{
			continue;
		}
		
		FrameHeader_t* header = (FrameHeader_t*)pkt_data;
		if (!Compare(header->DesMAC, router_mac))//目的mac不是自己的mac，跳过
		{
			continue;
		}
		
		if (ntohs(header->FrameType) == 0x0806)//收到ARP
		{
			//do nothing
			continue;
		}
		
		if (ntohs(header->FrameType) != 0x0800)//不是IP数据包，跳过
		{
			continue;
		}
		
		// 处理IP数据包
		Data_t* data = (Data_t*)pkt_data;
		LT.WritelogIP("接收", data);
		DWORD dstip = data->IPHeader.DstIP;
		DWORD IFip = RT.RouterFind(dstip);//查找是否有对应表项
		
		if (IFip == -1)
		{
			continue;
		}
		
		if (!CheckSum(data))//校验和不正确，丢弃
		{
			continue;
		}
		
		// 不是发往本机的数据包
		if (data->IPHeader.DstIP != inet_addr(interface_ips[0]) && data->IPHeader.DstIP != inet_addr(interface_ips[1]))
		{
			int t1 = Compare(data->FrameHeader.DesMAC, broadcast);
			int t2 = Compare(data->FrameHeader.SrcMAC, broadcast);
			
			if (!t1 && !t2)
			{
				//ICMP报文包含IP数据包报头和其它内容
				ICMP_t* temp_ = (ICMP_t*)pkt_data;
				ICMP_t temp = *temp_;
				BYTE mac[6];
				
				if (IFip == 0)
				{
					//如果ARP表中没有所需内容，则需要获取ARP
					if (!ArpTable::FindArp(dstip, mac))
					{
						ArpTable::InsertArp(dstip, mac);
					}
					resend(temp, mac);
				}
				else // 非直接投递，查找下一条IP的MAC
				{
					if (!ArpTable::FindArp(IFip, mac))
					{
						ArpTable::InsertArp(IFip, mac);
					}
					resend(temp, mac);
				}
			}
		}
	}
}


int main()
{
	pcap_if_t* alldevs;//指向设备链表首部的指针
	pcap_if_t* d;
	char errbuf[PCAP_ERRBUF_SIZE];	//错误信息缓冲区
	int num = 0;//接口数量

	//初始化数组
	memset(interface_ips, 0, sizeof(interface_ips));
	memset(interface_masks, 0, sizeof(interface_masks));
	
	//获得本机的设备列表
	if (pcap_findalldevs_ex(PCAP_SRC_IF_STRING, 	//获取本机的接口设备
		NULL,			       //无需认证
		&alldevs, 		       //指向设备列表首部
		errbuf			      //出错信息保存缓存区
	) == -1)
	{
		//错误处理
		printf("获取本机设备错误");
		printf("%d\n", errbuf);
		pcap_freealldevs(alldevs);
		return 0;
	}
	//显示接口列表
	for (d = alldevs; d != NULL; d = d->next)
	{
		num++;
		printf("%d:", num);
		printf("%s\n", d->name);
		if (d->description != NULL)//利用d->description获取该网络接口设备的描述信息
		{
			printf("%s\n", d->description);
		}
		else
		{
			printf("无描述信息\n");
		}
		//获取该网络接口设备的ip地址信息
		pcap_addr_t* a; // 网络适配器的地址
		for (a = d->addresses; a != NULL; a = a->next)
		{
			switch (a->addr->sa_family)//sa_family代表了地址的类型
			{
			case AF_INET://IPV4
				printf("Address Family Name:AF_INET\t");
				if (a->addr != NULL)
				{
					printf("%s\t%s\n", "IP_Address:", inet_ntoa(((struct sockaddr_in*)a->addr)->sin_addr));
					printf("%s\t%s\n", "MASK_Address:", inet_ntoa(((struct sockaddr_in*)a->netmask)->sin_addr));
				}
				break;
			case AF_INET6://IPV6
				printf("Address Family Name:AF_INET6\n");
				break;
			default:
				break;
			}
		}
		printf("----------------------------------------------------------------------------------------------------------\n");
	}
	if (num == 0)
	{
		printf("无可用接口\n");
		return 0;
	}
	printf("请输入要打开的网络接口号");
	printf("（1~");
	printf("%d", num);
	printf("）：\n");
	int selected_num = 0;
	scanf("%d", &n);
	// 跳转到选中的网络接口号
	for (d = alldevs; selected_num < (n - 1); selected_num++)
	{
		d = d->next;
	}
	
	// 只获取当前选中的适配器的IP地址和掩码
	int t = 0;
	pcap_addr_t* a; // 网络适配器的地址
	for (a = d->addresses; a != NULL; a = a->next)
	{
		switch (a->addr->sa_family)//sa_family代表了地址的类型
		{
		case AF_INET://IPV4
			if (a->addr != NULL)
			{
				// 修复：使用临时变量保存inet_ntoa返回值，避免静态内存覆盖
				char temp_ip[20];
				char temp_mask[20];
				strcpy(temp_ip, inet_ntoa(((struct sockaddr_in*)a->addr)->sin_addr));
				strcpy(temp_mask, inet_ntoa(((struct sockaddr_in*)a->netmask)->sin_addr));
				strcpy(interface_ips[t], temp_ip);
				strcpy(interface_masks[t], temp_mask);
				t++;
			}
			break;
		default:
			break;
		}
	}
	
	adhandle = pcap_open(d->name,		//设备名
		65536,		//要捕获的数据包的部分
		PCAP_OPENFLAG_PROMISCUOUS,		//混杂模式
		1000,			//超时时间
		NULL,		//远程机器验证
		errbuf		//错误缓冲池
	);
	if (adhandle == NULL)
	{
		printf("产生错误，无法打开设备\n");
		pcap_freealldevs(alldevs);
		return 0;
	}
	else
	{
		printf("监听：%s\n", d->description);
		pcap_freealldevs(alldevs);
	}

	// 打印当前选中的适配器的IP地址和掩码
	for (int i = 0; i < t; i++)
	{
		if (interface_ips[i][0] != 0)
		{
			printf("%s\t", interface_ips[i]);
			printf("%s\n", interface_masks[i]);
		}
	}


	// 获取路由器本地MAC地址
	if (!GetRouterMacAddress())
	{
		printf("获取本机MAC地址失败，退出程序\n");
		return -1;
	}
	RouterTable RT;
	hThread = CreateThread(NULL, 0, Thread, LPVOID(&RT), 0, &dwThreadId);
	int op;
	while (1)
	{
		printf("请输入你想要进行的操作：");
		printf("1：打印路由表；2：添加路由表项；3：删除路由表项；0：退出");
		scanf("%d", &op);
		if (op == 1)
		{
			RT.print();
		}
		else if (op == 2)
		{
			RouterItem ri;
			char temp[30];
			printf("请输入目的网络：");
			scanf("%s", &temp);
			ri.net = inet_addr(temp);
			printf("请输入掩码：");
			scanf("%s", &temp);
			ri.mask = inet_addr(temp);
			printf("请输入下一跳地址：");
			scanf("%s", &temp);
			ri.nextip = inet_addr(temp);
			ri.type = 1;
			RT.RouterAdd(&ri);
		}
		else if (op == 3)
		{
			printf("请输入删除表项编号：");
			int index;
			scanf("%d", &index);
			RT.RouterRemove(index);
		}
		else if (op == 0)
		{
			break;
		}
		else
		{
			printf("无效操作，请重新选择\n");
		}
	}

	pcap_close(adhandle);
	return 0;
}
