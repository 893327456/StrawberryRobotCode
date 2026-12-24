#pragma once
#include <QObject>
#include <string>
#include <iostream>
#include <opencv2/opencv.hpp>

enum InfoLevel
{
	Normal,
	Error
};

//全局信号类，所有的信号在这个类里定义，可全局调度。
class signalClass : public QObject
{
	Q_OBJECT
public:
	signalClass();
	~signalClass();

	static signalClass* instance() {
		static signalClass instance;
		return &instance;
	}


signals:
	void updateMainWidget();

	void signalSetPrepareText(std::string text);
	void signalSetPrepareNum(int num);

	void signalSetText(std::string text, InfoLevel info);
	void signalGetPose(int id);
	void signalClearAlarm();
	void signalStartSystem();
	void signalStopSystem();

	void signalchangeAGVMode(int mode);
	void signalforward();
	void signalforwardStop();
	void signalretreat();
	void signalretreatStop();
	void signalleftRotate();
	void signalleftRotateStop();
	void signalrightRotate();
	void signalrightRotateStop();
	void signalgetStationID(int id);
	void signalAGVMoveStation(int id);
	void signalAGVROSStop();
	void signalMoveJ(float pose[6]);
	void signalRobotEnable();
	void signalRobotSetJoint(QList<float> Joint);
	void signalChangeTask(int t);
	void signalSetCaiZhaiWidgetImage(cv::Mat image);
	void signalSetXYZOffset(QList<double> XYZOffset);
	void sigalSetTaskID(QList<float> q);
	void sigalSetSizeMaturityLevel();
	void signalSetEndIndex(int index);
	//void signalSetText1(std::string text, InfoLevel info);
	void Battery(int s);

	void theSignalSetDragStatus(bool Status);
	void theSignalSetImage(cv::Mat image);
	void theSignalSetPose(QList<float> pose, int id);
	void theSignalSetTaskStatus(int s);
	void theSignalCloseWait();
	void theSignalSetCurrentPose(QList<float> pose);
	void theSignalSetCurrentJoint(QList<float> Joint);
	void theSignalSetCurrentRobotMode(std::string RobotMode);
	void theSignalSetSum(int sum);
	void theSiganlStop();
	void theSiganlSetTask(int t, int s);
	void theSignalGetCarPos(double x, double y, double angle);
	void theSignalXieHuo();
	void theSignalShowContinueWidget();
	void theSignalOpenJiaZhua();
};



