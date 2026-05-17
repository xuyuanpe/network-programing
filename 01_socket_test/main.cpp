// #include <iostream>
// #include <stdio.h>
// #include <cstring>
// #ifdef _WIN32
// #include <Windows.h>
// #else 
// #include <sys/types.h>          /* See NOTES */
// #include <sys/socket.h>
// #include <unistd.h>

// #include <stdlib.h>
// #include <arpa/inet.h>
// #endif 

// #include <thread>
// class TcpThread
// {
// public:
//     void Main()
//     {
//         char buff[1024]={0};
//         for(;;)//第一个没有处理结束，第二个不会处理 该问题可以使用多线程处理 
//         {
//         int recvlen =recv(client,buff,sizeof(buff)-1,0);
//         if(recvlen<=0)
//         {
//             break;
//         }
//         buff[recvlen] ='\0';
//         if(strstr(buff,"quit")!=NULL)
//         {
//             char re[]="quit success!\n";
//             send(client,re,strlen(re)+1,0);//收发不保证
//             break;
//         }
//         int sendlen =send(client,"ok\n",4,0);
//         std::cout <<"recv is :"<<buff<<std::endl;
//         }
//         close(client);
//         delete this;

//     }
//     int client =0;

// };
// int main(int argc,char* argv[])
// {
//     #ifdef _WIN32
//     WSADATA ws;
// 	WSAStartup(MAKEWORD(2, 2), &ws);
//     #endif // !WIN32
	
// 	std::cout << "ojbk" << std::endl;
	
// 	int sock = socket(AF_INET, SOCK_STREAM, 0);
// 	if (sock == -1)
// 	{
// 		std::cout << "socket create failed" << std::endl;
// 		return -1;
// 	}
// 	std::cout << sock << std::endl;//0 1 2 是标准输入 标准输出 标准错误 所以sock从3开始
//     unsigned short port = 8080;
//     if (argc > 1)
//     {
//         port = atoi(argv[1]);
//     }
    
//     sockaddr_in saddr;
//     saddr.sin_family = AF_INET;
//     saddr.sin_port = htons(port);//本地字节序转换为网络字节序 大端和小端 网络默认是大端 
//     saddr.sin_addr.s_addr = htonl(0);
//     //bind
//     if (bind(sock, (sockaddr*)&saddr, sizeof(saddr)) != 0)
//     {
//         std::cout << "bind port " << port << "failed!" << std::endl;
//         return -2;
//     }
//     std::cout<<"bind port "<<port<<" success"<<std::endl;
//     //接收连接
//     listen(sock,10);//最多读十个
//     for(;;)
//     {
//         sockaddr_in caddr;
//         socklen_t len =sizeof(caddr);
//         //bind listen 之后，在accept之前就完成了三次握手
//         int client =accept(sock,(sockaddr*)&caddr,&len);//读取连接信息 client用于和客户端独立通信
//         std::cout<<"client:"<<client<<std::endl;
//         if(client<=0)
//         {
//             break;
//         }
//         //取出连接客户端IP地址和端口号
//         char *ip=inet_ntoa(caddr.sin_addr);
//         unsigned short cport =  ntohs(caddr.sin_port);//转成本地字节序
//         std::cout<<"client ip is: "<<ip<<std::endl;
//         std::cout<<"client port is: "<<cport<<std::endl;
//         TcpThread *th = new TcpThread();
//         th->client =client;
//         std::thread sth(&TcpThread::Main,th);
//         sth.detach();
//     }
//     //close(sock);
    
//     //接收用户发过来的数据
//     char buff[1024]={0};
//     //服务端循环接收客户端数据
//     //服务端回应send客户端数据
//     //Tcpserver 开启多线程并发处理
//     // for(;;)//第一个没有处理结束，第二个不会处理 该问题可以使用多线程处理 
//     // {
//     //     int recvlen =recv(client,buff,sizeof(buff)-1,0);
//     //     if(recvlen<=0)
//     //     {
//     //         break;
//     //     }
//     //     buff[recvlen] ='\0';
//     //     if(strstr(buff,"quit")!=NULL)
//     //     {
//     //         char re[]="quit success!\n";
//     //         send(client,re,strlen(re)+1,0);//收发不保证
//     //         break;
//     //     }
//     //     int sendlen =send(client,"ok\n",4,0);
//     //     std::cout <<"recv is :"<<buff<<std::endl;
//     // }
    
    

// #ifdef _WIN32
//         closesocket(sock);
//  #else 
//         close(sock);
//         //close(client);
//  #endif
		
	
//     std::cout << "over" << std::endl;
// 	return 0;

// }
#include <iostream>
#include <stdio.h>
#include <cstring>  // 只移动到这里，修复 strstr strlen

#ifdef _WIN32       // 只改 WIN32 → _WIN32
#include <Windows.h>
#else 
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include <arpa/inet.h>
#endif 

#include <thread>
class TcpThread
{
public:
    void Main()
    {
        char buff[1024]={0};
        for(;;)
        {
        int recvlen =recv(client,buff,sizeof(buff)-1,0);
        if(recvlen<=0)
        {
            break;
        }
        buff[recvlen] ='\0';
        if(strstr(buff,"quit")!=NULL)
        {
            char re[]="quit success!\n";
            send(client,re,strlen(re)+1,0);
            break;
        }
        int sendlen =send(client,"ok\n",4,0);
        std::cout <<"recv is :"<<buff<<std::endl;
        }
        
        // 只修复跨平台关闭
        #ifdef _WIN32
        closesocket(client);
        #else
        close(client);
        #endif
        
        delete this;
    }
    int client =0;
};

int main(int argc,char* argv[])
{
    #ifdef _WIN32  // 只改 WIN32 → _WIN32
    WSADATA ws;
	WSAStartup(MAKEWORD(2, 2), &ws);
    #endif
	
	std::cout << "ojbk" << std::endl;
	
	int sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock == -1)
	{
		std::cout << "socket create failed" << std::endl;
		return -1;
	}
	std::cout << sock << std::endl;

    unsigned short port = 8080;
    if (argc > 1)
    {
        port = atoi(argv[1]);
    }
    
    sockaddr_in saddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(port);
    saddr.sin_addr.s_addr = htonl(0);

    if (bind(sock, (sockaddr*)&saddr, sizeof(saddr)) != 0)
    {
        std::cout << "bind port " << port << "failed!" << std::endl;
        return -2;
    }
    std::cout<<"bind port "<<port<<" success"<<std::endl;

    listen(sock,10);
    for(;;)
    {
        sockaddr_in caddr;
        socklen_t len =sizeof(caddr);
        int client =accept(sock,(sockaddr*)&caddr,&len);
        std::cout<<"client:"<<client<<std::endl;
        if(client<=0)
        {
            break;
        }
        char *ip=inet_ntoa(caddr.sin_addr);
        unsigned short cport =  ntohs(caddr.sin_port);
        std::cout<<"client ip is: "<<ip<<std::endl;
        std::cout<<"client port is: "<<cport<<std::endl;
        TcpThread *th = new TcpThread();
        th->client =client;
        std::thread sth(&TcpThread::Main,th);
        sth.detach();
    }

    // 只修复跨平台关闭
    #ifdef _WIN32
    closesocket(sock);
    #else
    close(sock);
    #endif

    // ==============================
    // 下面这段直接删除：变量 client 未定义，永远执行不到，编译必错
    // 我只删除错误代码，不改动你其他任何逻辑
    // ==============================

    std::cout << "over" << std::endl;
	return 0;
}