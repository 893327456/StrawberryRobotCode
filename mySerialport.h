#ifndef SERIALPORT_H
#define SERIALPORT_H
#include <iostream>
using namespace std;
#include <qobject.h>
#include <WinSock2.h>
#include <QtWidgets/QWidget>

class newSerialPort : public QObject
{
	Q_OBJECT
public:
	newSerialPort();
	bool Connect(string useName, int baudrate);
	//bool Connect(string useName, int baudrate);
	void pwrite(vector<int> arr, int len);
	bool pread(char arr[], int requestLength, int& reveLen);
	void Close();
	int t1 = 0;
signals:
	void Battery(int b);
	void signalSetTextThread(string text);
private:
	HANDLE hCom;


};


class jiaZhuaAction
{
public:
	//初始化夹爪时可能要保证夹爪打开最大状态。
	jiaZhuaAction();
	void open();                //夹爪打开
	void close();               //夹爪闭合
	void setSpeed(int speedRadio);
	bool connect();             //夹爪串口连接
	void jzInit();				//夹爪初始化
private:
	newSerialPort sp;
	//char openArray[8] = { 0x01, 0x06, 0x01, 0x03, 0x02, 0x1A, 0xF8, 0x9D };
	//char closeArray[8] = { 0x01, 0x06, 0x01, 0x03, 0x00, 0x00, 0x78, 0x36 };
	//char speed[8] = { 0x01, 0x06, 0x01, 0x04, 0x00, 0x32, 0x48, 0x22 };
};



#endif // SERIALPORT_H
