#include "action.h"
#include "global.h"
#include"mySignal.h"
#include "json.hpp"
extern signalClass m_signalClass;
extern bool startWorkFlag;
extern threadQueue<vector<int>> writeSerialQueue;
extern string flowStart;
extern int usedWidget;
extern int globalNowStation;
//extern queue<vector<int>> writeSerialQueue;
//extern sdsdClass testaa;

void callBackImage(const cv::Mat& frame, void* userData)
{
	if (frame.empty())
		return;
	cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);
	if (usedWidget == 0)
	{
		emit signalClass::instance()->theSignalSetImage(frame);
	}
	else if (usedWidget == 1)
	{
		emit signalClass::instance()->signalSetCaiZhaiWidgetImage(frame);
	}
}


controlAction::controlAction()
{
	th.ptr = &sp;
	th.mrb = &mr;
	th.cameraHandle = &ci;
	client = new httplib::Client(("http://10.42.0.1"));
	th.httpClient = client;
}

controlAction::~controlAction()
{
	th.endAllThread();
	sp.Close();
	mr.closeConnect();
	delete client;
}

void controlAction::SystemPrepare() 
{
	auto serialStatus = sp.Connect("COM3", 115200);
	emit signalClass::instance()->signalSetPrepareText("连接串口...");
	emit signalClass::instance()->signalSetPrepareText("线程启动...");
	emit signalClass::instance()->signalSetPrepareNum(10);
	emit signalClass::instance()->signalSetPrepareText("连接相机...");
	ci.setCameraType(0);
	cameraStatus = ci.init();
	cv::Rect r(170, 0, 600, 480);
	ci.SetimageROI(r);
	//ci.SavePointCloud(true);
	ci.SetZrange(1, 700);
	ci.SetEyetohandparams(cal.calculationPose, cal.eye2Arm);
	//ci.Setstrawsizethreshold(40);
	int userData = 0;
	ci.registerFrameCallback(callBackImage, &userData);
	chc.connect();
	//if (chc.connect())
	//if(chc.connect())
	//{
	//	//th.chargeC = &chc;
	//}
	//else
	//{
	//	emit signalClass::instance()->signalSetText("充电桩连接失败", InfoLevel::Error);
	//}
	th.chargeC = &chc;

	//ci.Settimeoutvalue(1);
	if (serialStatus)
	{
		th.ptr = &sp;
	}
	else
	{
		emit signalClass::instance()->signalSetText("串口连接失败", InfoLevel::Error);
	}
	auto jaStatus = ja.connect();
	if (jaStatus)
	{
		ja.jzInit();
		th.jza = &ja;
		//ja.close();
		ja.open();
	}
	else
	{
		emit signalClass::instance()->signalSetText("夹爪连接失败", InfoLevel::Error);
	}
	if (!cameraStatus)
	{
		emit signalClass::instance()->signalSetText("相机连接失败", InfoLevel::Error);
		//sp.pwrite(cameraConnectError, 8);
		//sp.pwrite(taskFlowStart, 8);
	}
	emit signalClass::instance()->signalSetPrepareNum(20);
	emit signalClass::instance()->signalSetPrepareText("连接机器人...");
	emit signalClass::instance()->signalSetPrepareNum(30);
	//DWORD lastTime = ::GetTickCount(); //获取毫秒级数目
	//Sleep(2000);
	//long nowtime = ::GetTickCount();
	//long cha = nowtime - lastTime;
	th.initThread();//线程初始化在连接后面
	if (mr.connect())
	{
		emit signalClass::instance()->signalSetPrepareText("连接机器人成功");
		mr.connectStatus = true;
	}
	else
	{
		emit signalClass::instance()->signalSetText("机器人连接失败", InfoLevel::Error);
		emit signalClass::instance()->signalSetPrepareText("连接机器人超时");
		mr.connectStatus = false;
	}


	if (mr.connectStatus == true)
	{
		emit signalClass::instance()->signalSetPrepareNum(40);
		emit signalClass::instance()->signalSetPrepareText("使能机器人...");
		mr.enableRobotPrepare();
	}
	else
	{
		emit signalClass::instance()->signalSetPrepareNum(100);
	}
	emit signalClass::instance()->updateMainWidget();
}

void controlAction::SystemInitialize()
{
	while (recvQueue.size() != 0)
	{
		recvQueue.pop();
	}
	while (moveTcpRecvQueue.size() != 0)
	{
		moveTcpRecvQueue.pop();
	}
	while (setupTcpRecvQueue.size() != 0)
	{
		setupTcpRecvQueue.pop();
	}
	sp.Close();
	mr.closeConnect();
	auto status = sp.Connect("COM7", 115200);
	//signalClass::instance()->signalPrepareProgress(10, string text);
	//emit signalClass::instance()->signalSetText("连接串口状态" + std::to_string(status));
	//signalSetText("连接串口状态"+std::to_string(status));
	//status = mr.connect();
	emit signalClass::instance()->signalSetText("连接机器人状态" + std::to_string(status), InfoLevel::Normal);
	//signalSetText("连接机器人状态" + std::to_string(status));
	th.endAllThread();
	th.initThread();
	emit signalClass::instance()->signalSetText("初始化线程" + std::to_string(status), InfoLevel::Normal);
	//signalSetText("初始化线程");
	th.PauseAllThread();
	emit signalClass::instance()->signalSetText("挂起线程" + std::to_string(status), InfoLevel::Normal);
	//signalSetText("挂起线程");
}

void controlAction::SystemStart()
{
	emit signalClass::instance()->sigalSetSizeMaturityLevel();
	ci.Setstrawsizethreshold(0,999999,sizeLevel);
	ci.SetModelType(chooseModel);
	ci.SetcaptureType(0);
	th.recoverThread();
	th.startAction = true;
	emit signalClass::instance()->signalSetText("采摘启动", InfoLevel::Normal);
	return;
}

void controlAction::SystemStop()
{
	//采摘停止

	while(th.actionIDVec.size() != 0)
	{
		th.actionIDVec.pop();
	}
	startWorkFlag = false;		//机器人运动，相机，小车任务暂停
	client->Post("/public/api/pub_cancel_task");
	mr.robotStop();				//机器人停止
	//充电停止
	th.Chargeinstruction = false;
	chc.stopCharge();
	ci.Capturepause();
	Sleep(500);
	th.killThread();
	emit signalClass::instance()->signalSetText("停止", InfoLevel::Normal);
	/*
	if (actionID == 0)
	{
		th.killThread();
		ci.Capturepause();
		startWorkFlag = false;		//机器人运动，相机，小车任务暂停
		client->Post("/public/api/pub_cancel_task");
		mr.robotStop();				//机器人停止
		emit signalClass::instance()->signalSetText("采摘停止", InfoLevel::Normal);
	}
	else if (actionID == 1)
	{
		th.Chargeinstruction = false;
		chc.stopCharge();
		//writeSerialQueue.push(closeChargeIO);
		emit signalClass::instance()->signalSetText("充电停止", InfoLevel::Normal);
	}
	*/
}

void controlAction::SystemENDING()
{
	th.killThread();
	ci.Capturepause();
	startWorkFlag = false;		//机器人运动，相机，小车任务暂停
	client->Post("/public/api/pub_cancel_task");
	Sleep(500);
	client->Post("/public/api/pub_task", start, "application/json");
	Sleep(500);
	client->Post("/public/api/pub_task", xiehuoTask, "application/json");
	emit signalClass::instance()->signalSetText("去卸货点", InfoLevel::Normal);
}

void controlAction::agvChangeMode(int m)
{
	//77 = ros 88 = hand
	if (m == 77)
	{
		writeSerialQueue.push(changeROSMode);
		//sp.pwrite(changeROSMode, 8);
	}
	else
	{
		writeSerialQueue.push(changeHandMode);
		//sp.pwrite(changeHandMode, 8);
	}
}

void controlAction::agvforward()
{
	writeSerialQueue.push(toforward);
	//sp.pwrite(toforward, 8);
}

void controlAction::agvforwardStop()
{
	writeSerialQueue.push(forwardStop);
	//sp.pwrite(forwardStop, 8);
}

void controlAction::agvretreat()
{
	writeSerialQueue.push(retreat);
	//sp.pwrite(retreat, 8);
}

void controlAction::agvretreatStop()
{
	writeSerialQueue.push(retreatStop);
	//sp.pwrite(retreatStop, 8);
}

void controlAction::agvleftRotate()
{
	writeSerialQueue.push(leftRotate);
	//sp.pwrite(leftRotate, 8);
}

void controlAction::agvleftRotateStop()
{
	writeSerialQueue.push(leftRotateStop);
	//sp.pwrite(leftRotateStop, 8);
}

void controlAction::agvrightRotate()
{
	writeSerialQueue.push(rightRotate);
	//sp.pwrite(rightRotate, 8);
}

void controlAction::agvrightRotateStop()
{
	writeSerialQueue.push(rightRotateStop);
	//sp.pwrite(rightRotateStop, 8);
}

void controlAction::agvROSStop()
{
	client->Post("/public/api/pub_cancel_task");
	//writeSerialQueue.push(taskFlowStop);
	//sp.pwrite(rightRotateStop, 8);
}

void controlAction::agvP2P(int stationID)
{
	movePointStation[5] = stationID;

	string text = std::to_string(stationID);
	std::string body = R"({
		"task_id": 3,
			"task_name": "33",
			"direction": 0,
			"steps": [
				{
					"step_id": 1,
					"action_type": "voice",
					"parameters": "{\"text\":\"OK\"}"
				},
				{
					"step_id": 2,
					"action_type": "speed_low"
				},
				{
					"step_id": 3,
					"action_type": "straight_mode"
				},
			    {
					"step_id": 4,
					"action_type": "move_to_node",
					"parameters": "{\"node_id\":)" + text +R"(}"
			    }
			]
		})";
	auto res12 = client->Post("/public/api/pub_task", body, "application/json");
	//writeSerialQueue.push(movePointStation);
	//sp.pwrite(movePointStation, 8);
	//Sleep(50);
	//writeSerialQueue.push(taskFlowRun);
	//sp.pwrite(taskFlowRun, 8);
}




void controlAction::agvROSRun()
{

}



#if 0
AGVAction::AGVAction()
{

}

bool AGVAction::connect()
{
    return sp.connect("ttyUSB0", 115200);
}

int AGVAction::getBatteryPower()
{
    //01 03 02 FF 00 01 B5 82

    sp.pwrite(AVGCommand::BatteryPower, 8);
    int readarray[] = {0};
    sp.pread(readarray);
    int a = 0;
}



RobotAction::RobotAction()
{
    isConnected = false;
}

bool RobotAction::connect(char *ip)
{
    if(m_robot.connect(ip))
    {
        isConnected = true;
    }
    else
    {
        isConnected = false;
    }

    return isConnected;
}


void RobotAction::doScan()
{


}


void RobotAction::moveStorgeLocation()
{
    m_robot.setPose(storgePose);
}

void RobotAction::calPose(double TargetXYZ_Cam[], SYSPose &outXYZ, SYSPose &outMedianXYZ)
{
    //m_robot.getPose(currentPose);
    double pose[] = {currentPose[3], currentPose[4], currentPose[5]};
    double currentXYZ_Arm[] = {currentPose[0], currentPose[1],currentPose[2], currentPose[3], currentPose[4], currentPose[5]};
    double out_xyzArm[6] = {0,0,0,currentPose[3],currentPose[4],currentPose[5]};
    m_calculation.xyzCamToArm(currentXYZ_Arm, TargetXYZ_Cam, out_xyzArm);
    double offsetout[3] = {0};
    m_calculation.calToolOffset(tcpOffset, pose, offsetout);
    out_xyzArm[0] -= offsetout[0];
    out_xyzArm[1] -= offsetout[1];
    out_xyzArm[2] -= offsetout[2];
    SYSPose p1;
    p1.x = out_xyzArm[0];p1.y = out_xyzArm[1];p1.z = out_xyzArm[2];p1.rz = out_xyzArm[3];p1.ry = out_xyzArm[4];p1.rx = out_xyzArm[5];
    outXYZ = p1;
    double out_XYZ_MedianArm[6] = {out_xyzArm[0],out_xyzArm[1],out_xyzArm[2],out_xyzArm[3],out_xyzArm[4],out_xyzArm[5]};
    double pauseLen[] = {0,0,-270};
    double offsetout1[3] = {0};
    m_calculation.calToolOffset(pauseLen, pose, offsetout1);
    out_XYZ_MedianArm[0] += offsetout1[0];
    out_XYZ_MedianArm[1] += offsetout1[1];
    out_XYZ_MedianArm[2] += offsetout1[2];
    SYSPose p2;
    p2.x = out_XYZ_MedianArm[0];p2.y = out_XYZ_MedianArm[1];p2.z = out_XYZ_MedianArm[2];p2.rz = out_XYZ_MedianArm[3];p2.ry = out_XYZ_MedianArm[4];p2.rx = out_XYZ_MedianArm[5];
    outMedianXYZ = p2;
}

void RobotAction::calNPose(std::vector<CameraPose> cameraPose)
{
        m_robot.getPose(currentPose);
    for(int i = 0;i < cameraPose.size();i++)
    {
       // myLog::WriteLog( std::to_string(cameraPose[i].poes.x) + " " + std::to_string(cameraPose[i].poes.y) + " " + std::to_string(cameraPose[i].poes.z));

        double TargetXYZ_Cam[3] = {};
        TargetXYZ_Cam[0] = cameraPose[i].poes.x;
        TargetXYZ_Cam[1] = cameraPose[i].poes.y;
        TargetXYZ_Cam[2] = cameraPose[i].poes.z;
        SYSPose outXYZ, outMedianXYZ;
        calPose(TargetXYZ_Cam, outXYZ, outMedianXYZ);
        TargetXYZ_Arm.push_back(outXYZ);
        TargetXYZ_MedianArm.push_back(outMedianXYZ);
       // myLog::WriteLog(std::to_string(outXYZ.x) + " " + std::to_string(outXYZ.y) + " " + std::to_string(outXYZ.z));

    }

}


void RobotAction::moveMedianPosition(int grapid)
{
    double xyzpose[] = {TargetXYZ_MedianArm[grapid].x, TargetXYZ_MedianArm[grapid].y, TargetXYZ_MedianArm[grapid].z, TargetXYZ_MedianArm[grapid].rz, TargetXYZ_MedianArm[grapid].ry, TargetXYZ_MedianArm[grapid].rx};
    m_robot.setPose(xyzpose);
}



void RobotAction::moveGrapPosition(int grapid)
{
    double xyzpose[] = {TargetXYZ_Arm[grapid].x, TargetXYZ_Arm[grapid].y, TargetXYZ_Arm[grapid].z, TargetXYZ_Arm[grapid].rz, TargetXYZ_Arm[grapid].ry, TargetXYZ_Arm[grapid].rx};
    m_robot.setPose(xyzpose);
    std::cout << "robot_x:" << xyzpose[0]<< "robot_y:" << xyzpose[1]<< "robot_z:" << xyzpose[2]<< std::endl;
    int a = 0;
}

void RobotAction::clear()
{
    TargetXYZ_Arm.clear();
    TargetXYZ_MedianArm.clear();
}

void RobotAction::reset()
{
    m_robot.reset();


}


void RobotAction::moveImageingPose(int id)
{
    double pose[6] = {0};
    for(int i = 0;i < 6;i++)
    {
       pose[i] = imagePose[id][i];
    }
    m_robot.setPose(pose);
}
#endif








