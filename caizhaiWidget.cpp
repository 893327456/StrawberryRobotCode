#include "caizhaiWidget.h"
extern int usedWidget;

caizhaiWidget::caizhaiWidget()
{
	this->resize(784, 643);
	graphicsView = new QGraphicsView(this);
	graphicsView->setObjectName(QString::fromUtf8("graphicsView"));
	graphicsView->setGeometry(QRect(10, 10, 701, 621));
	pushButton = new QPushButton(this);
	pushButton->setObjectName(QString::fromUtf8("pushButton"));
	pushButton->setGeometry(QRect(770, 150, 111, 51));
	pushButton_2 = new QPushButton(this);
	pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));
	pushButton_2->setGeometry(QRect(900, 150, 111, 51));
	checkBox = new QCheckBox(this);
	checkBox->setObjectName(QString::fromUtf8("checkBox"));
	checkBox->setGeometry(QRect(770, 40, 191, 16));
	doubleSpinBox = new QDoubleSpinBox(this);
	doubleSpinBox->setObjectName(QString::fromUtf8("doubleSpinBox"));
	doubleSpinBox->setGeometry(QRect(770, 270, 121, 41));
	doubleSpinBox->setMinimum(-99999);
	//pushButton_3 = new QPushButton(this);
	//pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));
	//pushButton_3->setGeometry(QRect(900, 270, 111, 41));
	doubleSpinBox_2 = new QDoubleSpinBox(this);
	doubleSpinBox_2->setObjectName(QString::fromUtf8("doubleSpinBox_2"));
	doubleSpinBox_2->setGeometry(QRect(770, 330, 121, 41));
	doubleSpinBox_2->setMinimum(-99999);
	//pushButton_4 = new QPushButton(this);
	//pushButton_4->setObjectName(QString::fromUtf8("pushButton_4"));
	//pushButton_4->setGeometry(QRect(900, 330, 111, 41));
	doubleSpinBox_3 = new QDoubleSpinBox(this);
	doubleSpinBox_3->setObjectName(QString::fromUtf8("doubleSpinBox_3"));
	doubleSpinBox_3->setGeometry(QRect(770, 400, 121, 41));
	doubleSpinBox_3->setMinimum(-99999);
	pushButton_5 = new QPushButton(this);
	pushButton_5->setObjectName(QString::fromUtf8("pushButton_5"));
	pushButton_5->setGeometry(QRect(900, 400, 111, 41));
	pushButton_6 = new QPushButton(this);
	pushButton_6->setObjectName(QString::fromUtf8("pushButton_6"));
	pushButton_6->setGeometry(QRect(770, 520, 221, 81));

	item = new QGraphicsPixmapItem();
	scene = new QGraphicsScene();
	graphicsView->setScene(scene);

	pushButton->setText(QCoreApplication::translate("Form", "\346\213\215\347\205\247", nullptr));
	pushButton_2->setText(QCoreApplication::translate("Form", "\346\212\223\345\217\226", nullptr));
	checkBox->setText(QCoreApplication::translate("Form", "\346\212\223\345\217\226\347\202\271\346\232\202\345\201\234", nullptr));
	//pushButton_3->setText(QCoreApplication::translate("Form", "\346\234\272\345\231\250\344\272\272X\350\241\245\345\201\277", nullptr));
	//pushButton_4->setText(QCoreApplication::translate("Form", "\346\234\272\345\231\250\344\272\272Y\350\241\245\345\201\277", nullptr));
	//pushButton_5->setText(QCoreApplication::translate("Form", "\346\234\272\345\231\250\344\272\272Z\350\241\245\345\201\277", nullptr));
	pushButton_5->setText(QString::fromLocal8Bit("移动"));
	pushButton_6->setText(QCoreApplication::translate("Form", "\346\233\264\346\226\260\350\241\245\345\201\277\345\200\274", nullptr));

	connect(pushButton, &QPushButton::clicked, this, &caizhaiWidget::buttonSlot);
	connect(pushButton_2, &QPushButton::clicked, this, &caizhaiWidget::buttonZhuaQuSlot);

	connect(pushButton_5, &QPushButton::clicked, this, &caizhaiWidget::RobotXAdd);
	connect(pushButton_6, &QPushButton::clicked, this, &caizhaiWidget::saveOffset);
	connect(signalClass::instance(), &signalClass::signalSetCaiZhaiWidgetImage, this, &caizhaiWidget::setImage);
	string x = read_ini("./config.ini", "offset", "x");
	string y = read_ini("./config.ini", "offset", "y");
	string z = read_ini("./config.ini", "offset", "z");
	doubleSpinBox->setValue(std::atof(x.c_str()));
	doubleSpinBox_2->setValue(std::atof(y.c_str()));
	doubleSpinBox_3->setValue(std::atof(z.c_str()));
	this->setStyleSheet("font-size: 18px;");
}

void caizhaiWidget::buttonSlot()
{
	usedWidget = 1;
	StrawCapturePose pickingPose;
	vector<StrawCapturePose> cameraPose;
	//std::thread th([&]() {	ci->captureMediaImg(pickingPose, cameraPose, 0);});
	//th.join();
	
	double currentPose[6] = { robot->currentArmPose[0],robot->currentArmPose[1],robot->currentArmPose[2],robot->currentArmPose[5],robot->currentArmPose[4],robot->currentArmPose[3] };

	if (pickingPose.capturePoint.z != 0)
	{
		/*
		double tcpVector[] = { 0.996,-0.074,-0.0382 };
		double camVector[] = { pickingPose.olaAngle.x,pickingPose.olaAngle.y,pickingPose.olaAngle.z };
		//1,先将相机坐标系下向量转换到机器人坐标系下

		//2,计算两个向量间隔欧拉角
		double xyzResult[3] = { 0 };
		double currentPose[6] = { robot->currentArmPose[0],robot->currentArmPose[1],robot->currentArmPose[2],robot->currentArmPose[5],robot->currentArmPose[4],robot->currentArmPose[3] };
		cal.xyzCamToArm(currentPose, camVector, xyzResult);
		double zero[] = { 0,0,0 };
		double zeroV[] = { 0,0,0 };
		cal.xyzCamToArm(currentPose, zero, zeroV);
		xyzResult[0] -= zeroV[0];
		xyzResult[1] -= zeroV[1];
		xyzResult[2] -= zeroV[2];
		//2,计算两个向量间隔欧拉角
		Vector3d tcpVector3d(tcpVector[0], tcpVector[1], tcpVector[2]);

		Vector3d camVector3d(xyzResult[0], xyzResult[1], xyzResult[2]);
		Matrix3d resulit;
		resulit = Quaterniond::FromTwoVectors(tcpVector3d, camVector3d).toRotationMatrix();
		double posee[] = { robot->currentArmPose[5], robot->currentArmPose[4], robot->currentArmPose[3] };
		Matrix3d posemat;

		//posemat = Eigen::AngleAxisd(posee[0]/180.0*3.1415, Eigen::Vector3d::UnitZ()) *
		//	Eigen::AngleAxisd(posee[1] / 180.0 * 3.1415, Eigen::Vector3d::UnitY()) *
		//	Eigen::AngleAxisd(posee[2] / 180.0 * 3.1415, Eigen::Vector3d::UnitX());

		cal.rzryrxToRotateMat(posee, posemat);
		float rt[3][3] = { 0 };

		for (int i = 0; i < 3; ++i) {
			for (int j = 0; j < 3; ++j) {
				rt[i][j] = posemat(i, j);  // (i,j) 是第 i 行、第 j 列
			}
		}
		double eangle[3] = { 0 };
		cal.RT2Euler(rt, eangle);

		Vector3d eulerAngle11 = posemat.eulerAngles(2, 1, 0);//rz,ry,rx
		double ttt[3] = { eulerAngle11[0] * 180 / 3.1415,  eulerAngle11[1] * 180 / 3.1415,  eulerAngle11[2] * 180 / 3.1415 };
		Matrix3d newpose = resulit * posemat;

		float rt1[3][3] = { 0 };

		for (int i = 0; i < 3; ++i) {
			for (int j = 0; j < 3; ++j) {
				rt1[i][j] = newpose(i, j);  // (i,j) 是第 i 行、第 j 列
			}
		}
		double eangle1[3] = { 0 };
		cal.RT2Euler(rt1, eangle1);

		Vector3d eulerAngle = newpose.eulerAngles(2, 1, 0);//rz,ry,rx
		//rx 方向可能还需要矫正

		double newXYZ[] = { pickingPose.capturePoint30cm.x,  pickingPose.capturePoint30cm.y, pickingPose.capturePoint30cm.z };
		double xyzResult1[3] = { 0 };
		cal.xyzCamToArm(currentPose, newXYZ, xyzResult1);
		double pose[6] = {};
		double cxyzz[3] = { pickingPose.capturePoint.x,pickingPose.capturePoint.y,pickingPose.capturePoint.z };
		cal.xyzCamToArm(currentPose, cxyzz, pose);
		double rotatePose[6] = { xyzResult1[0],xyzResult1[1],xyzResult1[2],eangle1[2],eangle1[1] ,eangle1[0] };


		pose[0] += robot->xoffset;
		pose[1] += robot->yoffset;
		pose[2] += robot->zoffset;
		cout << rotatePose[0] << " " << rotatePose[1] << " " << rotatePose[2] << " " << rotatePose[3] << " " << rotatePose[4] << " " << rotatePose[5] << endl;
		cout << pose[0] << " " << pose[1] << " " << pose[2] << " " << pose[3] << " " << pose[4] << " " << pose[5] << endl;//if (mrb->InverseSolutionPose(stoppose) != 0 || mrb->InverseSolutionPose(pose) != 0)
		robot->Movj(rotatePose);
		if (robot->InverseSolutionPose(rotatePose) != 0 || robot->InverseSolutionPose(rotatePose) != 0 || robot->InverseSolutionPose(pose) != 0)
		{
			
		}
		*/
		
		double cxyz[3] = { pickingPose.capturePoint.x,pickingPose.capturePoint.y,pickingPose.capturePoint.z };
		pose[3] = currentPose[3];
		pose[4] = currentPose[4];
		pose[5] = currentPose[5];
		string result = std::to_string(cxyz[0]) + " " + std::to_string(cxyz[1]) + " " + std::to_string(cxyz[2]);
		cal.xyzCamToArm(currentPose, cxyz, pose);

		double xyz1[3] = { cxyz[0], cxyz[1], cxyz[2] - 200 };
		stoppose[3] = currentPose[3];
		stoppose[4] = currentPose[4];
		stoppose[5] = currentPose[5];
		cal.xyzCamToArm(currentPose, xyz1, stoppose);
	}
}

void caizhaiWidget::buttonZhuaQuSlot()
{
	if (pose[3] == 0 && pose[4] == 0 && pose[5] == 0)
	{
		return;
	}
	robot->Movj(stoppose);
	bool waitresult = false;
	waitresult = waitflag([&]
		{
			if (abs(robot->currentArmPose[0] - stoppose[0]) < 0.1 && abs(robot->currentArmPose[1] - stoppose[1]) < 0.1 && abs(robot->currentArmPose[2] - stoppose[2]) < 0.1)
			{
				return 1;
			}
			else
			{
				return 0;
			}
			if (robot->robotMode == 9)
			{
				return -1;
			}
		}, 15);
	robot->moveL(pose);
	waitresult = waitflag([&]
		{
			if (abs(robot->currentArmPose[0] - pose[0]) < 0.1 && abs(robot->currentArmPose[1] - pose[1]) < 0.1 && abs(robot->currentArmPose[2] - pose[2]) < 0.1)
			{
				return 1;
			}
			else
			{
				return 0;
			}
			if (robot->robotMode == 9)
			{
				return -1;
			}
		}, 15);
	if (!checkBox->isChecked())
	{
		robot->moveL(stoppose);
	}
}


void caizhaiWidget::setImage(cv::Mat image)
{
	QImage disImage = QImage(image.data, image.cols, image.rows, static_cast<int>(image.step), QImage::Format_RGB888);

	item->setPixmap(QPixmap::fromImage(disImage));
	scene->addItem(item);
	scene->update();

	// 设置图像缩放模式为平滑缩放
	(*item).setTransformationMode(Qt::SmoothTransformation);

	// 调整视图以适应窗口大小
	graphicsView->fitInView(item, Qt::KeepAspectRatio);
}

void caizhaiWidget::RobotXAdd()
{
	if (pose[3] == 0 && pose[4] == 0 && pose[5] == 0)
	{
		return;
	}
	double x = doubleSpinBox->value();
	double y = doubleSpinBox_2->value();
	double z = doubleSpinBox_3->value();
	QList<double> XYZOffset = {pose[0]+x, pose[1]+y, pose[2]+z };
	emit signalClass::instance()->signalSetXYZOffset(XYZOffset);
}

void caizhaiWidget::saveOffset()
{
	string xstr = std::to_string(doubleSpinBox->value());
	string ystr = std::to_string(doubleSpinBox_2->value());
	string zstr = std::to_string(doubleSpinBox_3->value());
	write_ini("./config.ini", "offset", "x", xstr);
	write_ini("./config.ini", "offset", "y", ystr);
	write_ini("./config.ini", "offset", "z", zstr);
}


void caizhaiWidget::getOffset(double& offsetX, double& offsetY, double& offsetZ)
{
	offsetX = doubleSpinBox->value();
	offsetY = doubleSpinBox_2->value();
	offsetZ = doubleSpinBox_3->value();
}

caizhaiWidget::~caizhaiWidget()
{
	delete graphicsView;
	delete pushButton;
	delete pushButton_2;
	delete checkBox;
	delete doubleSpinBox;
	delete doubleSpinBox_2;
	delete doubleSpinBox_3;
	delete pushButton_5;
	delete pushButton_6;
}
