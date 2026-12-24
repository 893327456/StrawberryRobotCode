#ifndef ROBOT_H
#define ROBOT_H
/*
#include<robot.h>
#include<robot_error.h>
#include<robot_types.h>*/

#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include<WinSock2.h>
#include<errno.h>
#include<ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#include <iostream>
#include <string>
#include <sstream>
#include <vector>


using namespace std;


struct errorFlag
{

};



class TCPClient
{
public:
	TCPClient();
	~TCPClient();

	bool Connect(const char* ip, int port);
	bool isconnect();
	int Send(char* data, int len);
	bool Recv(char data[200]);

	bool checkConnectStatue();

	void close();
private:
	SOCKET clientSocket;
};


class chargeClass
{
public:
	chargeClass();
	~chargeClass();
	bool connect();
	void startCharge();
	void stopCharge();
	void getStatus();

	int status = -1;
private:
	bool st;
	TCPClient client;
};

class myrobot
{
public:
	myrobot();
	~myrobot();
	//bool connect(const char* ip, int port);
	bool connect();
	void enableRobotPrepare();
	void enableRobot();
	void SetGlobalMotionSpeedRatio(int ratio);
	void getPose(int user, int tool);
	void setJoint(float joint[6]);
	void moveL(double pose[6]);
	bool recvRobotMoveCommand(char* data);
	bool recvRobotSetupCommand(char* data);

	void toTakeImagePose(int num);

	void closeConnect();
	void toStartPose();
	void robotStop();
	
	void toPlace(int number);
	void setFruitDropPoint(float startPose[6], float endPose[6], int xNum, int Ynum);	//默认先走X方向

	void splitString(string str, vector<std::string> &splitStr);
	void splitStringpose(string str, vector<float>& splitStr);
	int InverseSolutionPose(double pose[6]);
	void ClearError();

	void Movj(double pose[6]);
	void widgetMovJ(float pose[6]);
	void setDrag(bool st);

	void moveJog(int flag);
	void stopMoveJog();
	void setUserTool();

	string robotStatus = "-1";
	int enableFlag =  -99;			//-99 未赋值  0：成功  其他：失败
	int noResponseTime = 2;			//TCP未响应时间,单位秒,超过时间表示网线断开
	bool connectStatus = false;
	int weizhiID = -1;
	int nowNum = 0;
	int theSum = 0;
	vector<vector<float>> placePose;//放果位姿数组
//private:
	TCPClient setUpClient;
	TCPClient moveClient;
	TCPClient monitorClient;
	const char* sync = "sync()";
	int startx = 0;
	int starty = 0;
	int endx = 0;
	int endy = 0;
	vector<float> currentArmPose;
	vector<float> currentJoint;
	//float currentArmPose[6] = {};
	//float currentJoint[6] = {};
	int movjFlag = -99;
	int GetPoseFlag = -99;
	int robotMode = -1;

	float takeImagePose[6] = { 350.5193, -142.8119, 686.0914, 87.4092, -56.7929, 92.0275};
	//float takeImagePose[6] = { 492.150,-186.178,817.334,-131.125,-85.637,-50.755 };
	double medianPose[6] = { -47.085,398.590,214.495,15.737,5.326,-179.678 };
	float medianJoint[6] = { 110.1376,22.0983,-98.4244,-3.0853,85.1501,3.5768};
	float medianReturnJoint[6] = { -4.134,46.467,-124.561,68.086,89.965,-4.877 };
	float StandbyPostureJoint[6] = { 86.4, 3.049, -92.381, 0.41, 92.171, 2.615 };
	vector<float> thePose;
	//float thePose[6] = { 0 };
	int InverseSolution = 99;

	double xoffset = 0;
	double yoffset = 0;
	double zoffset = 0;
};



#endif // ROBOT_H
