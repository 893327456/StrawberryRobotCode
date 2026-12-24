#pragma once
#include "myRobot.h"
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
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QToolButton>
#include <QtGui/qevent.h>
#include <QtWidgets/QSpinBox>
#include <QtGui/QBitmap>
#include <QtWidgets/QSizePolicy>
#include "mySignal.h"
#include "myini.h"


class WaitAnimation : public QDialog
{
	Q_OBJECT
public:
	WaitAnimation(QString pose);
	~WaitAnimation();

	QColor foreColor() const;
	void setForeColor(const QColor& newForeColor);

	quint32 interval() const;
	void setInterval(quint32 newInterval);
	QString poseStr;
	QPushButton* pushButton;
signals:
	void foreColorChanged();
	void intervalChanged();

protected:
	void paintEvent(QPaintEvent*) override;
	void timerEvent(QTimerEvent*) override;
	void drawPoints(QPainter*);
private:
	QColor mForeColor;//前景色
	Q_PROPERTY(QColor foreColor READ foreColor WRITE setForeColor NOTIFY foreColorChanged FINAL)
		quint32 mInterval;//绘制间隔，毫秒
	Q_PROPERTY(quint32 interval READ interval WRITE setInterval NOTIFY intervalChanged FINAL)
		quint32 startIndex;//每次绘制的起始角度索引
	const quint32 pointCounts = 16;

private:
	void mouseDoubleClickEvent(QMouseEvent* e);
};




class robotWidget : public QWidget
{
	Q_OBJECT
public:
	robotWidget();
	~robotWidget();

	void paintEvent(QPaintEvent*);

	void drawButton(int x, int y, bool openStatus);

	void mousePressEvent(QMouseEvent* event);

	int rowNum = 0;
	int colNum = 0;
	float fangguoPose1[6] = { 0 };
	float fangguoPose2[6] = { 0 };
	myrobot* robot;
public slots:
	void getCurrentXYZ1();
	void getCurrentXYZ2();
	void setPlace1Pose(QList<float> pose, int id);
	void savePlace();
	void setXNum();
	void setYNum();
	void clearAlarm();
	void setPose();
	void enable();
	void openJiaZhua();
	void setCurrentPose(QList<float> pose);
	void setCurrentJoint(QList<float> joint);
	void setCurrentRobotMode(string mode);
	void stop();
	//void setPlace2Pose(float pose[6]);

	void addJoint1();
	void subJoint1();
	void addJoint2();
	void subJoint2();
	void addJoint3();
	void subJoint3();
	void addJoint4();
	void subJoint4();
	void addJoint5();
	void subJoint5();
	void addJoint6();
	void subJoint6();

	void stopMoveJog();
private:
	/*
	QGroupBox* groupBox;
	QPushButton* pushButton;
	QLineEdit* lineEdit_3;
	QPushButton* pushButton_2;
	QLineEdit* lineEdit;
	QPushButton* pushButton_3;
	QPushButton* pushButton_4;
	QPushButton* pushButton_5;
	QPushButton* pushButton_6;
	QLineEdit* lineEdit_2;
	QLabel* label_2;
	QLabel* label;
	QLabel* label_3;
	QLabel* label_4;
	QSpinBox* rowSpinBox;
	QSpinBox* colSpinBox;
	*/
	QPushButton* pushButton;
	QWidget* horizontalLayoutWidget;
	QHBoxLayout* horizontalLayout;
	QPushButton* pushButton_2;
	QLineEdit* lineEdit;
	QWidget* horizontalLayoutWidget_2;
	QHBoxLayout* horizontalLayout_2;
	QPushButton* pushButton_3;
	QLineEdit* lineEdit_2;
	QWidget* horizontalLayoutWidget_3;
	QHBoxLayout* horizontalLayout_3;
	QLabel* label_2;
	QLabel* label;
	QWidget* horizontalLayoutWidget_4;
	QHBoxLayout* horizontalLayout_4;
	QPushButton* pushButton_4;
	QLineEdit* lineEdit_3;
	QTextEdit* textEdit;
	QWidget* horizontalLayoutWidget_5;
	QHBoxLayout* horizontalLayout_5;
	QLabel* label_3;
	QSpinBox* spinBox;
	QLabel* label_4;
	QSpinBox* spinBox_2;
	QWidget* gridLayoutWidget;
	QGridLayout* gridLayout;
	QPushButton* pushButton_6;
	QPushButton* pushButton_7;
	QSpinBox* spinBox_3;
	QPushButton* pushButton_5;
	QPushButton* pushButton_8;
	QPushButton* pushButton_9;
	QPushButton* pushButton_10;
	QComboBox* comboBox;
	QWidget* gridLayoutWidget_2;
	QGridLayout* gridLayout_2;
	QToolButton* toolButton_3;
	QToolButton* toolButton_5;
	QToolButton* toolButton_6;
	QLabel* label_7;
	QLabel* label_j2;
	QToolButton* toolButton_4;
	QToolButton* toolButton;
	QToolButton* toolButton_8;
	QLabel* label_j1;
	QLabel* label_9;
	QLabel* label_j3;
	QLabel* label_11;
	QLabel* label_5;
	QLabel* label_j4;
	QToolButton* toolButton_7;
	QToolButton* toolButton_2;
	QLabel* label_13;
	QLabel* label_j5;
	QLabel* label_15;
	QLabel* label_j6;
	QToolButton* toolButton_9;
	QToolButton* toolButton_10;
	QToolButton* toolButton_11;
	QToolButton* toolButton_12;
	WaitAnimation* wa;
	bool openStatus = false;
	int buttonx = 0, buttony = 0;

	void analysisStr(string p1, string p2);
	void transStr2FloatArr(string str);

	QList<float> currentJoint;
};

