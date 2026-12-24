#include "mythread.h"
#include "global.h"
#include "mysignal.h"
#include "myini.h"
//extern bool threadStartFlag;
//extern std::queue<std::vector<int>> recvQueue;

extern threadQueue<std::string> moveTcpWriteQueue;
extern threadQueue<std::string> setupTcpWriteQueue;
extern threadQueue<vector<int>> writeSerialQueue;
extern bool threadStartFlag;
extern bool startWorkFlag;
extern int globalNowStation;

mythread::mythread()
{
	//ptr = new newSerialPort();
}

void mythread::startAllThread()
{
	//recvSerialThread.detach();

}

void mythread::endAllThread()
{
	/*
	joinable()也是std::thread类的一个成员函数，它用于检查线程对象是否代表了一个执行中的线程。
	如果线程对象是可连接的，即它代表了一个尚未结束的线程，joinable()返回true；否则，返回false。
	*/
	//TerminateThread(t.native_handle(), 0);
	//WakeAllThread();//结束之前需要唤醒所有线程
	endFlag = true;
	if (writeSerialThread.joinable())
	{
		TerminateThread(writeSerialThread.native_handle(), 0);
		writeSerialThread.join();
	}
	if (readTcpThread.joinable())
	{
		TerminateThread(readTcpThread.native_handle(), 0);
		readTcpThread.join();
	}

	if (pickRunThread.joinable())
	{
		TerminateThread(pickRunThread.native_handle(), 0);
		pickRunThread.join();
	}
	if (writeTCPThread.joinable())
	{
		TerminateThread(writeTCPThread.native_handle(), 0);
		writeTCPThread.join();
	}
	if (readSetUpTcpThread.joinable())
	{
		TerminateThread(readSetUpTcpThread.native_handle(), 0);
		readSetUpTcpThread.join();
	}
	if (monitorThread.joinable())
	{
		TerminateThread(monitorThread.native_handle(), 0);
		monitorThread.join();
	}
	if (readMonitorTcpThread.joinable())
	{
		TerminateThread(readMonitorTcpThread.native_handle(), 0);
		readMonitorTcpThread.join();
	}
	if (cameraCapturePoseThread.joinable())
	{
		TerminateThread(cameraCapturePoseThread.native_handle(), 0);
		cameraCapturePoseThread.join();
	}
	if (getRobotInfoThread.joinable())
	{
		TerminateThread(getRobotInfoThread.native_handle(), 0);
		getRobotInfoThread.join();
	}
	if (monitorAGVThread.joinable())
	{
		TerminateThread(monitorAGVThread.native_handle(), 0);
		monitorAGVThread.join();
	}
	if (checkThreadStatusThread.joinable())
	{
		TerminateThread(checkThreadStatusThread.native_handle(), 0);
		checkThreadStatusThread.join();
	}
	if (getChargeStatusThread.joinable())
	{
		TerminateThread(getChargeStatusThread.native_handle(), 0);
		getChargeStatusThread.join();
	}

}

void mythread::killThread()
{
	checkObject = false;
	if (pickRunThread.joinable())
	{
		TerminateThread(pickRunThread.native_handle(), 0);
		pickRunThread.join();
	}
	if (executeActionThread.joinable())
	{
		TerminateThread(executeActionThread.native_handle(), 0);
		executeActionThread.join();
	}
	if (cameraCapturePoseThread.joinable())
	{
		TerminateThread(cameraCapturePoseThread.native_handle(), 0);
		cameraCapturePoseThread.join();
	}

}

void mythread::recoverThread()
{
	//executeActionThread
	if (pickRunThread.joinable() == false)
	{
		pickRunThread = std::thread(&mythread::pickRunTask, this);
	}
	if (cameraCapturePoseThread.joinable() == false)
	{
		cameraCapturePoseThread = std::thread(&mythread::cameraCapturePoseTask, this);
	}
	if (executeActionThread.joinable() == false)
	{
		executeActionThread = std::thread(&mythread::executeActionTask, this);
	}
}

void mythread::flagReset()
{
	robotRun = false;
	caizaiStatus = OVER;
	checkObject = false; 
	startcaizhai = false;
	pickingPose.capturePoint = PointXYZ(0, 0, 0);
	StrawCapturePose s;

	//cameraPose = StrawCapturePose(0, 0, 0);
}

void mythread::PauseAllThread()
{
	//throw std::runtime_error("sd");
	ready = false;
}

void mythread::WakeAllThread()
{
	ready = true;
	cv.notify_all();//通知所有调用此CV的线程
}

void mythread::initThread()
{
	endFlag = false;

	writeSerialThread = std::thread(&mythread::writeSerialTask, this);
	readTcpThread = std::thread(&mythread::readTcpTask, this);
	pickRunThread = std::thread(&mythread::pickRunTask, this);
	writeTCPThread = std::thread(&mythread::writeTCPTask, this);
	readSetUpTcpThread = std::thread(&mythread::readSetUpTcpTask, this);
	monitorThread = std::thread(&mythread::monitorTask, this);
	readMonitorTcpThread = std::thread(&mythread::readMonitorTcpTask, this);
	cameraCapturePoseThread = std::thread(&mythread::cameraCapturePoseTask, this);
	getRobotInfoThread = std::thread(&mythread::getRobotInfoTask, this);
	monitorAGVThread = std::thread(&mythread::monitorAGVTask, this);
	checkThreadStatusThread = std::thread(&mythread::checkThreadStatusTask, this);
	getChargeStatusThread = std::thread(&mythread::getChargeStatusTask, this);

	executeActionThread = std::thread(&mythread::executeActionTask, this);
}

void mythread::readSerialTask()
{
	return;
}

void mythread::writeSerialTask()
{
	std::unique_lock<std::mutex> lock(mtx2);
	try
	{
		int nowStationID = -1, lastStaionID = -1;
		while (true)
		{
			Sleep(50);
			if (endFlag)
			{
				break;
			}
			if (!ready)
			{
				cv.wait(lock);
			}
			else
			{
				if (writeSerialQueue.size() != 0)
				{
					vector<int> command;
					writeSerialQueue.pop_front(command);

					if (command.size() < 8)
					{
						continue;
					}

					ptr->pwrite(command, 8);
					char arr[20] = { 0 };
					int len = 0;
					//Sleep(50);
					bool st = ptr->pread(arr, 20, len);
					if (command == taskFlow)
					{
						int a = 0;
					}

					if (command == BatteryPower)
					{
						emit signalClass::instance()->Battery((int)arr[4]);
						if ((int)arr[4] < -5 && Chargeinstruction == false)
						{
							int a = (int)arr[4];
							//emit signalClass::instance()->signalStopSystem();
							//emit signalClass::instance()->signalChangeTask(1);
							//emit signalClass::instance()->signalStartSystem();
							//overWork = true;
							//执行充电任务
						}
					}
					else if (command == getTaskStatus)
					{
						cartaskStatus = (int)arr[4];
						emit signalClass::instance()->theSiganlSetTask(0, (int)arr[4]);
					}
					else if (command == checkStationID)
					{
						int nowid = (int)arr[4];
						emit signalClass::instance()->signalgetStationID(nowid);
						if (nowid == 59 && Chargeinstruction == true && chargeC->status != 3)			//充电点站点号
						{
							if (chargeC->connect())
							{
								//th.chargeC = &chc;
							}
							else
							{
								emit signalClass::instance()->signalSetText("充电桩连接失败", InfoLevel::Error);
							}
							Sleep(10000);
							chargeC->startCharge();
							Chargeinstruction = false;
							int a = 0;
						}
						if (nowid == 66 && cartaskStatus == 0 && mrb->theSum != 0)
						{
							emit signalClass::instance()->theSignalShowContinueWidget();
							mrb->theSum = 0;
						}
					}
				}
				/*
				ptr->pwrite(BatteryPower, 8);
				char arr[] = { 0 };
				int len = 0;
				Sleep(100);
				ptr->pread(arr, len);
				string ftt = arr;
				emit signalClass::instance()->Battery((int)arr[4]);
				//emit ptr->Battery((int)arr[4]);
				if ((int)arr[4] < 1)
				{
					int a = (int)arr[4];
					int dgfg = 0;
					//执行充电任务
				}
				else
				{
					int a = (int)arr[4];
					int dgfg = 0;
				}

				ptr->pwrite(getTaskStatus, 8);
				char taskarr[] = { 0 };
				int tasklen = 0;
				Sleep(5);
				ptr->pread(taskarr, tasklen);
				emit signalClass::instance()->theSignalSetTaskStatus((int)taskarr[4]);
				*/
			}
		}
	}
	catch (const std::exception& e)
	{
		string info = e.what();
	}
}

void mythread::readTcpTask()
{
	std::unique_lock<std::mutex> lock(mtx3);
	try
	{
		while (true)
		{
			Sleep(10);
			if (endFlag)
			{
				break;
			}
			if (!ready)
			{
				cv.wait(lock);
			}
			else
			{
				char data[200] = "";
				if (mrb->recvRobotMoveCommand(data))
				{
					string charData = data;
					vector<string> vout;
					mrb->splitString(charData, vout);

					for (int i = 0; i < vout.size(); i++)
					{
						if (vout.at(i) == "InverseKin")
						{
							mrb->InverseSolution = std::atoi(vout.at(0).c_str());
						}
					}

					if (vout.size() >= 3)
					{
						string temp = vout.at(0).substr(0, vout.at(0).length());
						const char* t = temp.c_str();
						if (std::atoi(t) != 0)
						{
							emit signalClass::instance()->signalSetText("收到错误指令：" + charData, InfoLevel::Error);
							continue;
						}
					}


					int status = std::atoi(vout.at(0).c_str());
					if (status != 0)
					{
						emit signalClass::instance()->signalSetText("收到错误指令：" + charData, InfoLevel::Error);
						continue;
					}
					if (vout.size() >= 3 && vout.at(vout.size() - 1) == "getPose")
					{
						mrb->splitStringpose(charData, mrb->currentArmPose);
						QList<float> data;
						//string temp = vout.at(0).substr(0, vout.at(0).length());
						//mrb->GetPoseFlag = std::atoi(temp.c_str());
						//if (mrb->GetPoseFlag != 0)
						//{
						//	emit signalClass::instance()->signalSetText("收到错误指令：" + charData, InfoLevel::Error);
						//}
						data << mrb->currentArmPose.at(0) << mrb->currentArmPose.at(1) << mrb->currentArmPose.at(2) << mrb->currentArmPose.at(3) << mrb->currentArmPose.at(4) << mrb->currentArmPose.at(5);
						if (mrb->weizhiID != -1)
						{
							emit signalClass::instance()->theSignalSetPose(data, mrb->weizhiID);
							mrb->weizhiID = -1;
						}
						QList<float> l;
						l.push_back(mrb->currentArmPose.at(0));
						l.push_back(mrb->currentArmPose.at(1));
						l.push_back(mrb->currentArmPose.at(2));
						l.push_back(mrb->currentArmPose.at(3));
						l.push_back(mrb->currentArmPose.at(4));
						l.push_back(mrb->currentArmPose.at(5));
						emit signalClass::instance()->theSignalSetCurrentPose(l);
					}
					if (vout.size() >= 3 && vout.at(vout.size() - 1) == "GetAngle")
					{
						mrb->splitStringpose(charData, mrb->currentJoint);
						QList<float> j;
						j.push_back(mrb->currentJoint.at(0));
						j.push_back(mrb->currentJoint.at(1));
						j.push_back(mrb->currentJoint.at(2));
						j.push_back(mrb->currentJoint.at(3));
						j.push_back(mrb->currentJoint.at(4));
						j.push_back(mrb->currentJoint.at(5));
						emit signalClass::instance()->theSignalSetCurrentJoint(j);
					}
					if (vout.size() == 3 && vout.at(2) == "RobotMode")
					{
						string temp = vout.at(0).substr(0, vout.at(0).length());
						mrb->enableFlag = std::atoi(temp.c_str());
						mrb->robotStatus = vout.at(1).substr(vout.at(1).find('{') + 1, vout.at(1).find('}') - 1);
						emit signalClass::instance()->theSignalSetCurrentRobotMode(mrb->robotStatus);
					}



				}
			}
		}
	}
	catch (const std::exception& e)
	{
		string info = e.what();
	}
}

void mythread::readSetUpTcpTask()
{
	try
	{
		std::unique_lock<std::mutex> lock(mtx6);
		while (true)
		{
			Sleep(50);
			if (endFlag)
			{
				break;
			}
			if (!ready)
			{
				cv.wait(lock);
			}
			else                                                                                                                                                                                                                                                                       
			{
				char SetupData[200] = "";
				if (mrb->recvRobotSetupCommand(SetupData))
				{
					string charData = SetupData;
					vector<string> vout;
					mrb->splitString(charData, vout);
					int status = std::atoi(vout.at(0).c_str());
					if (status != 0)
					{
						emit signalClass::instance()->signalSetText("收到错误指令：" + charData, InfoLevel::Error);
						continue;
					}
					if (vout.size() >= 3 && vout.at(vout.size() - 1) == "getPose")
					{
						mrb->splitStringpose(charData, mrb->currentArmPose);
						QList<float> data;
						//string temp = vout.at(0).substr(0, vout.at(0).length());
						//mrb->GetPoseFlag = std::atoi(temp.c_str());
						//if (mrb->GetPoseFlag != 0)
						//{
						//	emit signalClass::instance()->signalSetText("收到错误指令：" + charData, InfoLevel::Error);
						//}
						data << mrb->currentArmPose.at(0) << mrb->currentArmPose.at(1) << mrb->currentArmPose.at(2) << mrb->currentArmPose.at(3) << mrb->currentArmPose.at(4) << mrb->currentArmPose.at(5);
						if(mrb->weizhiID != -1)
						{
							emit signalClass::instance()->theSignalSetPose(data, mrb->weizhiID);
							mrb->weizhiID = -1;
						}
						QList<float> l;
						l.push_back(mrb->currentArmPose.at(0));
						l.push_back(mrb->currentArmPose.at(1));
						l.push_back(mrb->currentArmPose.at(2));
						l.push_back(mrb->currentArmPose.at(3));
						l.push_back(mrb->currentArmPose.at(4));
						l.push_back(mrb->currentArmPose.at(5));
						emit signalClass::instance()->theSignalSetCurrentPose(l);
					}
					if (vout.size() >= 3 && vout.at(vout.size() - 1) == "GetAngle")
					{
						mrb->splitStringpose(charData, mrb->currentJoint);
						QList<float> j;
						j.push_back(mrb->currentJoint.at(0));
						j.push_back(mrb->currentJoint.at(1));
						j.push_back(mrb->currentJoint.at(2));
						j.push_back(mrb->currentJoint.at(3));
						j.push_back(mrb->currentJoint.at(4));
						j.push_back(mrb->currentJoint.at(5));
						emit signalClass::instance()->theSignalSetCurrentJoint(j);
					}
					if (vout.size() == 3 && vout.at(2) == "RobotMode")
					{
						string temp = vout.at(0).substr(0, vout.at(0).length());
						mrb->enableFlag = std::atoi(temp.c_str());
						mrb->robotStatus = vout.at(1)[1];
						//emit signalClass::instance()->theSignalSetCurrentRobotMode(vout.at(1)[1]);
					}
				}
			}
		}

	}
	catch (const std::exception&e)
	{
		string info = e.what();
	}
}

void mythread::cameraCapturePoseTask()
{
	while (1)
	{
		Sleep(100);
		//SELogger::getLogger().info("fdggtr");
		if (endFlag)
		{
			break;
		}
		if (!ready)
		{
			//			cv.wait(lock1);//暂时未用到休眠
		}
		else
		{
			if (caizaiStatus == OVER && startWorkFlag == true)
			{
			capture:
				enableStemCheck = 0;
				StrawCapturePose pickingPose1;
				std::vector <StrawCapturePose> cameraPose1;
				StrawCapturePose cameraPoseinput;
				double NullPose[6] = { 0 };
				cameraHandle->Settimeoutvalue(999999);
				cameraHandle->SetPhotoType(0);
				cameraHandle->captureMediaImg(NullPose, cameraPoseinput, pickingPose1, cameraPose1, enableStemCheck);
				Sleep(1000);
				httpClient->Post("/public/api/pub_robot_control", stop, "application/json");
				Sleep(1000);
				cameraHandle->Settimeoutvalue(2);
				double currentPose[6] = { mrb->currentArmPose[0],mrb->currentArmPose[1],mrb->currentArmPose[2],mrb->currentArmPose[5],mrb->currentArmPose[4],mrb->currentArmPose[3] };
				cameraHandle->captureMediaImg(currentPose, cameraPoseinput, pickingPose1, cameraPose1, enableStemCheck);
				if (cameraPose1.size() == 0)
				{
					httpClient->Post("/public/api/pub_robot_control", start, "application/json");
					goto capture;
				}
				for (StrawCapturePose var : cameraPose1)
				{
					enableStemCheck = 1;
					if (var.capturePoint.z != 0)
					{
						calculation cal;
						double tcpVector[] = { 0,0,0 };
						double camVectorone[] = { 0,0,1 };

						double camVector[] = { var.olaAngle.x, var.olaAngle.y, var.olaAngle.z };
						//2,计算两个向量间隔欧拉角
						double xyzResult[3] = { 0 };
						cal.xyzCamToArm(currentPose, camVector, xyzResult);
						double xyzResultTCP[3] = { 0 };
						cal.xyzCamToArm(currentPose, camVectorone, xyzResultTCP);
						double zero[] = { 0,0,0 };
						double zeroV[] = { 0,0,0 };
						cal.xyzCamToArm(currentPose, zero, zeroV);
						xyzResult[0] -= zeroV[0];
						xyzResult[1] -= zeroV[1];
						xyzResult[2] -= zeroV[2];

						tcpVector[0] = xyzResultTCP[0] - zeroV[0];
						tcpVector[1] = xyzResultTCP[1] - zeroV[1];
						tcpVector[2] = xyzResultTCP[2] - zeroV[2];
						//2,计算两个向量间隔欧拉角
						Vector3d tcpVector3d(tcpVector[0], tcpVector[1], tcpVector[2]);
						Vector3d camVector3d(xyzResult[0], xyzResult[1], xyzResult[2]);

						Vector3d rotateAxis = tcpVector3d.cross(camVector3d);
						double rotateAxisin = tcpVector3d.dot(camVector3d) / (tcpVector3d.norm() * camVector3d.norm());
						double angle = acos(rotateAxisin) * 180.0 / 3.141592657;
						rotateAxis = rotateAxis.normalized();

						double kx = rotateAxis[0];
						double ky = rotateAxis(1);
						double kz = rotateAxis(2);//此处按向量来算x,y,z
						double RT[3][3] = { 0 };

						angle = angle / 180.0 * 3.141592657;
						RT[0][0] = cos(angle) + pow(kx, 2) * (1 - cos(angle));
						RT[1][0] = ky * kx * (1 - cos(angle)) + kz * sin(angle);
						RT[2][0] = kz * kx * (1 - cos(angle)) - ky * sin(angle);
						RT[0][1] = kx * ky * (1 - cos(angle)) - kz * sin(angle);
						RT[1][1] = cos(angle) + pow(ky, 2) * (1 - cos(angle));
						RT[2][1] = kz * ky * (1 - cos(angle)) + kx * sin(angle);
						RT[0][2] = kx * kz * (1 - cos(angle)) + ky * sin(angle);
						RT[1][2] = kz * ky * (1 - cos(angle)) - kx * sin(angle);
						RT[2][2] = cos(angle) + pow(kz, 2) * (1 - cos(angle));

						double angleX = atan2(-RT[1][2], RT[2][2]) * 180.0 / 3.141592657;
						double angleY = atan2(RT[0][2], sqrt(RT[0][0] * RT[0][0] + RT[0][1] * RT[0][1])) * 180.0 / 3.141592657;
						double angleZ = atan2(-RT[0][1], RT[0][0]) * 180.0 / 3.141592657;

						double eulerAngle[] = { angleZ, angleY, angleX };
						Matrix3d changeAngleMat;
						cal.rzryrxToRotateMat(eulerAngle, changeAngleMat);
						double posee[] = { currentPose[3], currentPose[4], currentPose[5] };
						Matrix3d nowAngleMat;
						cal.rzryrxToRotateMat(posee, nowAngleMat);
						Matrix3d newpose = changeAngleMat * nowAngleMat;
						float rt1[3][3] = { 0 };

						for (int i = 0; i < 3; ++i) {
							for (int j = 0; j < 3; ++j) {
								rt1[i][j] = newpose(i, j);  // (i,j) 是第 i 行、第 j 列
							}
						}
						double eangle1[3] = { 0 };
						cal.RT2Euler(rt1, eangle1);
						double newXYZ[] = { var.capturePoint30cm.x, var.capturePoint30cm.y + 100, var.capturePoint30cm.z };
						double xyzResult1[3] = { 0 };
						cal.xyzCamToArm(currentPose, newXYZ, xyzResult1);
						double pose[6] = {};
						rotatePose[0] = xyzResult1[0];
						rotatePose[1] = xyzResult1[1];
						rotatePose[2] = xyzResult1[2];
						rotatePose[3] = eangle1[0];
						rotatePose[4] = eangle1[1];
						rotatePose[5] = eangle1[2];


						if (mrb->InverseSolutionPose(rotatePose) != 0)
						{
							continue;
						}

						mrb->Movj(rotatePose);
						bool waitresult = false;
						waitresult = waitflag([&]
							{
								if (mrb->robotStatus == "9")
								{
									mrb->ClearError();
									emit signalClass::instance()->signalSetText("已清除报警1", InfoLevel::Error);
									return -1;
								}
								if (abs(mrb->currentArmPose[0] - rotatePose[0]) < 0.1 && abs(mrb->currentArmPose[1] - rotatePose[1]) < 0.1 && abs(mrb->currentArmPose[2] - rotatePose[2]) < 0.1)
									//if (abs(mrb->currentArmPose[0] - stoppose[0]) < 0.1 && abs(mrb->currentArmPose[1] - stoppose[1]) < 0.1 && abs(mrb->currentArmPose[2] - stoppose[2]) < 0.1)
								{
									return 1;
								}
								else
								{
									return 0;
								}
							}, 15);
						if (waitresult != 1)
						{
							continue;
						}
						time_t lastTime = time(NULL);
						cameraHandle->Settimeoutvalue(2);
						cameraHandle->Capturecontinue();
						StrawCapturePose pickingPose2;
						std::vector <StrawCapturePose> cameraPose2;
						cameraHandle->SetPhotoType(1);
						time_t nowTime = time(NULL);
						auto cha1 = nowTime - lastTime;
						cameraHandle->captureMediaImg(rotatePose, var, pickingPose2, cameraPose2, enableStemCheck);
						nowTime = time(NULL);
						auto cha = nowTime - lastTime;
						if (pickingPose2.capturePoint.z != 0)
						{
							pickingPose = pickingPose2;
							cameraHandle->Capturepause();
							caizaiStatus = NOTOVER;
							robotRun = true;
							while (1)
							{
								if (caizaiStatus == OVER)
								{
									mrb->toTakeImagePose(0);
									break;
								}
							}
						}
					}
				}

				mrb->toTakeImagePose(0);
				bool waitresult = false;
				waitresult = waitflag([&]
					{
						if (abs(mrb->currentArmPose.at(0) - mrb->takeImagePose[0]) < 0.1 && abs(mrb->currentArmPose.at(1) - mrb->takeImagePose[1]) < 0.1 && abs(mrb->currentArmPose.at(2) - mrb->takeImagePose[2]) < 0.1)
						{
							return 1;
						}
						else
						{
							return 0;
						}
						if (mrb->robotStatus == "9")
						{
							return -1;
						}
					}, 15);
				httpClient->Post("/public/api/pub_robot_control", start, "application/json");
				checkObject = false;
				cameraHandle->Settimeoutvalue(99999);
				cameraHandle->Capturecontinue();
				goto capture;

			}
		}
	}
}

void mythread::pickRunTask()
{
	//std::lock_guard
	try
	{
		while (true)
		{
			Sleep(100);
			if (endFlag)
			{
				break;
			}
			if (!ready)
			{
				//cv.wait(lock);
			}
			else
			{

				if (robotRun)
				{
					robotRun = false;
					double currentPose[6] = { mrb->currentArmPose[0],mrb->currentArmPose[1],mrb->currentArmPose[2],mrb->currentArmPose[5],mrb->currentArmPose[4],mrb->currentArmPose[3] };

					if (pickingPose.capturePoint.z != 0)						
					{
						double cxyz[3] = { pickingPose.capturePoint.x,pickingPose.capturePoint.y,pickingPose.capturePoint.z };
						double pose[6] = { 0 };
						pose[3] = currentPose[3];
						pose[4] = currentPose[4];
						pose[5] = currentPose[5];
						string result = std::to_string(cxyz[0]) + " " + std::to_string(cxyz[1]) + " " + std::to_string(cxyz[2]);
						emit signalClass::instance()->signalSetText(result, InfoLevel::Normal);
						cal.xyzCamToArm(currentPose, cxyz, pose);
						pose[0] += mrb->xoffset;
						pose[1] += mrb->yoffset;
						pose[2] += mrb->zoffset;

						cout << pose[0] <<" " << pose[1] << " " << pose[2] << " " << pose[3] << " " << pose[4] << " " << pose[5] << endl;
						double upPose[6] = { currentPose[0], currentPose[1],currentPose[2]+80,currentPose[3],currentPose[4],currentPose[5] };
						if (mrb->InverseSolutionPose(pose) != 0 || mrb->InverseSolutionPose(upPose) != 0)
						{
							goto over;
						}
						bool waitresult = false;
						mrb->Movj(upPose);
						waitresult = waitflag([&]
							{
								if (mrb->robotStatus == "9")
								{
									mrb->ClearError();
									Sleep(1000);
									emit signalClass::instance()->signalSetText("已清除报警6", InfoLevel::Error);
									mrb->toTakeImagePose(0);
									waitresult = waitflag([&]
										{
											if (mrb->robotStatus == "9")
											{
												cout << "in error " << endl;
												//return false;
											}
											if (abs(mrb->currentArmPose[0] - mrb->takeImagePose[0]) < 0.1 && abs(mrb->currentArmPose[1] - mrb->takeImagePose[1]) < 0.1 && abs(mrb->currentArmPose[2] - mrb->takeImagePose[2]) < 0.1)
											{
												return true;
											}
											else
											{
												return false;
											}
										}, 15);
									return -1;
								}
								if (abs(mrb->currentArmPose[0] - upPose[0]) < 0.1 && abs(mrb->currentArmPose[1] - upPose[1]) < 0.1 && abs(mrb->currentArmPose[2] - upPose[2]) < 0.1)
								{
									return 1;
								}
								else
								{
									return 0;
								}
							}, 15);
						if (waitresult != 1)
						{
							goto over;
						}
						mrb->moveL(pose);
						waitresult = waitflag([&]
							{
								if (mrb->robotStatus == "9")
								{
									mrb->ClearError();
									Sleep(1000);
									cout << "pose: " << pose[0] << pose[1] << pose[2] << pose[3] << pose[4] << pose[5] << endl;
									emit signalClass::instance()->signalSetText("已清除报警2", InfoLevel::Error);
									mrb->toTakeImagePose(0);
									waitresult = waitflag([&]
										{
											if (mrb->robotStatus == "9")
											{
												cout << "in error " << endl;
												//return false;
											}
											if (abs(mrb->currentArmPose[0] - mrb->takeImagePose[0]) < 0.1 && abs(mrb->currentArmPose[1] - mrb->takeImagePose[1]) < 0.1 && abs(mrb->currentArmPose[2] - mrb->takeImagePose[2]) < 0.1)
											{
												return true;
											}
											else
											{
												return false;
											}
										}, 15);
									return -1;
								}
								if (abs(mrb->currentArmPose[0] - pose[0]) < 0.1 && abs(mrb->currentArmPose[1] - pose[1]) < 0.1 && abs(mrb->currentArmPose[2] - pose[2]) < 0.1)
								{
									return 1;
								}
								else
								{
									return 0;
								}
							}, 15);
						if (waitresult != 1)
						{
							goto over;
						}
						jza->close();
						Sleep(500);
						mrb->moveL(upPose);
						mrb->Movj(rotatePose);
						waitresult = waitflag([&]
							{
								if (abs(mrb->currentArmPose[0] - rotatePose[0]) < 0.1 && abs(mrb->currentArmPose[1] - rotatePose[1]) < 0.1 && abs(mrb->currentArmPose[2] - rotatePose[2]) < 0.1)
								{
									return 1;
								}
								else
								{
									return 0;
								}
								if (mrb->robotStatus == "9")
								{
									return -1;
								}
							}, 15);
						if (waitresult != 1)
						{
							goto over;
						}

						StrawCapturePose pickingPose2;
						std::vector <StrawCapturePose> cameraPose2;
						StrawCapturePose cameraPoseinput;
						cameraHandle->SetPhotoType(2);
						cameraHandle->Capturecontinue();
						cout << "-----------------------------------------------------------captureMediaImg" << endl;
						cameraHandle->captureMediaImg(rotatePose, cameraPoseinput, pickingPose2, cameraPose2, enableStemCheck);
						cameraHandle->Capturepause();
						rotatePose[0] = 0;
						rotatePose[1] = 0;
						rotatePose[2] = 0;
						rotatePose[3] = 0;
						rotatePose[4] = 0;
						rotatePose[5] = 0;

						if (enableStemCheck == false)
						{
							jza->open();
							emit signalClass::instance()->signalSetText("采摘失败", InfoLevel::Error);
							goto over;
						}

						emit signalClass::instance()->signalSetText("采摘成功", InfoLevel::Normal);
						mrb->toPlace(mrb->nowNum);
						waitresult = waitflag([&]
							{
								if (abs(mrb->currentArmPose[0] - mrb->placePose[mrb->nowNum][0]) < 0.1 && abs(mrb->currentArmPose[1] - mrb->placePose[mrb->nowNum][1]) < 0.1 && abs(mrb->currentArmPose[2] - mrb->placePose[mrb->nowNum][2]) < 0.1)
								{
									return 1;
								}
								else
								{
									return 0;
								}
								if (mrb->robotStatus == "9")
								{
									return -1;
								}
							}, 15);
						if (waitresult != 1)
						{
							goto over;
						}

						mrb->nowNum += 1;
						mrb->theSum += 1;
						if (mrb->nowNum == mrb->placePose.size())
						{
							mrb->nowNum = 0;
						}

						emit signalClass::instance()->signalSetText("到达放果点", InfoLevel::Normal);
						jza->open();
						write_ini("./config.ini", "theNum", "num", std::to_string(mrb->nowNum));
						emit signalClass::instance()->theSignalSetSum(mrb->theSum);
						mrb->setJoint(mrb->medianJoint);
						if (waitresult != 1)
						{
							goto over;
						}
						if (mrb->theSum >= 50)
						{
							startAction = false;
							emit signalClass::instance()->theSignalXieHuo();
						}
					}

					over:
					cameraHandle->Capturecontinue();
					caizaiStatus = OVER;
				}
			}
		}
	}
	catch (const std::exception& e)
	{
		string info = e.what();
	}
}

void mythread::writeTCPTask()
{
	std::unique_lock<std::mutex> lock(mtx4);
	while (true)
	{
		Sleep(100);
		if (endFlag)
		{
			break;
		}
		if (!ready)
		{
			cv.wait(lock);
		}
		else
		{
			if (moveTcpWriteQueue.size() != 0)
			{
				string data;
				moveTcpWriteQueue.pop_front(data);
				//string data = moveTcpWriteQueue.front();

				//moveTcpWriteQueue.pop();
				int st = mrb->moveClient.Send((char*)data.c_str(), strlen((char*)data.c_str()));
				if (st == -1)
				{
					emit signalClass::instance()->signalSetText("数据:" + data + "发送失败", InfoLevel::Error);
				}
			}
			if (setupTcpWriteQueue.size() != 0)
			{
				string data;
				setupTcpWriteQueue.pop_front(data);
				//string data = setupTcpWriteQueue.front();
				//setupTcpWriteQueue.pop();
				int st = mrb->setUpClient.Send((char*)data.c_str(), strlen((char*)data.c_str()));
				if (st == -1)
				{
					emit signalClass::instance()->signalSetText("数据:" + data + "发送失败", InfoLevel::Error);
				}
			}
		}
	}

}

void mythread::readMonitorTcpTask()
{
	std::unique_lock<std::mutex> lock(mtx8);
	while (true)
	{
		Sleep(100);
		if (endFlag)
		{
			break;
		}
		if (!ready)
		{
			cv.wait(lock);
		}
		else
		{
			char data[100] = "";
			if (mrb->monitorClient.Recv(data))
			{
				monitorFlagQueue.push(1);
			}
		}
	}
}

void mythread::monitorTask()
{
	std::unique_lock<std::mutex> lock(mtx7);
	while (true)
	{
		Sleep(100);
		if (endFlag)
		{
			break;
		}
		if (!ready)
		{
			cv.wait(lock);
		}
		else
		{
			time_t lastTime = time(NULL);
			time_t t1 = time(NULL);
			while (1)
			{
				if (monitorFlagQueue.size() > 0)
				{
					monitorFlagQueue.pop();
					break;
				}
				time_t nowTime = time(NULL);
				if (nowTime - lastTime > mrb->noResponseTime)
				{
					emit signalClass::instance()->signalSetText("TCP已断开", InfoLevel::Error);
					return;
				}
			}

		}
	}
}

void mythread::getRobotInfoTask()
{
	string command1 = "getPose()";
	string command2 = "GetAngle()";
	string command3 = "RobotMode()";
	std::unique_lock<std::mutex> lock(mtx10);
	while (true)
	{
		if (endFlag)
		{
			break;
		}
		if (!ready)
		{
			cv.wait(lock);
		}
		else
		{
			moveTcpWriteQueue.push(command1);
			Sleep(150);
			moveTcpWriteQueue.push(command2);
			Sleep(150);
			moveTcpWriteQueue.push(command3);
			Sleep(150);
		}
	}
}

void mythread::monitorAGVTask()
{
	std::unique_lock<std::mutex> lock(mtx11);
	while (true)
	{
		if (endFlag)
		{
			break;
		}
		if (!ready)
		{
			cv.wait(lock);
		}
		else
		{
			writeSerialQueue.push(BatteryPower);
			Sleep(100);
			for (int i = 0; i < 10; i++)
			{
				writeSerialQueue.push(getTaskStatus);
				Sleep(100);
				writeSerialQueue.push(checkStationID);
				Sleep(100);
			}
		}
	}
}

void mythread::checkThreadStatusTask()
{
	while (true)
	{
		bool st1 = writeSerialThread.joinable();
		bool st2 = readTcpThread.joinable();
		bool st3 = pickRunThread.joinable();
		bool st4 = writeTCPThread.joinable();
		bool st5 = readSetUpTcpThread.joinable();
		bool st6 = monitorThread.joinable();
		bool st7 = readMonitorTcpThread.joinable();
		bool st8 = cameraCapturePoseThread.joinable();
		bool st9 = getRobotInfoThread.joinable();
		bool st10 = monitorAGVThread.joinable();
		int ttt = 0;
		Sleep(1000);
	}
}

void mythread::monitorOverTask()
{
	if (overWork == true && Chargeinstruction == true)
	{
		mrb->toPlace(0);
		int waitresult = waitflag([&]
			{
				if (abs(mrb->currentArmPose[0] - mrb->placePose[mrb->nowNum][0]) < 0.1 && abs(mrb->currentArmPose[1] - mrb->placePose[mrb->nowNum][1]) < 0.1 && abs(mrb->currentArmPose[2] - mrb->placePose[mrb->nowNum][2]) < 0.1)
				{
					return 1;
				}
				else
				{
					return 0;
				}
				if (mrb->robotMode == 9)
				{
					return -1;
				}
			}, 15);
		if (waitresult != 1)
		{

		}
		emit signalClass::instance()->signalSetText("到达放果点", InfoLevel::Normal);
		jza->open();
		emit signalClass::instance()->theSiganlStop();

	}
}

void mythread::getChargeStatusTask()
{

	while (true)
	{
		Sleep(100);
		(*chargeC).getStatus();
		emit signalClass::instance()->theSiganlSetTask(1, (*chargeC).status);

		httplib::Result res = httpClient->Get("/public/api/get_robot_pose");
		if (res == nullptr)
		{
			continue;
		}
		//if(res.)
		std::string boby = res->body;
		nlohmann::json j;
		nlohmann::json car_data = j.parse(boby);

		nowx = car_data["robot_pose"]["position"]["x"];
		nowy = car_data["robot_pose"]["position"]["y"];

		double x = car_data["robot_pose"]["orientation"]["x"];
		double y = car_data["robot_pose"]["orientation"]["y"];
		double z = car_data["robot_pose"]["orientation"]["z"];
		double w = car_data["robot_pose"]["orientation"]["w"];

		auto t0 = 2.0 * (w * z + x * y);
		auto t1 = 1.0 - 2.0 * (y * y + z * z);

		// 使用 atan2 计算偏航角（弧度制）
		auto yaw = atan2(t0, t1);

		// 将弧度转换为角度（1 rad ≈ 57.2958°）
		yawDegrees = yaw * (180.0 / 3.14159);

		// 调整角度范围，确保在0°~360°之间（避免负角度）
		if (yawDegrees < 0) {
			yawDegrees += 360;
		}
		emit signalClass::instance()->theSignalGetCarPos(nowx, nowy, yawDegrees);

	}
}

void mythread::executeActionTask()
{
	while (true)
	{
		Sleep(100);
		if (startAction && actionIDVec.size() != 0)
		{
			int actionID = actionIDVec.front();
			//actionIDVec.pop();
			if (actionID != 0)
			{
				//进行u字形任务走法
				cameraHandle->Capturepause();
				jza->open();
				startWorkFlag = true;

				mrb->toTakeImagePose(0);

				int stationid = actionID * 2 - 1;


		std::string gostart = R"({
		"task_id": 3,
			"task_name": "33",
			"direction": 0,
			"steps": [
				{
					"step_id": 1,
					"action_type": "voice",
					"parameters":  "{\"text\":\"OK\"}"
				},
				{
					"step_id": 2,
					"action_type": "speed_low"
				},
				{
					"step_id": 3,
					"action_type": "open_obstacle"
				},
			    {
					"step_id": 4,
					"action_type": "move_to_node",
					"parameters": "{\"node_id\":)" + std::to_string(stationid) + R"(}"
			    },
				{												
					"step_id": 5,
					"action_type": "roate_to_node_angle",
					"parameters": "{\"nodeid\":)" + std::to_string(stationid + 1) + R"(}"
				},
			    {
					"step_id": 6,
					"action_type": "move_to_node",
					"parameters": "{\"node_id\":)" + std::to_string(stationid + 1) + R"(}"
			    }

			]
		})";

		std::string flowRotate = R"({
			"task_id": 8,
			"task_name": "88",
			"direction": 0,
			"steps": [
				{
					"step_id": 1,
					"action_type": "speed_low"
				},
				{
					"step_id": 2,
					"action_type": "open_obstacle"
				},
				{												
					"step_id": 3,
					"action_type": "roate_to_node_angle",
					"parameters": "{\"nodeid\":)" + std::to_string(stationid + 1) + R"(}"
				}
			]
		})";

		std::string flowStart1 = R"({
		"task_id": 4,
			"task_name": "44",
			"direction": 0,
			"steps": [
				{
					"step_id": 1,
					"action_type": "voice",
					"parameters":  "{\"text\":\"OK\"}"
				},
				{
					"step_id": 2,
					"action_type": "open_obstacle"
				},
				{
					"step_id": 3,
					"action_type": "speed_turtle"
				},
			    {
					"step_id": 4,
					"action_type": "move_to_node",
					"parameters": "{\"node_id\":)" + std::to_string(stationid) + R"(}"
				}
			]
		})";

		std::string flowStart2 = R"({
			"task_id": 5,
			"task_name": "55",
			"direction": 0,
			"steps": [
				{
					"step_id": 1,
					"action_type": "open_obstacle"
				},
				{
					"step_id": 2,
					"action_type": "speed_turtle"
				},
				{
					"step_id": 3,
					"action_type": "move_to_node",
					"parameters": "{\"node_id\":)" + std::to_string(stationid + 4) + R"(}"
			    },
				{												
					"step_id": 4,
					"action_type": "roate_to_node_angle",
					"parameters": "{\"nodeid\":)" + std::to_string(stationid + 4) + R"(}"
				}
			]
		})";

		std::string flowStart3 = R"({
			"task_id": 6,
			"task_name": "66",
			"direction": 0,
			"steps": [
				{
					"step_id": 1,
					"action_type": "open_obstacle"
				},
				{
					"step_id": 2,
					"action_type": "speed_turtle"
				},
				{
					"step_id": 3,
					"action_type": "move_to_node",
					"parameters": "{\"node_id\":)" + std::to_string(stationid + 5) + R"(}"
			    }
			]
		})";



					bool waitresult = false;
					waitresult = waitflag([&]
						{
							if (abs(mrb->currentArmPose[0] - mrb->takeImagePose[0]) < 0.1 && abs(mrb->currentArmPose[1] - mrb->takeImagePose[1]) < 0.1 && abs(mrb->currentArmPose[2] - mrb->takeImagePose[2]) < 0.1)
							{
								return true;
							}
							else
							{
								return false;
							}
							if (mrb->robotMode == 9)
							{
								return false;
							}
						}, 15);
					if (waitresult == true)
					{
						httpClient->Post("/public/api/pub_task", gostart, "application/json");
						while (1)
						{
							_ReadWriteBarrier();//阻止release模式下编译器优化
							if (globalNowStation == stationid + 1 && cartaskStatus == 0 )
							{
								httpClient->Post("/public/api/pub_task", flowRotate, "application/json");
								Sleep(2000);
								while (1)
								{
									_ReadWriteBarrier();
									//-25 空闲
									//-27 运行中
									auto res = httpClient->Get("/public/api/get_task_state");
									std::string boby = res->body;
									nlohmann::json json_data = nlohmann::json::parse(boby);
									string hh = json_data["current_step_parameter"];
									if (hh[0] == -25)
									{
										break;
									}
									Sleep(100);
								}
								cameraHandle->Settimeoutvalue(999999);
								cout << "is contiue " << endl;
								cameraHandle->Capturecontinue();
								httpClient->Post("/public/api/pub_task", flowStart1, "application/json");
								break;
							}
						}
						while (1)
						{
							_ReadWriteBarrier();
							if (globalNowStation == stationid && cartaskStatus == 0 )
							{
								cameraHandle->Capturepause();
								httpClient->Post("/public/api/pub_task", flowStart2, "application/json");
								break;
							}
						}
						while (1)
						{
							_ReadWriteBarrier();
							if (globalNowStation == stationid+4 && cartaskStatus == 0)
							{
								cameraHandle->Settimeoutvalue(999999);
								cameraHandle->Capturecontinue();
								httpClient->Post("/public/api/pub_task", flowStart3, "application/json");
								break;
							}
						}
						while (1)
						{
							_ReadWriteBarrier();
							if (globalNowStation == stationid + 5 && cartaskStatus == 0)
							{
								break;
							}
						}
						//sp.pwrite(taskFlowStart, 8);
					}
				emit signalClass::instance()->signalSetEndIndex(actionID);
				cameraHandle->Capturepause();
				emit signalClass::instance()->signalSetText("采摘结束", InfoLevel::Normal);
			}
			else if (actionID == 0)
			{
				httpClient->Post("/public/api/pub_task", openOUTPUT1, "application/json");
				Chargeinstruction = true;
				cameraHandle->Capturepause();
				mrb->setJoint(mrb->StandbyPostureJoint);

				bool waitresult = false;
				waitresult = waitflag([&]
					{
						if (abs(mrb->currentJoint[0] - mrb->StandbyPostureJoint[0]) < 0.01 && abs(mrb->currentJoint[1] - mrb->StandbyPostureJoint[1]) < 0.01 && abs(mrb->currentJoint[2] - mrb->StandbyPostureJoint[2]) < 0.01 && abs(mrb->currentJoint[3] - mrb->StandbyPostureJoint[3]) < 0.01 && abs(mrb->currentJoint[4] - mrb->StandbyPostureJoint[4]) < 0.01 && abs(mrb->currentJoint[5] - mrb->StandbyPostureJoint[5]) < 0.01)
						{
							return true;
						}
						else
						{
							return false;
						}
						if (mrb->robotMode == 9)
						{
							return false;
						}
					}, 15);
				//if (waitresult == true)
				{
					auto res = httpClient->Get("/public/api/get_task_state");
					std::string boby = res->body;
					nlohmann::json json_data = nlohmann::json::parse(boby);
					int hh = json_data["now_nodeid"];
					if (hh != 59)
					{
						httpClient->Post("/public/api/pub_task", chongdian, "application/json");//暂定59号站点为充电点
					}

					emit signalClass::instance()->signalSetText("充电启动", InfoLevel::Normal);
				}
			}
			actionIDVec.pop();
		}
	}
}

/*
void mythread::checkTCPQueueTask()
{
	std::unique_lock<std::mutex> lock(mtx4);
	while (true)
	{
		Sleep(100);
		if (endFlag)
		{
			break;
		}
		if (!ready)
		{
			cv.wait(lock);
		}
		else
		{
			if()
		}
	}
}
*/
mythread::~mythread()
{
//	delete ptr;

}
