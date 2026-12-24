#pragma once
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLCDNumber>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>
#include <QtGui/QPainter>
#include <QtGui/QBrush>
#include <QtWidgets/QStylePainter>
#include <QtWidgets/QToolButton>
#include "myWidget.h"
#include "robotWidget.h"
#include "agvWidget.h"
#include "caizhaiWidget.h"

#define ROS 77
#define Hand 88

class TabBar : public QTabBar
{
	Q_OBJECT
public:
	TabBar();
	~TabBar();
	void paintEvent(QPaintEvent*);
private:

};



class newWidget :public QWidget
{
	Q_OBJECT
public:
	newWidget();
	~newWidget();

	void paintEvent(QPaintEvent*);
	QLabel* robotStatusLabel;
	QLabel* cameraStatusLabel;
	QLabel* chargeLabel;		//³äµç×®×´Ì¬Í¼±ê
	QToolButton* toolButton;
	QPixmap* robotStatusPixmap;
	QWidget* horizontalLayoutWidget;
	QHBoxLayout* horizontalLayout;
	QLabel* iconLabel;
	QLabel* label;
	QLabel* labelING;
	QLabel* powerLabel;
	QTabWidget* tabWidget;
	robotWidget* rw;
	mainTabWidget* mw;
	AGVWidget* aw;
	caizhaiWidget* cw;
	void setRobotStatus(bool s);
	void setCameraStatus(bool s);
	void setAGVStatus(int s);
	void setTaskStatus(int t, int s);
	void setChargeStatus(int s);
	int getModelLevel();
private:
	int AGVMode = ROS;
	int chongdianStatus = 0;
	int caizhaiStatus = 0;
public slots:
	void setShowBattery(int a);
	void changeAGVMode();
};

