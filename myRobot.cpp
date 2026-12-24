#include "myRobot.h"
#include"global.h"
#include "mySignal.h"
#include "myini.h"
extern threadQueue<std::vector<char>> robotTcpRecvQueue;
extern threadQueue<std::string> moveTcpWriteQueue;
extern threadQueue<std::string> setupTcpWriteQueue;


#if 0
myrobot::myrobot()
{
	robot = new FRRobot();
}

myrobot::~myrobot()
{
	delete robot;
}

int myrobot::connect(char* ip)
{
	return (*robot).RPC(ip);
}

void myrobot::reset()
{
	double resetJoint[] = { 14.157, -84.799, 144.827, -122.669, -104.759, -47.855 };
	JointPos j;
	robot->GetActualJointPosDegree(0, &j);
	for (int i = 0; i < 6; ++i)
	{
		int state = j.jPos[i] - resetJoint[i];
		int error_tt;
		if (state > 0)
		{
			error_tt = robot->StartJOG(0, i + 1, 0, 20, 20, state);
		}
		else
		{
			error_tt = robot->StartJOG(0, i + 1, 1, 20, 20, -state);
		}
		int sd = 0;
		robot->WaitMs(10000);
	}
	//robot->StopJOG()
	/*
	JointPos j;
	DescPose desc_pose, offset;
	ExaxisPos epos;
	//j = {-10.845, -78.743,85.222,-45.952,97.006,1.783};
	robot->GetActualJointPosDegree(0, &j);
	desc_pose.tran.x = -590.249;
	desc_pose.tran.y = -227.728;
	desc_pose.tran.z = 490.289;
	desc_pose.rpy.rx = -157.598;
	desc_pose.rpy.ry = 21.745;
	desc_pose.rpy.rz = 80.641;
	//j.jPos[0] += 20;
	desc_pose.tran.x = 100;
	desc_pose.tran.y = 0;
	desc_pose.tran.z = 0;
	desc_pose.rpy.rx = 0;
	desc_pose.rpy.ry = 0;
	desc_pose.rpy.rz = 0;
	int err1 = robot->MoveJ(&j, &desc_pose, 0, 0, 100, 100, 1, &epos, 0, 0, &offset);
	*/

	/*
	* @param  [in] joint_pos  目标关节位置,单位deg
	* @param  [in] axisPos  外部轴位置,单位mm
	* @param  [in] acc  加速度百分比，范围[0~100],暂不开放，默认为0
	* @param  [in] vel  速度百分比，范围[0~100]，暂不开放，默认为0
	* @param  [in] cmdT  指令下发周期，单位s，建议范围[0.001~0.0016]
	* @param  [in] filterT 滤波时间，单位s，暂不开放，默认为0
	* @param  [in] gain  目标位置的比例放大器，暂不开放，默认为0
	* */
	/*
	JointPos j;
	memset(&j,0,sizeof(JointPos));
	DescPose desc_pose;
	memset(&desc_pose, 0, sizeof(DescPose));
	ExaxisPos pp;
	memset(&pp, 0, sizeof(ExaxisPos));
	int ret = robot->GetActualJointPosDegree(0, &j);
	j.jPos[0] = 20.438;
	int ress = robot->ServoJ(&j, &pp, 0,0,2,0.0,0);
	j.jPos[1] = -130.458;
	int ress = robot->ServoJ(&j, &pp, 0,0,2,0.0,0);
	j.jPos[2] = 133.605;
	ress = robot->ServoJ(&j, &pp, 0,0,2,0.0,0);
	j.jPos[3] = -82.558;
	ress = robot->ServoJ(&j, &pp, 0,0,2,0.0,0);
	j.jPos[4] = -95.076;
	ress = robot->ServoJ(&j, &pp, 0,0,2,0.0,0);
	j.jPos[5] = 33.946;
	ress = robot->ServoJ(&j, &pp, 0,0,2,0.0,0);
	ret = robot->GetActualJointPosDegree(0, &j);
	*/

}


void myrobot::setPose(double pose[])
{
	DescPose desc_pos1;
	memset(&desc_pos1, 0, sizeof(DescPose));
	DescPose desc_TCPpos;
	int tool = 2;
	(*robot).GetActualTCPPose(tool, &desc_TCPpos);

	desc_pos1.tran.x = pose[0];
	desc_pos1.tran.y = pose[1];
	desc_pos1.tran.z = pose[2];
	desc_pos1.rpy.rz = pose[3];
	desc_pos1.rpy.ry = pose[4];
	desc_pos1.rpy.rx = pose[5];

	int user = 0;
	float vel = 100.0;
	float acc = 30.0;
	float ovl = 100.0;
	float blendT = -1.0;
	float blendT1 = 0.0;
	int config = -1;

	(*robot).SetSpeed(30);
	errno_t st = (*robot).MoveCart(&desc_pos1, tool, user, vel, acc, ovl, blendT, config);
}

void myrobot::test()
{

	JointPos joint_pos;
	memset(&joint_pos, 0, sizeof(JointPos));
	DescPose desc_pos;
	memset(&desc_pos, 0, sizeof(DescPose));
	DescPose desc_TCPpos;
	int tool = 2;
	(*robot).GetActualTCPPose(tool, &desc_TCPpos);
	int user = 0;
	float vel = 30.0;
	float acc = 30.0;
	float ovl = 100.0;
	float blendT = -1.0;
	float blendT1 = 0.0;
	int config = -1;
	desc_pos.tran.x = -455.255;
	desc_pos.tran.y = -54.712;
	desc_pos.tran.z = 587.785;
	desc_pos.rpy.rz = 88.468;
	desc_pos.rpy.ry = -45.284;
	desc_pos.rpy.rx = -82.559;
	ExaxisPos epos;
	uint8_t search = 0;
	uint8_t offset_flag = 0;
	DescPose offset_pos;
	memset(&epos, 0, sizeof(ExaxisPos));
	memset(&offset_pos, 0, sizeof(DescPose));
	errno_t st = (*robot).MoveL(&joint_pos, &desc_pos, tool, user, vel, acc, ovl, blendT, &epos, search, offset_flag, &offset_pos, 0, 10);
	int sd = 0;
}

void myrobot::getPose(double pose[])
{
	DescPose desc_TCPpos;
	(*robot).GetActualTCPPose(1, &desc_TCPpos);
	pose[0] = desc_TCPpos.tran.x;
	pose[1] = desc_TCPpos.tran.y;
	pose[2] = desc_TCPpos.tran.z;
	pose[3] = desc_TCPpos.rpy.rz;
	pose[4] = desc_TCPpos.rpy.ry;
	pose[5] = desc_TCPpos.rpy.rx;
}
#endif

TCPClient::TCPClient()
{

}

bool TCPClient::Connect(const char* ip, int port)
{
	WORD sockVersion = MAKEWORD(2, 2);
	WSADATA wsaData;
	if (WSAStartup(sockVersion, &wsaData) != 0)
	{
		return false;
	}
	clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (clientSocket == INVALID_SOCKET)
	{
		return false;
	}
	sockaddr_in clientAddr;
	clientAddr.sin_family = AF_INET;
	clientAddr.sin_port = htons(port);
	clientAddr.sin_addr.S_un.S_addr = inet_addr(ip);
	if (connect(clientSocket, (sockaddr*)&clientAddr, sizeof(sockaddr_in)) == SOCKET_ERROR)
	{
		closesocket(clientSocket);
		return false;
	}
	return true;
}

bool TCPClient::isconnect()
{
	
	return 0;
}


int TCPClient::Send(char* data, int len)
{
	if (clientSocket == 0)
	{
		return false;
	}
	//int len = strlen(data);
	//return send(clientSocket, data, 12, 0);
	return send(clientSocket, data, len, 0);
}

bool TCPClient::Recv(char data[200])
{
	if (clientSocket == 0)
	{
		return false;
	}
	int ret = recv(clientSocket, data, 200, 0);
	//printf("%s\n", data);
	if (ret != -1)
	{

		//for (int i = 0; i < 21; i++)
		//{
		//	vc.push_back()
		//}
		return true;
	}
	return false;
}

bool TCPClient::checkConnectStatue()
{
	//需要等断连2小时后才能响应
	int keepAlive = 1; // 启用SO_KEEPALIVE  
	int ss = setsockopt(clientSocket, SOL_SOCKET, SO_KEEPALIVE, (char*)&keepAlive, sizeof(keepAlive));
	if (ss == SOCKET_ERROR) {
		int error = WSAGetLastError();
		// 处理错误...  
	}
	return true;
}

void TCPClient::close()
{
	if (clientSocket != INVALID_SOCKET)
	{
		closesocket(clientSocket);
	}
}

TCPClient::~TCPClient()
{
	if (clientSocket != INVALID_SOCKET)
	{
		closesocket(clientSocket);
	}
}

myrobot::myrobot()
{
	currentArmPose = vector<float>(6,0);
	currentJoint = vector<float>(6, 0);
	thePose = vector<float>(6, 0);
	string num = read_ini("./config.ini", "theNum", "num");
	if (num != "")
	{
		this->nowNum = std::atoi(num.c_str());
	}
	//takeImagePose = vector<float>(6){ -181.879,475.415,715.521,-159.358,-80.699,70.046 };
	//vector<float> medianPose[6] = { -47.085,398.590,214.495,15.737,5.326,-179.678 };
}
/**/
bool myrobot::connect()
{
	//return setUpClient.Connect("192.168.3.22", 777) && moveClient.Connect("192.168.3.22", 888);;
	//bool sf = setUpClient.Connect("192.168.5.1", 30003);
	return moveClient.Connect("192.168.5.1", 29999) && monitorClient.Connect("192.168.5.1", 30006);
}


void myrobot::enableRobot()
{
	string insenableRobot = "enableRobot(0,0,200,1)";
	moveTcpWriteQueue.push(insenableRobot);
}

void myrobot::enableRobotPrepare()
{
	string RequestControl = "RequestControl()";
	moveTcpWriteQueue.push(RequestControl);
	string RobotMode = "RobotMode()";
	moveTcpWriteQueue.push(RobotMode);
	string SetBackDistance = "SetBackDistance(50)";
	moveTcpWriteQueue.push(SetBackDistance);
	if (connectStatus)
	{
		bool result = waitflag([&] 
								{	
									if (enableFlag != -99)
									{
										return false;
									}
									else
									{
										return true;
									}
								}, 5);
		if (result == false)
		{
			emit signalClass::instance()->signalSetText("超时", InfoLevel::Error);
		}
		else
		{
			for (int i = 0; i < 10; i++)
			{
				//Sleep(1000);
				emit signalClass::instance()->signalSetPrepareNum(40 + 6 * (i + 1));
			}
			string insenableRobot = "enableRobot(0,0,200,1)";
			moveTcpWriteQueue.push(insenableRobot);
			string tcpspeed = "TCPSpeed(2000)";
			//moveTcpWriteQueue.push(tcpspeed);
		}
	}

}

void myrobot::SetGlobalMotionSpeedRatio(int ratio)
{
	char buf[30] = "";
	sprintf_s(buf, "SpeedFactor(%d)", ratio);
	setUpClient.Send(buf,strlen(buf));
}

void myrobot::getPose(int user, int tool)
{
	char buf[30] = "";
	sprintf_s(buf, "GetPose()");
	string str = buf;
	setupTcpWriteQueue.push(str);
	//setUpClient.Send(buf);
}

void myrobot::setJoint(float joint[6])
{
	char buf[100] = "";
	sprintf_s(buf, "movj(joint={%f,%f,%f,%f,%f,%f})", joint[0], joint[1], joint[2], joint[3], joint[4], joint[5]);
	string str = buf;
	moveTcpWriteQueue.push(str);
}

void myrobot::robotStop()
{
	char buf[] = "stop()";
	int sd = moveClient.Send(buf, strlen(buf));

}

void myrobot::moveL(double pose[6])
{
	char buf[100] = "";
	sprintf_s(buf, "MovL(pose={%f,%f,%f,%f,%f,%f})", pose[0], pose[1], pose[2], pose[5], pose[4], pose[3]);
	string str = buf;
	moveTcpWriteQueue.push(str);
	//moveClient.Send(buf);

}

bool myrobot::recvRobotMoveCommand(char* data)
{
	return moveClient.Recv(data);
}


bool myrobot::recvRobotSetupCommand(char* data)
{
	return setUpClient.Recv(data);
}

void myrobot::closeConnect()
{
	moveClient.close();
	setUpClient.close();
}

void myrobot::toStartPose()
{
	double pose[6] = { 157.561, 148.707, 553.08, 180,0,0 };
	char buf[100] = "";
	sprintf_s(buf, "Movj(pose={%f,%f,%f,%f,%f,%f})", pose[0], pose[1], pose[2], pose[3], pose[4], pose[5]);
	moveClient.Send(buf, strlen(buf));
	moveClient.Send((char*)sync, strlen((char*)sync));

}



void myrobot::toTakeImagePose(int num)
{
	if (num == 0)
	{
		float joint[6] = { -1.6384, 39.3795, -127.8648, 89.9080, 91.4976, 3.3702 };
		//float joint[6] = { -9.083,13.895,-90.288,74.504,95.705,-0.751 };
		setJoint(joint);

		//char buf[100] = "";
		//sprintf_s(buf, "Movj(%f,%f,%f,%f,%f,%f)", takeImagePose[0], takeImagePose[1], takeImagePose[2], takeImagePose[3], takeImagePose[4], takeImagePose[5]);
		//string str = buf;
		//moveTcpWriteQueue.push(str);
	}
	else if (num == 2)
	{
		double J[6] = { 35.119,22.393,113.227,-87.251,-85.09,-0.925 };
		char buf[100] = "";
		sprintf_s(buf, "relJointMovJ(%f,%f,%f,%f,%f,%f, SpeedJ=20, AccJ=20)", J[0], J[1], J[2], J[3], J[4], J[5]);
	}
}

void myrobot::splitString(string str, vector<std::string>& splitStr)
{
	//str = "0,{},Movj(480.392000,186.871000,699.116000,-44.538000,26.211000,-151.246000);";
	istringstream iss1(str);
	string toke1;
	getline(iss1, toke1, '(');
	string result = toke1;
	istringstream iss(result);
	string toke;
	while (getline(iss, toke, ','))
	{
		splitStr.push_back(toke);
	}
}
void myrobot::splitStringpose(string str, vector<float>& splitStr)
{
	int left = str.find('{');
	int right = str.find('}');
	string newstr = str.substr(left + 1, right - 3);
	istringstream iss(newstr);
	string toke;
	int i = 0;
	while (getline(iss, toke, ','))
	{
		splitStr.at(i++) = std::stof(toke);
	}
}

void myrobot::toPlace(int number)
{
	toTakeImagePose(0);
	setJoint(medianJoint);

	char buf[100] = "";
	sprintf_s(buf, "Movj(pose={%f,%f,%f,%f,%f,%f})", placePose[number][0], placePose[number][1], placePose[number][2], placePose[number][3], placePose[number][4], placePose[number][5]);
	string str = buf;
	moveTcpWriteQueue.push(str);
}

void myrobot::setFruitDropPoint(float startPose[6], float endPose[6], int xNum, int Ynum)
{
	placePose.clear();
	float startXY[2] = { startPose[0], startPose[1] };
	float endXY[2] = { endPose[0], endPose[1] };
	float xStep = (endPose[0] - startPose[0]) / (float)xNum;
	float yStep = (endPose[1] - startPose[1]) / (float)Ynum;
	for (int i = 0; i < Ynum; i++)
	{
		for (int j = 0; j < xNum; j++)
		{
			vector<float> v(6);
			v[0] = startPose[0] + xStep * j;
			v[1] = startPose[1] + yStep * i;
			v[2] = startPose[2];
			v[3] = startPose[3];
			v[4] = startPose[4];
			v[5] = startPose[5];
			placePose.push_back(v);
		}
	}

	startx = startx;
	starty = starty;
	endx = endx;
	endy = endy;
}

void myrobot::Movj(double pose[6])
{
	char buf[100] = "";
	sprintf_s(buf, "Movj(pose={%f,%f,%f,%f,%f,%f})", pose[0], pose[1], pose[2], pose[5], pose[4], pose[3]);
	string str = buf;
	moveTcpWriteQueue.push(str);
	//setupTcpWriteQueue.push("sync()");
	//moveClient.Send(buf);
	//moveClient.Send((char*)sync);
}

void myrobot::widgetMovJ(float pose[6])
{
	char buf[100] = "";
	thePose[0] = pose[0];
	thePose[1] = pose[1];
	thePose[2] = pose[2];
	thePose[3] = pose[3];
	thePose[4] = pose[4];
	thePose[5] = pose[5];
	sprintf_s(buf, "Movj(pose={%f,%f,%f,%f,%f,%f})", pose[0], pose[1], pose[2], pose[3], pose[4], pose[5]);
	string str = buf;
	moveTcpWriteQueue.push(str);

	thread th([&]()
		{
			bool result = waitflag([&]
				{
					if (abs(currentArmPose[0] - thePose[0]) < 0.1 && abs(currentArmPose[1] - thePose[1]) < 0.1 && abs(currentArmPose[2] - thePose[2]) < 0.1)
					{
						return 1;
					}
					else
					{
						return 0;
					}
					if (robotMode == 9)
					{
						return -1;
					}
				}, 30);
			if (result != 1)
			{
				emit signalClass::instance()->theSignalCloseWait();
			}
			else if (result == 1)
			{
				emit signalClass::instance()->theSignalCloseWait();
			}
		}
	);
	th.detach();
}

int myrobot::InverseSolutionPose(double pose[6])
{
	char buf[100] = "";
	sprintf_s(buf, "InverseKin(%f,%f,%f,%f,%f,%f)", pose[0], pose[1], pose[2], pose[5], pose[4], pose[3]);
	string str = buf;
	moveTcpWriteQueue.push(str);
	while (1)
	{
		Sleep(10);
		if (InverseSolution != 99)
		{
			int result = InverseSolution;
			InverseSolution = 99;
			cout << "result " << result << endl;
			return result;
		}
	}

}


void myrobot::ClearError()
{
	char buf[100] = "ClearError()";
	moveClient.Send(buf, strlen(buf));
	char insenableRobot[] = "enableRobot(0,0,200,1)";
	moveClient.Send(insenableRobot, strlen(insenableRobot));
}

void myrobot::setDrag(bool st)
{
	if (st)
	{
		char buf[100] = "StartDrag()";
		moveClient.Send(buf, strlen(buf));
	}
	else
	{
		char buf[100] = "StopDrag()";
		moveClient.Send(buf, strlen(buf));
	}
}

void myrobot::moveJog(int flag)
{
	string jog;
	switch (flag)
	{
	case 0:
		jog = "J1-";
		break;
	case 1:
		jog = "J1+";
		break;
	case 2:
		jog = "J2-";
		break;
	case 3:
		jog = "J2+";
		break;
	case 4:
		jog = "J3-";
		break;
	case 5:
		jog = "J3+";
		break;
	case 6:
		jog = "J4-";
		break;
	case 7:
		jog = "J4+";
		break;
	case 8:
		jog = "J5-";
		break;
	case 9:
		jog = "J5+";
		break;
	case 10:
		jog = "J6-";
		break;
	case 11:
		jog = "J6+";
		break;
	default:
		break;
	}
	char buf[100] = {};
	sprintf_s(buf, "MoveJog(%s)", jog.c_str());
	string fffg = string(buf);
	//setUpClient.Send(buf, strlen(buf));
	moveClient.Send(buf, strlen(buf));
}

void myrobot::stopMoveJog()
{
	char buf[100] = "MoveJog()";
	moveClient.Send(buf, strlen(buf));
}

void myrobot::setUserTool()
{
	char user[] = "user(0)";
	char tool[] = "tool(1)";
	setUpClient.Send(user, strlen(user));
	setUpClient.Send(tool, strlen(tool));
}

chargeClass::chargeClass()
{

}

chargeClass::~chargeClass()
{

}

bool chargeClass::connect()
{
	//if(client.)
	st = client.Connect("192.168.1.8", 502);
	return st;
	//return client.Connect("192.168.4.1", 502);
}

void chargeClass::startCharge()
{
	if (st == true)
	{
		int st = client.Send(chargeOUT, 12);
	}
}

void chargeClass::stopCharge()
{
	if (st == true)
	{
		int st = client.Send(chargeIN, 12);
	}
}

void chargeClass::getStatus()
{
	if (st == true)
	{
		//bool ss = client.
		client.Send(chargeSTATUS, 12);
		Sleep(100);
		char sss[200] = {};
		client.Recv(sss);
		status = sss[12];
	}
}



myrobot::~myrobot()
{

}


