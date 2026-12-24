#ifndef MYTHREAD_H
#define MYTHREAD_H

#include <iostream>
#include <thread>
#include <mutex>
#include <mySerialport.h>
#include "myRobot.h"
#include "myCalculation.h"
#include "3DCameraInterFace.h"
#include "httplib.h"
#include "global.h"
#include "json.hpp"
#include "SELogger.h"

#define NOTOVER 0
#define OVER 1

class mythread
{
public:
    mythread();
	~mythread();
    void startAllThread();				//启动所有线程
    void PauseAllThread();				//休眠所有线程
	void WakeAllThread();				//唤醒所有线程
	void endAllThread();				//回收所有线程
	void killThread();					//杀死机器人，相机线程
	void recoverThread();				//恢复死掉的线程
	void flagReset();					//运行中赋值的标志位复位
	//void startPrepareThread();			//启动长

    void initThread();

    void readSerialTask();
	void checkQueueTask();
	void writeSerialTask();

	void readTcpTask();
	void readSetUpTcpTask();
	void checkTCPQueueTask();
	void monitorAGVTask();
	void readMonitorTcpTask();
	void writeTCPTask();
	void pickRunTask();

	void monitorTask();
	void cameraCapturePoseTask();
	void getRobotInfoTask();
	void checkThreadStatusTask();
	void monitorOverTask();
	void getChargeStatusTask();

	void executeActionTask();

	newSerialPort *ptr;
	jiaZhuaAction* jza;
	chargeClass* chargeC;
	myrobot* mrb;
	CameraInterface* cameraHandle;

	httplib::Client* httpClient;

	std::condition_variable cv;
	std::mutex mtx;						//所有动作都需要加上互斥锁，防止休眠/唤醒/回收同时进行
	std::mutex mtx1;
	std::mutex mtx2;
	std::mutex mtx3;
	std::mutex mtx4;
	std::mutex mtx5;
	std::mutex mtx6;
	std::mutex mtx7;
	std::mutex mtx8;
	std::mutex mtx9;
	std::mutex mtx10;
	std::mutex mtx11;
	bool ready = true;					//设计到 工序设计逻辑。是否需要启动程序直接唤醒所有线程，还是二次进行启动
	bool errorFlag = false;

	calculation cal;

	queue<int> monitorFlagQueue;
	bool Chargeinstruction = false;
	bool startAction = false;
	threadQueue<int> actionIDVec;
private:
    std::thread recvSerialThread;
	std::thread checkQueueThread;
	std::thread writeSerialThread;

	std::thread readTcpThread;
	std::thread readSetUpTcpThread;
	std::thread readMonitorTcpThread;
	std::thread checkTCPQueueThread;

	std::thread pickRunThread;

	std::thread writeTCPThread;

	std::thread monitorThread;
	std::thread monitorAGVThread;
	std::thread cameraCapturePoseThread;

	std::thread getRobotInfoThread;
	std::thread checkThreadStatusThread;
	std::thread monitorOverThread;
	std::thread getChargeStatusThread;
	std::thread executeActionThread;

	std::atomic<bool> endFlag = false;
	std::atomic<bool> startFlag = false;
	//bool endFlag = false;
	//bool startFlag = false;

	std::atomic<bool> robotRun = false;
	std::atomic<int> caizaiStatus = OVER;//运行过程是否检测有果
	std::atomic<bool> checkObject = false;
	std::atomic<bool> startcaizhai = false;

	double yawDegrees = -999;
	//bool robotRun = false;
	//int caizaiStatus = OVER;
	//bool checkObject = false; //运行过程是否检测有果
	//bool startcaizhai = false;
	//std::atomic<StrawCapturePose> pickingPose;
	//std::atomic<PointXYZ> cameraPose;
	std::atomic<float> lastPoseZ;
	StrawCapturePose pickingPose;
	std::vector <StrawCapturePose> cameraPose;
	//float lastPoseZ = 0;
	//std::atomic<vector<std::thread>> threadVector;
	//std::atomic<std::unique_lock<std::mutex>> lock1;
	vector<std::thread> threadVector;
	std::unique_lock<std::mutex> lock1;

	int cartaskStatus = 0;
	bool overWork = false;

	double nowx = -999999;
	double nowy = -999999;
	int theTime = 0;

	bool enableStemCheck = 0;
	double rotatePose[6];
};

#endif // MYTHREAD_H
