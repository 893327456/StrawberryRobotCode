#pragma once

#include <QtWidgets/QWidget>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtGui/QPalette>
#include <QtWidgets/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QPainter>
#include <QtGui/QBrush>
#include <QtCore/Qthread>
#include "mySignal.h"
#include "action.h"


class MyThread : public QThread
{
	Q_OBJECT
public:
	MyThread();
	~MyThread();

	void run()override;

signals:
	void signalUpdate();

private:

};



class prepareWidget : public QWidget
{
	Q_OBJECT
public:
	prepareWidget();
	~prepareWidget();
	void paintEvent(QPaintEvent*);
	void setPrograssBarValue(int value);
	void setStatusText(std::string text);
	QLabel *IconLabel;
	QPixmap* iconPixmap;
	QPainter* painter;
	controlAction* ca;
	//MyThread* th;


public slots:
	void slotSetStatusText(std::string text);
	void slotsetPrograssBarValue(int value);

private:
	std::string text = ";";
	int value = 0;
	int flag = 0;
};

