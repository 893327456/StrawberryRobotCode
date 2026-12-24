#pragma once

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGraphicsitem>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>
#include <opencv2/opencv.hpp>
#include "3DCameraInterFace.h"
#include "mySignal.h"
#include "myCalculation.h"
#include "myRobot.h"
#include "global.h"
#include "myini.h"
#include <thread>


class caizhaiWidget : public QWidget
{
	Q_OBJECT
public:
	caizhaiWidget();
	~caizhaiWidget();

	CameraInterface* ci;
	myrobot* robot;
	void getOffset(double& offsetX, double& offsetY, double& offsetZ);
public slots:
	void buttonSlot();
	void buttonZhuaQuSlot();
	void setImage(cv::Mat image);
	void RobotXAdd();
	void saveOffset();

private:
	QGraphicsView* graphicsView;
	QPushButton* pushButton;
	QPushButton* pushButton_2;
	QCheckBox* checkBox;
	QDoubleSpinBox* doubleSpinBox;
	QPushButton* pushButton_3;
	QDoubleSpinBox* doubleSpinBox_2;
	QPushButton* pushButton_4;
	QDoubleSpinBox* doubleSpinBox_3;
	QPushButton* pushButton_5;
	QPushButton* pushButton_6;
	QGraphicsPixmapItem* item;
	QGraphicsScene* scene;

	calculation cal;
	double stoppose[6] = { 0 };
	double pose[6] = { 0 };
};

