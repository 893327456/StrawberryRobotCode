#include "widgetAction.h"

widgetAction::widgetAction()
{
	pw.show();
	//pw.showFullScreen();
	nw = new newWidget();
	nw->setAGVStatus(77);
	th = new QThread();
	ca = new controlAction();
	nw->rw->robot = &(ca->mr);
	nw->cw->ci = &ca->ci;
	nw->cw->robot = &(ca->mr);
	//ca->SystemPrepare();
	ca->moveToThread(th);
	connect(th, &QThread::started, ca, &controlAction::SystemPrepare);
	connect(signalClass::instance(), &signalClass::updateMainWidget, this, &widgetAction::toMainUI);
	connect(signalClass::instance(), &signalClass::theSignalSetDragStatus, this, &widgetAction::setRobotDragSlot);
	connect(signalClass::instance(), &signalClass::signalGetPose, this, &widgetAction::getRobotPose);
	connect(signalClass::instance(), &signalClass::signalClearAlarm, this, &widgetAction::clearAlarmSlot);
	connect(signalClass::instance(), &signalClass::signalStartSystem, this, &widgetAction::startSystemSlot);
	connect(signalClass::instance(), &signalClass::signalStopSystem, this, &widgetAction::stopSystemSlot);

	connect(signalClass::instance(), &signalClass::signalchangeAGVMode, this, &widgetAction::changeAGVModeslot);
	connect(signalClass::instance(), &signalClass::signalforward, this, &widgetAction::forwardslot);
	connect(signalClass::instance(), &signalClass::signalforwardStop, this, &widgetAction::forwardStopslot);
	connect(signalClass::instance(), &signalClass::signalretreat, this, &widgetAction::retreatslot);
	connect(signalClass::instance(), &signalClass::signalretreatStop, this, &widgetAction::retreatStopslot);
	connect(signalClass::instance(), &signalClass::signalleftRotate, this, &widgetAction::leftRotateslot);
	connect(signalClass::instance(), &signalClass::signalleftRotateStop, this, &widgetAction::leftRotateStopslot);
	connect(signalClass::instance(), &signalClass::signalrightRotate, this, &widgetAction::rightRotateslot);
	connect(signalClass::instance(), &signalClass::signalrightRotateStop, this, &widgetAction::rightRotateStopslot);
	connect(signalClass::instance(), &signalClass::signalAGVMoveStation, this, &widgetAction::moveAgv);
	connect(signalClass::instance(), &signalClass::signalAGVROSStop, this, &widgetAction::agvStop);
	connect(signalClass::instance(), &signalClass::signalMoveJ, this, &widgetAction::widgetmovej);
	connect(signalClass::instance(), &signalClass::signalRobotEnable, this, &widgetAction::robotEnable);
	connect(signalClass::instance(), &signalClass::theSiganlStop, this, &widgetAction::stopSystemSlot);
	connect(signalClass::instance(), &signalClass::signalChangeTask, this, &widgetAction::changeTaskSlot);
	connect(signalClass::instance(), &signalClass::signalSetXYZOffset, this, &widgetAction::setArmXYZ);
	connect(signalClass::instance(), &signalClass::sigalSetTaskID, this, &widgetAction::setActionID);
	connect(signalClass::instance(), &signalClass::theSignalXieHuo, this, &widgetAction::endSystemSlot);
	connect(signalClass::instance(), &signalClass::sigalSetSizeMaturityLevel, this, &widgetAction::setLevelSlot);
	connect(signalClass::instance(), &signalClass::theSignalOpenJiaZhua, this, &widgetAction::setOpenJiaZhua);
	th->start();
}


void widgetAction::toMainUI()
{
	pw.close();
	nw->setRobotStatus(ca->mr.connectStatus);
	nw->setCameraStatus(ca->cameraStatus);
	nw->setChargeStatus(1);
	nw->setAGVStatus(ROS);
	//ca->mr.setFruitDropPoint(nw->rw->fangguoPose1, nw->rw->fangguoPose2, nw->rw->rowNum, nw->rw->colNum);
	//nw->rw->
	//nw->show();
	//nw->setWindowFlags(Qt::Window);
	nw->showMaximized();
	QSize s = nw->size();
	int fgfgfh = 0;
}

void widgetAction::clearAlarmSlot()
{
	ca->mr.ClearError();
}

void widgetAction::setRobotDragSlot(bool s)
{
	ca->mr.setDrag(s);
}

void widgetAction::getRobotPose(int id)
{
	ca->mr.weizhiID = id;
	ca->mr.getPose(1, 2);

}

void widgetAction::startSystemSlot()
{
	nw->cw->getOffset(ca->mr.xoffset, ca->mr.yoffset, ca->mr.zoffset);
	ca->mr.setFruitDropPoint(nw->rw->fangguoPose1, nw->rw->fangguoPose2, nw->rw->rowNum, nw->rw->colNum);
	ca->SystemStart();
}

void widgetAction::endSystemSlot()
{
	ca->SystemENDING();
}

void widgetAction::changeTaskSlot(int t)
{
	ca->actionID = t;
}

void widgetAction::setArmXYZ(QList<double> XYZOffset)
{
	float pose[6] = {  XYZOffset[0],XYZOffset[1],XYZOffset[2],
						ca->mr.currentArmPose[3] ,ca->mr.currentArmPose[4] ,ca->mr.currentArmPose[5] };
	ca->mr.widgetMovJ(pose);
}

void widgetAction::setActionID(QList<float> idqueue)
{
	while (idqueue.size() != 0)
	{
		ca->th.actionIDVec.push(idqueue.front());
		idqueue.pop_front();
	}
}

void widgetAction::stopSystemSlot()
{
	ca->SystemStop();
}

void widgetAction::changeAGVModeslot(int mode)
{
	ca->agvChangeMode(mode);
}

void widgetAction::forwardslot()
{
	ca->agvforward();
}

void widgetAction::forwardStopslot()
{
	ca->agvforwardStop();
}

void widgetAction::retreatslot()
{
	ca->agvretreat();
}

void widgetAction::retreatStopslot()
{
	ca->agvretreatStop();
}
void widgetAction::leftRotateslot()
{
	ca->agvleftRotate();
}
void widgetAction::leftRotateStopslot()
{
	ca->agvleftRotateStop();
}
void widgetAction::rightRotateslot()
{
	ca->agvrightRotate();
}
void widgetAction::rightRotateStopslot()
{
	ca->agvrightRotateStop();
}

void widgetAction::agvStop()
{
	ca->agvROSStop();
}

void widgetAction::moveAgv(int stationid)
{
	ca->agvP2P(stationid);
}

void widgetAction::widgetmovej(float pose[6])
{
	ca->mr.widgetMovJ(pose);
}

void widgetAction::robotEnable()
{
	ca->mr.enableRobot();
}

void widgetAction::setOpenJiaZhua()
{
	ca->ja.open();
}

void widgetAction::setLevelSlot()
{
	int size = 0, maturityLevel = 0;
	nw->mw->getSizeMaturityLevel(size, maturityLevel);
	ca->chooseModel = nw->mw->getModelLevel();
	ca->maturityLevel = maturityLevel;
	ca->sizeLevel = size;
}


widgetAction::~widgetAction()
{
	//delete ca;
	th->quit();
	th->wait();
	delete th;
	delete nw;
}

