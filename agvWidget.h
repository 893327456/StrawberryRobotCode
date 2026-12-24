/********************************************************************************
** Form generated from reading UI file 'Form - untitled.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FORM_20__2D__20_UNTITLED_H
#define UI_FORM_20__2D__20_UNTITLED_H
#include <iostream>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QLineEdit>
#include <QtGui/QPainter>
#include <QtWidgets/QGraphicsitem>
#include <QtWidgets/QGraphicsView>
#include <QtGui/qevent.h>
#include "mySignal.h"
#include "json.hpp"
#include "httplib.h"

QT_BEGIN_NAMESPACE


class testView : public QGraphicsView
{
	Q_OBJECT
public:
	testView();
	~testView();

	QGraphicsScene* Scene;

	QPixmap* pixmap;

	QGraphicsPixmapItem* item;

	QPointF lastPos = QPointF(0, 0);

	void mousePressEvent(QMouseEvent* event);

	void mouseMoveEvent(QMouseEvent* event);

	void mouseReleaseEvent(QMouseEvent* event);

	void wheelEvent(QWheelEvent* event);


	double wheelRadio = 1;

	int wheelTime = 0;
};





class AGVWidget : public QWidget
{
	Q_OBJECT
public:
	AGVWidget();
	~AGVWidget();
	void paintEvent(QPaintEvent*);
	int nowStationID = 0;
	int moveStationID = 0;
	void showImage(cv::Mat image);
	cv::Mat getMAP();
	void setCarXY(double nowx, double nowy, double yawDegrees);
public slots:
	void goforwartSlot();
	void goforwartstopSlot();
	void godownSlot();
	void godownstopSlot();
	void goleftSlot();
	void goleftstopSlot();
	void gorightSlot();
	void gorightstopSlot();
	void setAGVmode(int mode);
	void setStationID(int id);
	void AGVMovetoStation();
	void AGVRosStop();
	void setAGVButton(int s);

private:
	QGroupBox* groupBox;
	QToolButton* toolButton_2;
	QToolButton* toolButton_3;
	QToolButton* toolButton_4;
	QToolButton* toolButton_5;



	QGroupBox* groupBox_2;
	QLabel* label_4;
	QLabel* label_id;
	QWidget* horizontalLayoutWidget_3;
	QHBoxLayout* horizontalLayout_3;
	QLabel* label_5;
	QSpinBox* lineEdit;
	QPushButton* pushButton;
	QPushButton* pushButton_1;

	testView* mapView;
	QGraphicsPixmapItem* item;
	QGraphicsPixmapItem* itemcar;
	httplib::Client* client;
	double mapx = 0;
	double mapy = 0;
	double resolution = 0;
	std::vector<std::vector<double>> line_all;
	std::vector<std::vector<double>> station_all;
};


class Ui_Form
{
public:
	QGroupBox* groupBox;
	QToolButton* toolButton_2;
	QToolButton* toolButton_3;
	QToolButton* toolButton_4;
	QToolButton* toolButton_5;
	QToolButton* toolButton_6;
	QToolButton* toolButton;
	QWidget* horizontalLayoutWidget;
	QHBoxLayout* horizontalLayout;
	QLabel* label;
	QSpinBox* spinBox;
	QWidget* horizontalLayoutWidget_2;
	QHBoxLayout* horizontalLayout_2;
	QLabel* label_2;
	QSpinBox* spinBox_2;

	void setupUi(QWidget* Form)
	{
		if (Form->objectName().isEmpty())
			Form->setObjectName(QString::fromUtf8("Form"));
		Form->resize(657, 512);
		groupBox = new QGroupBox(Form);
		groupBox->setObjectName(QString::fromUtf8("groupBox"));
		groupBox->setGeometry(QRect(50, 110, 361, 311));
		toolButton_2 = new QToolButton(groupBox);
		toolButton_2->setObjectName(QString::fromUtf8("toolButton_2"));
		toolButton_2->setGeometry(QRect(130, 30, 91, 51));
		toolButton_3 = new QToolButton(groupBox);
		toolButton_3->setObjectName(QString::fromUtf8("toolButton_3"));
		toolButton_3->setGeometry(QRect(130, 240, 91, 61));
		toolButton_4 = new QToolButton(groupBox);
		toolButton_4->setObjectName(QString::fromUtf8("toolButton_4"));
		toolButton_4->setGeometry(QRect(270, 120, 61, 91));
		toolButton_5 = new QToolButton(groupBox);
		toolButton_5->setObjectName(QString::fromUtf8("toolButton_5"));
		toolButton_5->setGeometry(QRect(20, 120, 61, 91));
		toolButton_6 = new QToolButton(groupBox);
		toolButton_6->setObjectName(QString::fromUtf8("toolButton_6"));
		toolButton_6->setGeometry(QRect(130, 120, 91, 91));
		toolButton = new QToolButton(Form);
		toolButton->setObjectName(QString::fromUtf8("toolButton"));
		toolButton->setGeometry(QRect(380, 10, 51, 51));
		horizontalLayoutWidget = new QWidget(Form);
		horizontalLayoutWidget->setObjectName(QString::fromUtf8("horizontalLayoutWidget"));
		horizontalLayoutWidget->setGeometry(QRect(450, 120, 151, 51));
		horizontalLayout = new QHBoxLayout(horizontalLayoutWidget);
		horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
		horizontalLayout->setContentsMargins(0, 0, 0, 0);
		label = new QLabel(horizontalLayoutWidget);
		label->setObjectName(QString::fromUtf8("label"));

		horizontalLayout->addWidget(label);

		spinBox = new QSpinBox(horizontalLayoutWidget);
		spinBox->setObjectName(QString::fromUtf8("spinBox"));

		horizontalLayout->addWidget(spinBox);

		horizontalLayoutWidget_2 = new QWidget(Form);
		horizontalLayoutWidget_2->setObjectName(QString::fromUtf8("horizontalLayoutWidget_2"));
		horizontalLayoutWidget_2->setGeometry(QRect(450, 200, 151, 51));
		horizontalLayout_2 = new QHBoxLayout(horizontalLayoutWidget_2);
		horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
		horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
		label_2 = new QLabel(horizontalLayoutWidget_2);
		label_2->setObjectName(QString::fromUtf8("label_2"));

		horizontalLayout_2->addWidget(label_2);

		spinBox_2 = new QSpinBox(horizontalLayoutWidget_2);
		spinBox_2->setObjectName(QString::fromUtf8("spinBox_2"));

		horizontalLayout_2->addWidget(spinBox_2);


		retranslateUi(Form);

		QMetaObject::connectSlotsByName(Form);
	} // setupUi

	void retranslateUi(QWidget* Form)
	{
		Form->setWindowTitle(QCoreApplication::translate("Form", "Form", nullptr));
		groupBox->setTitle(QCoreApplication::translate("Form", "GroupBox", nullptr));
		toolButton_2->setText(QCoreApplication::translate("Form", "...", nullptr));
		toolButton_3->setText(QCoreApplication::translate("Form", "...", nullptr));
		toolButton_4->setText(QCoreApplication::translate("Form", "...", nullptr));
		toolButton_5->setText(QCoreApplication::translate("Form", "...", nullptr));
		toolButton_6->setText(QCoreApplication::translate("Form", "...", nullptr));
		toolButton->setText(QCoreApplication::translate("Form", "...", nullptr));
		label->setText(QCoreApplication::translate("Form", "TextLabel", nullptr));
		label_2->setText(QCoreApplication::translate("Form", "TextLabel", nullptr));
	} // retranslateUi

};

namespace Ui {
	class Form : public Ui_Form {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FORM_20__2D__20_UNTITLED_H
