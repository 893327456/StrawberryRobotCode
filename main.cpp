#include <QtCore/QCoreApplication>
#include "myWidget.h"
#include "widgetAction.h"
#include "newWidget.h"
#include "robotWidget.h"

#include "3DCameraInterFace.h"
#include "myini.h"
#include "agvWidget.h"
#include <queue>
#include "global.h"
#include <regex>





bool startWorkFlag = false;
int mainss = 0;
int usedWidget = 0;
int globalNowStation = -1;

threadQueue<std::string> moveTcpWriteQueue;
threadQueue<std::string> setupTcpWriteQueue;
threadQueue<vector<int>> writeSerialQueue;

//queue<std::string> moveTcpWriteQueue;
//queue<std::string> setupTcpWriteQueue;
//queue<vector<int>> writeSerialQueue;


void splitString(string str, vector<std::string>& splitStr)
{
	str = "0,{},Movj(480.392000,186.871000,699.116000,-44.538000,26.211000,-151.246000);";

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

void splitStringpose(string str, vector<float>& splitStr)
{
	int left = str.find('{');
	int right = str.find('}');
	string newstr = str.substr(left+1, right-3);
	istringstream iss(newstr);
	string toke;
	while (getline(iss, toke, ','))
	{
		splitStr.push_back(std::stof(toke));
	}
}

void test(const cv::Mat& frame, void* userData)
{
	if (frame.empty())
		return;
	cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);
	emit signalClass::instance()->theSignalSetImage(frame);
}

void threadt()
{
	CameraInterface ci;
	ci.setCameraType(0);
	bool sdd = ci.init();
}





#define PRINTF_INFO(fmt, ...) \
    do { \
        char buf[1024]; \
        snprintf(buf, sizeof(buf), "[%s:%d] " fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__); \
        SELogger::getLogger().info(buf); \
    } while (0)



int main(int argc, char *argv[])
{
	//vector<int> BatteryPower = { 0x01, 0x03, 0x02, 0xFF, 0x00, 0x01, 0xB5, 0x82 };
	//vector<int> teet = { 0x01, 0x03, 0x02, 0xFF, 0x00, 0x01, 0xB5, 0x82 };
	//if (teet == BatteryPower)
	//{
	//	cout << "aa" << endl;
	//	int a = 0;
	//}
	//newSerialPort* ptr;
	//ptr->Connect("COM10", 115200);
	//char arr[20] = { 0 };
	//int len = 0;
	////Sleep(50);
	//bool st = ptr->pread(arr, 2000, len);

	string aa = "{11}";
	aa.find('{');
	string bb = aa.substr(aa.find('{')+1, aa.find('}')-1);
	clock_t lastTime = clock();
	calculation cal;
	double currentPoseInArm[6] = { 671.527, -142.787, 604.922, 103.76, -55.1773, 95.5723 };
	double xyzInCarmera[3] = { -6.55931,93.0465,569.081 };
	double xyzResult[3] = {0};
	cal.xyzCamToArm(currentPoseInArm, xyzInCarmera, xyzResult);
	clock_t nowTime = clock();
	double execution_time = (double)(nowTime - lastTime) / CLOCKS_PER_SEC;
	SetConsoleOutputCP(CP_UTF8);
	QApplication app(argc, argv);
	qRegisterMetaType<std::string>("std::string");
	qRegisterMetaType<cv::Mat>("cv::Mat");
	qRegisterMetaType<InfoLevel>("InfoLevel");
	qRegisterMetaType<QList<float>>("QList<float>");
	//CameraInterface ci;
	//ci.setCameraType(0);
	//ci.init();
	//cv::Rect r(170, 0, 600, 480);
	//ci.SetimageROI(r);
	//ci.SavePointCloud(true);
	//ci.SetZrange(1, 700);
	//ci.Settimeoutvalue(99999);
	//ci.Capturecontinue();
	//bool enableStemCheck = 1;
	//StrawCapturePose pickingPose1;
	//std::vector <StrawCapturePose> cameraPose1;
	//ci.captureMediaImg(pickingPose1, cameraPose1, enableStemCheck);

	widgetAction wa;


    return app.exec();
}
