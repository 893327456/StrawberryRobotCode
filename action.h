#ifndef ACTION_H
#define ACTION_H

//#include "camera/3DCamera.h"
//#include "omp.h"
#include <thread>
#include "myCalculation.h"
//#include "mylog.h"
#include "myRobot.h"
#include "mySerialport.h"
#include "mythread.h"
//#include "mySignal.h"
#include "myCalculation.h"
#include "3DCameraInterFace.h"

#define KEY_ESC 27
#define KEY_R 82
#define KEY_r 114
#define WIDTH 1280
#define HEIGHT 720


struct SYSPose
{
    double x;
    double y;
    double z;
    double rz;
    double ry;
    double rx;
};

class controlAction : public QObject
{
	Q_OBJECT
public:
	controlAction();						
	~controlAction();
	void SystemPrepare();					//机器人上电，使能，初始化，启动所有线程,加载地图站点信息

	void SystemInitialize();				//系统初始化。包括（清除所有数据队列，重新建立所有线程，重新建立所有连接，所有成员类参数清零，机器人动作回零,清除报警）

	void SystemStart();						//系统启动。机器人回零点，

	void SystemStop();						//系统暂停。AGV任务清空。上层操作包括（机器人急停,下使能，结果队列清零）
	
    void SystemENDING();                    //采摘满框，去卸货点
    bool cameraStatus = false;

	void agvChangeMode(int m);
	void agvforward();
	void agvforwardStop();
	void agvretreat();
	void agvretreatStop();
	void agvleftRotate();
	void agvleftRotateStop();
	void agvrightRotate();
	void agvrightRotateStop();

	void agvROSStop();
	void agvROSRun();
	void agvP2P(int stationID);
//private:
	calculation cal;
	myrobot mr;
	newSerialPort sp;
	mythread th;
	CameraInterface ci;
	jiaZhuaAction ja;
	chargeClass chc;
	httplib::Client *client;
	int actionID = 0;

    int maturityLevel = 0;
    int sizeLevel = 0;
    int chooseModel = 0;
};




#if 0
class AGVAction
{
public:
    AGVAction();
    bool connect();             //agv串口连接

    void goChargingPosition();  //移动到充电位置

    void setBIZHANG();          //避障功能开启
    int getBatteryPower();     //获取当前剩余电量
    void getCurrentAGVPos();    //获取当前AGV位置
    void getAGVTaskStatus();    //获取当前当前任务状态
    void AGVStartup();          //AGV启动
    void AGVStop();             //AGV停止
    void setPlatformMove();     //控制平台移动
    void getAGVOperaStatus();   //获得AGV运行状态  （什么是运行状态？走或停？）
    void setAGVTask();          //设定动作流
private:
    serialPort sp;
};


class CameraAction
{
public:
    CameraAction();
    double getCamAngle();       //获得相机角度
    void snapStart();
    void snapStop();
    void snap();
    void initCamera();
    //double Snap();

private:
    std::shared_ptr<ob::Config> config;
    ob::Pipeline pipeline;
    ob::PointCloudFilter pointCloud;
};


class RobotAction
{
public:
    RobotAction();
    bool connect(char *ip);
    void doScan();                                      //按照设定轨迹扫描
    void moveStorgeLocation();                          //移动到放果位姿
    void moveGrapPosition(int grapid);      //移动到夹取位姿
    void moveMedianPosition(int grapid);    //移动到中间点
    void reset();                                       //机器人复位
    void moveImageingPose(int id);                      //移动到第几号拍照位置
    void calPose(double TargetXYZ_Cam[], SYSPose &outXYZ, SYSPose &outMedianXYZ);
    void calNPose(std::vector<CameraPose> cameraPose);
    void clear();
private:
      myrobot m_robot;
      calculation m_calculation;
      bool isConnected;
      double tcpOffset[3] = {0,0,-40};                     //实际夹取位置在TCP标定往Z负方向移动10mm
      double imagePose[1][6] = {{-422.328, -1.687, 689.638, 88.468, -45.285, -82.559}};
      double storgePose[6] = {-218.665, -3.109, 1128.759, 42.841, -33.958, -53.184};
      //double TargetXYZ_Arm[6] = {0};
      //double TargetXYZ_MedianArm[6] = {0};
      double currentPose[6] ={0};
      std::vector<SYSPose> TargetXYZ_Arm;
      std::vector<SYSPose> TargetXYZ_MedianArm;
};
#endif


#endif // ACTION_H
