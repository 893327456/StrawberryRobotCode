#include "mySerialport.h"
#include <iostream>
#include <Windows.h>
#include "global.h"

newSerialPort::newSerialPort()
{


}

bool newSerialPort::Connect(string useName, int baudrate)
{
	/*读写/打开现有的串口文件/异步*/
	if (useName.length() > 4)
	{
		useName = "\\\\.\\" + useName;
	}
	hCom = CreateFileA(useName.c_str(), GENERIC_WRITE | GENERIC_READ, 0, NULL, OPEN_EXISTING, NULL, NULL);//同步串口通信方式
	//hCom = CreateFileA(useName.c_str(), GENERIC_READ | GENERIC_WRITE,0,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED,NULL);//同步串口通信方式
	int st = (int)hCom;
	if ((int)hCom == -1)
	{
		return false;
	}

	DCB d;
	memset(&d, 0, sizeof(DCB));
	d.DCBlength = sizeof(d);
	d.BaudRate = 115200;
	d.Parity = NOPARITY;			//COM10不能设置停止位，会收发异常，SetCommState也会返回false
	d.ByteSize = 8;
	//d.StopBits = 1;
	bool sdff = SetCommState(hCom, &d);
	//auto fdgfg = GetLastError();
	COMMTIMEOUTS TimeOuts = { 0 };
	TimeOuts.ReadIntervalTimeout = MAXDWORD; //读间隔超时
	TimeOuts.ReadTotalTimeoutMultiplier = 0; //读时间系数
	TimeOuts.ReadTotalTimeoutConstant = 2000; //读时间常量
	//TimeOuts.WriteTotalTimeoutMultiplier = 500; // 写时间系数
	//TimeOuts.WriteTotalTimeoutConstant = 2000; //写时间常量
	bool sdd = SetCommTimeouts(hCom, &TimeOuts);


	int a = 0;
	return true;
}


void newSerialPort::pwrite(vector<int> arr, int len)
{
	//Sleep(1000);
	if ((int)hCom == -1)
	{
		cout << "error";
		return;
	}
	LPDWORD recvLen = 0;
	OVERLAPPED m_oswrite;
	memset(&m_oswrite, 0, sizeof(OVERLAPPED));
	m_oswrite.hEvent = CreateEvent(NULL, true, false, L"WriteEvent");
	if (arr.size() < 8)
	{
		int fggf = 0;
	}
	char arr1[8] = { arr[0], arr[1], arr[2], arr[3], arr[4], arr[5], arr[6], arr[7] };
	int states = WriteFile(hCom, arr1, len, recvLen, NULL);
	if (GetLastError() == ERROR_IO_PENDING) //如果串口正在写入
	{
		WaitForSingleObject(m_oswrite.hEvent, 1000); //等待写入事件1秒钟
		//states = WriteFile(hCom, arr, len, recvLen, &m_oswrite);
	}

	//ERROR_IO_PENDING;
}


bool newSerialPort::pread(char arr[], int requestLength, int& reveLen)
{
	if ((int)hCom == -1)
	{
		return 0;
	}
	DWORD wCount = 0;
	bool states = ReadFile(hCom, arr, requestLength, &wCount, NULL);
	auto sddf = GetLastError();
	if (!GetLastError())
	{
		//errorInfoQueue.push("serialReadError:" + GetLastError());
	}
	if (wCount == 0)
	{
		cout << sddf << endl;
		return 0;
	}
	reveLen = (int)wCount;
	return 1;
}

/*
bool newSerialPort::Connect(string useName, int baudrate)
{
	/*读写/打开现有的串口文件/异步
	if (useName.length() > 4)
	{
		useName = "\\\\.\\" + useName;
	}
	hCom = CreateFileA(useName.c_str(), GENERIC_WRITE | GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, NULL);//异步串口通信方式
	int st = (int)hCom;
	if ((int)hCom == -1)
	{
		return false;
	}
	DCB d;
	memset(&d, 0, sizeof(DCB));
	d.BaudRate = baudrate;
	SetCommState(hCom, &d);
	return true;
}

//写入成功返回0
//此函数在有cout的时候会有异常
void newSerialPort::pwrite(char arr[], int len)
{
	LPDWORD recvLen = 0;
	OVERLAPPED m_oswrite;
	memset(&m_oswrite, 0, sizeof(OVERLAPPED));
	m_oswrite.hEvent = CreateEvent(NULL, true, false, L"WriteEvent");
	int states = WriteFile(hCom, arr, len, recvLen, &m_oswrite);
	cout << "fasong" << endl;
}


bool newSerialPort::pread(char arr[], int &reveLen)
{

	OVERLAPPED m_osread;
	memset(&m_osread, 0, sizeof(OVERLAPPED));
	DWORD wCount = 1024;
	bool states = ReadFile(hCom, arr, wCount, &wCount, &m_osread);
	auto sddf = GetLastError();
	if (!GetLastError())
	{
		//errorInfoQueue.push("serialReadError:" + GetLastError());
	}
	if (wCount == 0)
	{
		return 0;
	}
	reveLen = (int)wCount;
	return 1;
}
*/

void newSerialPort::Close()
{
	if ((int)hCom != -1)
	{
		bool states = CloseHandle(hCom);
	}
}

jiaZhuaAction::jiaZhuaAction()
{

}

bool jiaZhuaAction::connect()
{
	return sp.Connect("COM10", 115200);
}

void jiaZhuaAction::jzInit()
{
	sp.pwrite(jiaInitArray, 8);
	//Sleep(20);
	//char arr[20] = { 0 };
	//int len = 0;
	//sp.pread(arr, len);
}

void jiaZhuaAction::open()
{
	sp.pwrite(openArray, 8);
	//Sleep(20);
	//char arr[20] = { 0 };
	//int len = 0;
	//sp.pread(arr, len);
}

void jiaZhuaAction::setSpeed(int speedRadio)
{
	if (speedRadio < 0)
	{
		speedRadio = 0;
	}
	if (speedRadio > 100)
	{
		speedRadio = 100;
	}
	speed[5] = speedRadio;
	sp.pwrite(speed, 8);
}

void jiaZhuaAction::close()
{
	sp.pwrite(closeArray, 8);
}
