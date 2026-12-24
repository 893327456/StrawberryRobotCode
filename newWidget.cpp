#include "newWidget.h"

newWidget::newWidget()
{
	//this->resize(934, 634);
	this->resize(1280, 800);
	//robotStatusPixmap = new QPixmap("C:/Users/IPC/Desktop/image/noenable.jpg");
	//robotStatusLabel = new QLabel(this);
	//robotStatusLabel->setGeometry(QRect(500, 00, 54, 50));
	//robotStatusLabel->setPixmap((*robotStatusPixmap).scaled(robotStatusLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
	this->setWindowTitle(QString::fromLocal8Bit("深慧视科技有限公司"));
	this->setWindowIcon(QIcon("../image/windowsIcon.png"));
	QPalette pal(this->palette());
	//QColor color("#4CAF50");
	pal.setColor(QPalette::Window, QColor(147, 148, 150));
	this->setAutoFillBackground(true);
	this->setPalette(pal);
	horizontalLayoutWidget = new QWidget(this);
	horizontalLayoutWidget->setObjectName(QString::fromUtf8("horizontalLayoutWidget"));
	horizontalLayoutWidget->setGeometry(QRect(770, 0, 150, 51));
	horizontalLayoutWidget->setStyleSheet("background-color:black;color:orange;border-radius:10px;font-size:20px");
	//horizontalLayoutWidget->setStyleSheet("background-color:black;QLabel:font-color:orange;");
	horizontalLayout = new QHBoxLayout(horizontalLayoutWidget);
	horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
	horizontalLayout->setContentsMargins(0, 0, 0, 0);
	label = new QLabel(horizontalLayoutWidget);
	label->setObjectName(QString::fromUtf8("label"));
	label->setText(QString::fromLocal8Bit("电量:"));
	powerLabel = new QLabel(horizontalLayoutWidget);
	horizontalLayout->addSpacing(35);
	horizontalLayout->addWidget(label);
	horizontalLayout->addWidget(powerLabel);
	horizontalLayout->addSpacing(35);


	labelING = new QLabel(horizontalLayoutWidget);
	QPixmap chongdianPixmap("../image/chongdianING.png");
	//cameraStatusLabel = new QLabel(this);
	labelING->setPixmap((chongdianPixmap).scaled(labelING->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
	labelING->hide();
	horizontalLayout->addWidget(labelING);

	iconLabel = new QLabel(this);
	iconLabel->setGeometry(QRect(1100, 0, 412, 45));
	iconLabel->setPixmap(QPixmap("../image/shsicon.png").scaled(iconLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));


	rw = new robotWidget();
	tabWidget = new QTabWidget(this);
	tabWidget->setGeometry(QRect(0, 0, width()+150, height()+50));

	//tabWidget->setTabText(0, "主界面");
	//tabWidget->setTabText(1, "控制界面");
	//myWidget* mw = new myWidget();
	cameraStatusLabel = new QLabel();
	robotStatusLabel = new QLabel();
	chargeLabel = new QLabel();
	toolButton = new QToolButton();
	mw = new mainTabWidget();
	aw = new AGVWidget();
	cw = new caizhaiWidget();
	QWidget* tab = new QWidget();
	QWidget* tab1 = new QWidget();
	QWidget* tab2 = new QWidget();
	QWidget* tab3 = new QWidget();
	tabWidget->setDocumentMode(true);
	tabWidget->addTab(mw, QString::fromLocal8Bit("采集任务"));
	tabWidget->addTab(rw, QString::fromLocal8Bit("机器人"));
	tabWidget->addTab(cw, QString::fromLocal8Bit("采摘测试"));
	tabWidget->addTab(aw, QString::fromLocal8Bit("底座小车"));
	tabWidget->tabBar()->setStyleSheet("QTabBar::tab {"
		"  min-width: " + QString::number(150) + "px;"
		"  max-width: " + QString::number(200) + "px;"
		"  min-height: 50px;"
		"  max-height: 100px;"
		"	background:transparent;"
		"color: white;"
		"}"
		"QTabBar::tab:selected"
		"{"
		"	color:orange;"
		"	font-size:15px;"
		"	font-weight:bold;"
		"	background-color:rgb(66,65,65);"
		"}"
	);
	connect(signalClass::instance(), &signalClass::Battery, this, &newWidget::setShowBattery);
	connect(signalClass::instance(), &signalClass::theSiganlSetTask, this, &newWidget::setTaskStatus);
	connect(toolButton, &QToolButton::clicked, this, &newWidget::changeAGVMode);

	
	//tabWidget->tabBar()->setMinimumHeight(200);
	//tabWidget->setTabPosition(QTabWidget::West);
	//TabBar* tb = new TabBar();
	
	//tabWidget->addTab(tb, QString::fromLocal8Bit("参数设置"));
	//tabWidget->addTab(new TabBar, "端口管理");
	//tabWidget->addTab(new TabBar, "用户管理");

}

void newWidget::setShowBattery(int a)
{
	powerLabel->setText(QString::number(a));
	//lcdNumber->display(a);
}

void newWidget::paintEvent(QPaintEvent*)
{
	return;
	QPainter painter(this);
	painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
	painter.save();
	QColor slotColor;
	slotColor.setNamedColor("#213b4a");
	painter.setPen(Qt::NoPen);
	painter.setBrush(slotColor);
	painter.setBrush(QColor(255,255,255));
	QRect rect(0, 0, width(), 50);
	painter.drawRect(rect);
	QRect rect1(670, 0, 100, height());
	painter.drawRect(QRect(width()-70, 0, 70, height()));
	//QRect rectbar(width() / 3, height() - 37.5, width() * 2 / 3 - 20, 25);
	//painter.setBrush(slotColor);
	//painter.drawRoundedRect(rectbar, 5, 5);
	painter.restore();

	int a = 0;
}

void newWidget::setRobotStatus(bool s)
{
	if (s)
	{
		QPixmap robotStatusPixmap("../image/enable.jpg");
		//robotStatusLabel = new QLabel(this);
		robotStatusLabel->setGeometry(QRect(width() - 68, 50 + 50 + 42, 67, 62));
		robotStatusLabel->setPixmap((robotStatusPixmap).scaled(robotStatusLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
		rw->setEnabled(true);
	}
	else
	{
		QPixmap robotStatusPixmap("../image/noenable.jpg");
		//robotStatusLabel = new QLabel(this);
		robotStatusLabel->setGeometry(QRect(width() - 68, 50 + 50 + 42, 67, 62));
		robotStatusLabel->setPixmap((robotStatusPixmap).scaled(robotStatusLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
		rw->setEnabled(false);
	}
	rw->setEnabled(true);
}


void newWidget::setCameraStatus(bool s)
{
	if (s)
	{
		QPixmap cameraStatusPixmap("../image/enablecamera.png");
		//cameraStatusLabel = new QLabel(this);
		cameraStatusLabel->setGeometry(QRect(width() - 62, 50 + 50, 54, 50));
		cameraStatusLabel->setPixmap((cameraStatusPixmap).scaled(cameraStatusLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
		//rw->setEnabled(true);
	}
	else
	{
		QPixmap cameraStatusPixmap("../image/noenablecamera.png");
		//cameraStatusLabel = new QLabel(this);
		cameraStatusLabel->setGeometry(QRect(width() - 62, 50 + 50, 54, 50));
		cameraStatusLabel->setPixmap((cameraStatusPixmap).scaled(cameraStatusLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
		//rw->setEnabled(false);
	}
}

void  newWidget::setTaskStatus(int t, int s)
{
	if (t == 0)
	{
		caizhaiStatus = s;
	}
	if (t == 1)
	{
		if (s == 3)
		{
			chongdianStatus = 1;
			labelING->show();
		}
		else
		{
			chongdianStatus = 0;
			labelING->hide();
		}
	}
	emit signalClass::instance()->theSignalSetTaskStatus(chongdianStatus | caizhaiStatus);
}

void newWidget::setAGVStatus(int s)
{
	AGVMode = s;
	if (s == ROS)
	{
		QPixmap cameraStatusPixmap("../image/ROS.png");
		toolButton->setIcon(QIcon(cameraStatusPixmap));
		toolButton->setIconSize(toolButton->size());
		toolButton->setGeometry(QRect(width() - 60, 50, 44, 40));
	}
	else
	{
		QPixmap cameraStatusPixmap("../image/shoudong.png");
		toolButton->setIcon(QIcon(cameraStatusPixmap));
		toolButton->setIconSize(toolButton->size());
		toolButton->setGeometry(QRect(width() - 60, 50, 44, 40));
	}
	signalClass::instance()->signalchangeAGVMode(AGVMode);
}


void newWidget::setChargeStatus(int s)
{
	if (s)
	{
		QPixmap cameraStatusPixmap("../image/chongdianzhuang.jpg");
		//cameraStatusLabel = new QLabel(this);
		chargeLabel->setGeometry(QRect(width() - 62, 50 + 50 + 42 + 60, 54, 50));
		chargeLabel->setPixmap((cameraStatusPixmap).scaled(chargeLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
		//rw->setEnabled(true);
	}
	else
	{
		QPixmap cameraStatusPixmap("../image/chongdianzhuangerror.jpg");
		//cameraStatusLabel = new QLabel(this);
		chargeLabel->setGeometry(QRect(width() - 62, 50 + 50 + 42 + 60, 54, 50));
		chargeLabel->setPixmap((cameraStatusPixmap).scaled(chargeLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
		//rw->setEnabled(false);
	}
}


void newWidget::changeAGVMode()
{
	if (AGVMode == ROS)
	{
		AGVMode = Hand;
	}
	else if(AGVMode == Hand)
	{
		AGVMode = ROS;
	}
	setAGVStatus(AGVMode);
}


newWidget::~newWidget()
{
	delete robotStatusLabel;
	delete cameraStatusLabel;
	delete chargeLabel;		//充电桩状态图标
	delete toolButton;
	delete robotStatusPixmap;
	delete horizontalLayoutWidget;
	delete rw;
	delete mw;
	delete aw;
	delete cw;
	delete tabWidget;
}

TabBar::TabBar()
{

}


TabBar::~TabBar()
{

}

void TabBar::paintEvent(QPaintEvent*)
{
	QStylePainter painter(this);
	QStyleOptionTab opt;

	for (int i = 0; i < count(); i++)
	{
		initStyleOption(&opt, i);
		painter.drawControl(QStyle::CE_TabBarTabShape, opt);
		painter.save();

		QSize s = opt.rect.size();
		s.transpose();
		QRect r(QPoint(), s);
		r.moveCenter(opt.rect.center());
		opt.rect = r;

		QPoint c = tabRect(i).center();
		painter.translate(c);
		painter.rotate(90);
		painter.translate(-c);
		painter.drawControl(QStyle::CE_TabBarTabLabel, opt);
		painter.restore();
	}
}



