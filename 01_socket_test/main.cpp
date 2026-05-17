#include <iostream>
#include <stdio.h>
#ifdef WIN32
#include <Windows.h>
#else 
#include <sys/types.h>          /* See NOTES */
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include <arpa/inet.h>
#endif 
int main(int argc,char* argv[])
{
    #ifdef WIN32
    WSADATA ws;
	WSAStartup(MAKEWORD(2, 2), &ws);
    #endif // !WIN32
	
	std::cout << "ojbk" << std::endl;
	
	int sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock == -1)
	{
		std::cout << "socket create failed" << std::endl;
		return -1;
	}
	std::cout << sock << std::endl;//0 1 2 是标准输入 标准输出 标准错误 所以sock从3开始
    unsigned short port = 8080;
    if (argc > 1)
    {
        port = atoi(argv[1]);
    }
    
    sockaddr_in saddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(port);//本地字节序转换为网络字节序 大端和小端 网络默认是大端 
    saddr.sin_addr.s_addr = htonl(0);
    //bind
    if (bind(sock, (sockaddr*)&saddr, sizeof(saddr)) != 0)
    {
        std::cout << "bind port " << port << "failed!" << std::endl;
        return -2;
    }
    std::cout<<"bind port "<<port<<" success"<<std::endl;
    //接收连接
    listen(sock,10);//最多读十个
    sockaddr_in caddr;
    socklen_t len =sizeof(caddr);
    //bind listen 之后，在accept之前就完成了三次握手
    int client =accept(sock,(sockaddr*)&caddr,&len);//读取连接信息 client用于和客户端独立通信
    std::cout<<"client:"<<client<<std::endl;
    //取出连接客户端IP地址和端口号
    char *ip=inet_ntoa(caddr.sin_addr);
    unsigned short cport =  ntohs(caddr.sin_port);//转成本地字节序
    std::cout<<"client ip is: "<<ip<<std::endl;
    std::cout<<"client port is: "<<cport<<std::endl;
    //接收用户发过来的数据
    char buff[1024]={0};
    int recvlen =recv(client,buff,sizeof(buff)-1,0);
    std::cout <<"recv is :"<<buff<<std::endl;
#ifdef WIN32
        closesocket(sock);
 #else 
        close(sock);
        close(client);
 #endif
		
	
    std::cout << "over" << std::endl;
	return 0;

}