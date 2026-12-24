#pragma once
#include "prepareWidget.h"
#include "action.h"
#include "myWidget.h"
#include "newWidget.h"

class widgetAction : public QObject
{
	Q_OBJECT
public:
	widgetAction();
	~widgetAction();
	prepareWidget pw;
	controlAction *ca;
	QThread* th;
	//myWidget mw;

	newWidget* nw;


public slots:
	void toMainUI();
	void getRobotPose(int id);
	void setRobotDragSlot(bool s);
	void clearAlarmSlot();
	void startSystemSlot();
	void stopSystemSlot();
	void endSystemSlot();
	void changeTaskSlot(int t);
	void setArmXYZ(QList<double> XYZOffset);
	void setLevelSlot();
	void setOpenJiaZhua();

	void changeAGVModeslot(int mode);
	void forwardslot();
	void forwardStopslot();
	void retreatslot();
	void retreatStopslot();
	void leftRotateslot();
	void leftRotateStopslot();
	void rightRotateslot();
	void rightRotateStopslot();
	void moveAgv(int stationid);
	void agvStop();
	void widgetmovej(float pose[6]);
	void robotEnable();

	void setActionID(QList<float> idqueue);
};

