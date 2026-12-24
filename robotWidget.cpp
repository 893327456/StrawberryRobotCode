#include "robotWidget.h"
#include <regex>

robotWidget::robotWidget()
{
	this->resize(834, 574);
	this->buttonx = 150;
	this->buttony = 80;
	QPixmap jianPixmap("../image/jian.png");
	QPixmap jiaPixmap("../image/jia.png");
	pushButton = new QPushButton(this);
	pushButton->setObjectName(QString::fromUtf8("pushButton"));
	pushButton->setGeometry(QRect(700, 480, 71, 51));

	horizontalLayoutWidget = new QWidget(this);
	horizontalLayoutWidget->setObjectName(QString::fromUtf8("horizontalLayoutWidget"));
	horizontalLayoutWidget->setGeometry(QRect(30, 430, 601, 101));
	horizontalLayout = new QHBoxLayout(horizontalLayoutWidget);
	horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
	horizontalLayout->setContentsMargins(0, 0, 0, 0);
	pushButton_2 = new QPushButton(horizontalLayoutWidget);
	pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));

	horizontalLayout->addWidget(pushButton_2);

	lineEdit = new QLineEdit(horizontalLayoutWidget);
	lineEdit->setObjectName(QString::fromUtf8("lineEdit"));

	horizontalLayout->addWidget(lineEdit);
	lineEdit->setFixedHeight(30);
	pushButton_2->setFixedHeight(30);
	horizontalLayout->setStretchFactor(pushButton_2, 1);
	horizontalLayout->setStretchFactor(lineEdit, 5);

	horizontalLayoutWidget_2 = new QWidget(this);
	horizontalLayoutWidget_2->setObjectName(QString::fromUtf8("horizontalLayoutWidget_2"));
	horizontalLayoutWidget_2->setGeometry(QRect(30, 500, 601, 51));
	horizontalLayout_2 = new QHBoxLayout(horizontalLayoutWidget_2);
	horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
	horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
	pushButton_3 = new QPushButton(horizontalLayoutWidget_2);
	pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));

	horizontalLayout_2->addWidget(pushButton_3);

	lineEdit_2 = new QLineEdit(horizontalLayoutWidget_2);
	lineEdit_2->setObjectName(QString::fromUtf8("lineEdit_2"));

	horizontalLayout_2->addWidget(lineEdit_2);
	lineEdit_2->setFixedHeight(30);
	pushButton_3->setFixedHeight(30);
	horizontalLayout_2->setStretchFactor(pushButton_3, 1);
	horizontalLayout_2->setStretchFactor(lineEdit_2, 5);

	horizontalLayoutWidget_3 = new QWidget(this);
	horizontalLayoutWidget_3->setObjectName(QString::fromUtf8("horizontalLayoutWidget_3"));
	horizontalLayoutWidget_3->setGeometry(QRect(30, 20, 160, 51));
	horizontalLayout_3 = new QHBoxLayout(horizontalLayoutWidget_3);
	horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
	horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
	label_2 = new QLabel(horizontalLayoutWidget_3);
	label_2->setObjectName(QString::fromUtf8("label_2"));

	horizontalLayout_3->addWidget(label_2);

	label = new QLabel(horizontalLayoutWidget_3);
	label->setObjectName(QString::fromUtf8("label"));

	horizontalLayout_3->addWidget(label);

	horizontalLayoutWidget_4 = new QWidget(this);
	horizontalLayoutWidget_4->setObjectName(QString::fromUtf8("horizontalLayoutWidget_4"));
	horizontalLayoutWidget_4->setGeometry(QRect(30, 200, 601, 280));
	horizontalLayout_4 = new QHBoxLayout(horizontalLayoutWidget_4);
	horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
	horizontalLayout_4->setContentsMargins(0, 0, 0, 0);

	pushButton_4 = new QPushButton(horizontalLayoutWidget_4);
	pushButton_4->setObjectName(QString::fromUtf8("pushButton_4"));
	horizontalLayout_4->addWidget(pushButton_4);

	lineEdit_3 = new QLineEdit(horizontalLayoutWidget_4);
	lineEdit_3->setObjectName(QString::fromUtf8("lineEdit_3"));

	horizontalLayout_4->addWidget(lineEdit_3);
	lineEdit_3->setFixedHeight(30);
	pushButton_4->setFixedHeight(30);
	horizontalLayout_4->setStretchFactor(pushButton_4, 1);
	horizontalLayout_4->setStretchFactor(lineEdit_3, 5);


	textEdit = new QTextEdit(this);
	textEdit->setObjectName(QString::fromUtf8("textEdit"));
	textEdit->setGeometry(QRect(400, 10, 221, 71));
	//textEdit->setText("(x,y,z,rx,ry,rz):-443.251,533.871,707.850,-178.829,-64.924,121.750");
	//QFont font;
	//font.setFamily("Arial"); // 设置字体家族，可以改为其他你喜欢的字体
	//font.setPixelSize(15);
	textEdit->setFrameShape(QFrame::NoFrame);
	textEdit->setReadOnly(true);
	//textEdit->setFont(font);
	horizontalLayoutWidget_5 = new QWidget(this);
	horizontalLayoutWidget_5->setObjectName(QString::fromUtf8("horizontalLayoutWidget_5"));
	horizontalLayoutWidget_5->setGeometry(QRect(40, 400, 321, 61));
	horizontalLayout_5 = new QHBoxLayout(horizontalLayoutWidget_5);
	horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
	horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
	label_3 = new QLabel(horizontalLayoutWidget_5);
	label_3->setObjectName(QString::fromUtf8("label_3"));

	horizontalLayout_5->addWidget(label_3);

	spinBox = new QSpinBox(horizontalLayoutWidget_5);
	spinBox->setObjectName(QString::fromUtf8("spinBox"));

	horizontalLayout_5->addWidget(spinBox);

	label_4 = new QLabel(horizontalLayoutWidget_5);
	label_4->setObjectName(QString::fromUtf8("label_4"));

	horizontalLayout_5->addWidget(label_4);

	spinBox_2 = new QSpinBox(horizontalLayoutWidget_5);
	spinBox_2->setObjectName(QString::fromUtf8("spinBox_2"));

	horizontalLayout_5->addWidget(spinBox_2);

	label_3->setFixedHeight(30);
	label_4->setFixedHeight(30);
	spinBox->setFixedHeight(30);
	spinBox_2->setFixedHeight(30);

	gridLayoutWidget = new QWidget(this);
	gridLayoutWidget->setObjectName(QString::fromUtf8("gridLayoutWidget"));
	gridLayoutWidget->setGeometry(QRect(30, 120, 221, 201));
	gridLayout = new QGridLayout(gridLayoutWidget);
	gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
	gridLayout->setContentsMargins(0, 0, 0, 0);
	pushButton_6 = new QPushButton(gridLayoutWidget);
	pushButton_6->setObjectName(QString::fromUtf8("pushButton_6"));

	gridLayout->addWidget(pushButton_6, 1, 0, 1, 1);

	pushButton_7 = new QPushButton(gridLayoutWidget);
	pushButton_7->setObjectName(QString::fromUtf8("pushButton_7"));

	gridLayout->addWidget(pushButton_7, 2, 0, 1, 1);

	spinBox_3 = new QSpinBox(gridLayoutWidget);
	spinBox_3->setObjectName(QString::fromUtf8("spinBox_3"));
	spinBox_3->setRange(1, 100);
	gridLayout->addWidget(spinBox_3, 2, 1, 1, 1);

	pushButton_5 = new QPushButton(gridLayoutWidget);
	pushButton_5->setObjectName(QString::fromUtf8("pushButton_5"));

	gridLayout->addWidget(pushButton_5, 0, 0, 1, 1);

	pushButton_8 = new QPushButton(gridLayoutWidget);
	pushButton_8->setObjectName(QString::fromUtf8("pushButton_8"));

	gridLayout->addWidget(pushButton_8, 3, 0, 1, 1);

	pushButton_9 = new QPushButton(gridLayoutWidget);
	pushButton_9->setObjectName(QString::fromUtf8("pushButton_9"));
	gridLayout->addWidget(pushButton_9, 1, 1, 1, 1);

	pushButton_10 = new QPushButton(gridLayoutWidget);
	pushButton_10->setObjectName(QString::fromUtf8("pushButton_9"));
	gridLayout->addWidget(pushButton_10, 0, 1, 1, 1);

	comboBox = new QComboBox(gridLayoutWidget);
	comboBox->setObjectName(QString::fromUtf8("comboBox"));
	comboBox->addItem(QString::fromLocal8Bit("等级一"));
	comboBox->addItem(QString::fromLocal8Bit("等级二"));
	comboBox->addItem(QString::fromLocal8Bit("等级三"));
	comboBox->addItem(QString::fromLocal8Bit("等级四"));
	comboBox->addItem(QString::fromLocal8Bit("等级五"));
	gridLayout->addWidget(comboBox, 3, 1, 1, 1);
	pushButton_5->setFixedHeight(30);
	pushButton_6->setFixedHeight(30);
	pushButton_7->setFixedHeight(30);
	pushButton_8->setFixedHeight(30);
	pushButton_9->setFixedHeight(30);
	pushButton_10->setFixedHeight(30);
	spinBox_3->setFixedHeight(30);
	comboBox->setFixedHeight(30);

	gridLayoutWidget_2 = new QWidget(this);
	gridLayoutWidget_2->setObjectName(QString::fromUtf8("gridLayoutWidget_2"));
	gridLayoutWidget_2->setGeometry(QRect(230, 110, 408, 121));
	gridLayout_2 = new QGridLayout(gridLayoutWidget_2);
	gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
	gridLayout_2->setContentsMargins(0, 0, 0, 0);
	toolButton_3 = new QToolButton(gridLayoutWidget_2);
	toolButton_3->setObjectName(QString::fromUtf8("toolButton_3"));
	toolButton_3->setIcon(QIcon(jianPixmap));
	toolButton_3->resize(jianPixmap.size());
	gridLayout_2->addWidget(toolButton_3, 0, 5, 1, 1);

	toolButton_5 = new QToolButton(gridLayoutWidget_2);
	toolButton_5->setObjectName(QString::fromUtf8("toolButton_5"));
	toolButton_5->setIcon(QIcon(jianPixmap));
	toolButton_5->resize(jianPixmap.size());

	gridLayout_2->addWidget(toolButton_5, 1, 1, 1, 1);

	toolButton_6 = new QToolButton(gridLayoutWidget_2);
	toolButton_6->setObjectName(QString::fromUtf8("toolButton_6"));
	toolButton_6->setIcon(QIcon(jiaPixmap));
	toolButton_6->resize(jiaPixmap.size());

	gridLayout_2->addWidget(toolButton_6, 1, 3, 1, 1);

	label_7 = new QLabel(gridLayoutWidget_2);
	label_7->setObjectName(QString::fromUtf8("label_7"));
	label_7->setText("J2");
	label_7->setAlignment(Qt::AlignRight);
	gridLayout_2->addWidget(label_7, 0, 4, 1, 1);

	label_j2 = new QLabel(gridLayoutWidget_2);
	label_j2->setObjectName(QString::fromUtf8("label_j2"));
	label_j2->setAlignment(Qt::AlignHCenter);
	gridLayout_2->addWidget(label_j2, 0, 6, 1, 1);

	toolButton_4 = new QToolButton(gridLayoutWidget_2);
	toolButton_4->setObjectName(QString::fromUtf8("toolButton_4"));
	toolButton_4->setIcon(QIcon(jiaPixmap));
	toolButton_4->resize(jiaPixmap.size());

	gridLayout_2->addWidget(toolButton_4, 0, 7, 1, 1);

	toolButton = new QToolButton(gridLayoutWidget_2);
	toolButton->setObjectName(QString::fromUtf8("toolButton"));
	toolButton->setIcon(QIcon(jianPixmap));
	toolButton->resize(jianPixmap.size());
	//toolButton->setMask(QBitmap(jianPixmap.mask()));

	//toolButton->setStyleSheet("border-image: url(:/init.png);");


	QPushButton* testpu = new QPushButton();
	testpu->resize(jianPixmap.size());
	testpu->setMask(QBitmap(jianPixmap.mask()));
	testpu->setIcon(QIcon(jianPixmap));
	//testpu->setStyleSheet("border-image: url(C:/Users/IPC/Desktop/image/jian.png);");

	gridLayout_2->addWidget(toolButton, 0, 1, 1, 1);

	toolButton_8 = new QToolButton(gridLayoutWidget_2);
	toolButton_8->setObjectName(QString::fromUtf8("toolButton_8"));
	toolButton_8->setIcon(QIcon(jiaPixmap));
	toolButton_8->resize(jiaPixmap.size());

	gridLayout_2->addWidget(toolButton_8, 1, 7, 1, 1);

	label_j1 = new QLabel(gridLayoutWidget_2);
	label_j1->setObjectName(QString::fromUtf8("label_j1"));
	label_j1->setAlignment(Qt::AlignHCenter);
	gridLayout_2->addWidget(label_j1, 0, 2, 1, 1);

	label_9 = new QLabel(gridLayoutWidget_2);
	label_9->setObjectName(QString::fromUtf8("label_9"));
	label_9->setText("J3");
	label_9->setAlignment(Qt::AlignRight);
	gridLayout_2->addWidget(label_9, 1, 0, 1, 1);

	label_j3 = new QLabel(gridLayoutWidget_2);
	label_j3->setObjectName(QString::fromUtf8("label_j3"));
	label_j3->setAlignment(Qt::AlignHCenter);
	gridLayout_2->addWidget(label_j3, 1, 2, 1, 1);

	label_11 = new QLabel(gridLayoutWidget_2);
	label_11->setObjectName(QString::fromUtf8("label_11"));
	label_11->setText("J4");
	label_11->setAlignment(Qt::AlignRight);
	gridLayout_2->addWidget(label_11, 1, 4, 1, 1);

	label_5 = new QLabel(gridLayoutWidget_2);
	label_5->setObjectName(QString::fromUtf8("label_5"));
	label_5->setText("J1");
	label_5->setAlignment(Qt::AlignRight);
	gridLayout_2->addWidget(label_5, 0, 0, 1, 1);

	label_j4 = new QLabel(gridLayoutWidget_2);
	label_j4->setObjectName(QString::fromUtf8("label_j4"));
	label_j4->setAlignment(Qt::AlignHCenter);
	gridLayout_2->addWidget(label_j4, 1, 6, 1, 1);

	toolButton_7 = new QToolButton(gridLayoutWidget_2);
	toolButton_7->setObjectName(QString::fromUtf8("toolButton_7"));
	toolButton_7->setIcon(QIcon(jianPixmap));
	toolButton_7->resize(jiaPixmap.size());

	gridLayout_2->addWidget(toolButton_7, 1, 5, 1, 1);

	toolButton_2 = new QToolButton(gridLayoutWidget_2);
	toolButton_2->setObjectName(QString::fromUtf8("toolButton_2"));
	toolButton_2->setIcon(QIcon(jiaPixmap));
	toolButton_2->resize(jiaPixmap.size());
	gridLayout_2->addWidget(toolButton_2, 0, 3, 1, 1);

	label_13 = new QLabel(gridLayoutWidget_2);
	label_13->setObjectName(QString::fromUtf8("label_13"));
	label_13->setText("J5");
	label_13->setAlignment(Qt::AlignRight);
	gridLayout_2->addWidget(label_13, 2, 0, 1, 1);

	label_j5 = new QLabel(gridLayoutWidget_2);
	label_j5->setObjectName(QString::fromUtf8("label_j5"));
	label_j5->setAlignment(Qt::AlignHCenter);
	gridLayout_2->addWidget(label_j5, 2, 2, 1, 1);

	label_15 = new QLabel(gridLayoutWidget_2);
	label_15->setObjectName(QString::fromUtf8("label_15"));
	label_15->setText("J6");
	label_15->setAlignment(Qt::AlignRight);
	gridLayout_2->addWidget(label_15, 2, 4, 1, 1);

	label_j6 = new QLabel(gridLayoutWidget_2);
	label_j6->setObjectName(QString::fromUtf8("label_j6"));
	label_j6->setAlignment(Qt::AlignHCenter);
	gridLayout_2->addWidget(label_j6, 2, 6, 1, 1);

	toolButton_9 = new QToolButton(gridLayoutWidget_2);
	toolButton_9->setObjectName(QString::fromUtf8("toolButton_9"));
	toolButton_9->setIcon(QIcon(jianPixmap));
	toolButton_9->resize(jianPixmap.size());

	gridLayout_2->addWidget(toolButton_9, 2, 1, 1, 1);

	toolButton_10 = new QToolButton(gridLayoutWidget_2);
	toolButton_10->setObjectName(QString::fromUtf8("toolButton_10"));
	toolButton_10->setIcon(QIcon(jiaPixmap));
	toolButton_10->resize(jiaPixmap.size());

	gridLayout_2->addWidget(toolButton_10, 2, 3, 1, 1);

	toolButton_11 = new QToolButton(gridLayoutWidget_2);
	toolButton_11->setObjectName(QString::fromUtf8("toolButton_11"));
	toolButton_11->setIcon(QIcon(jianPixmap));
	toolButton_11->resize(jianPixmap.size());

	gridLayout_2->addWidget(toolButton_11, 2, 5, 1, 1);

	toolButton_12 = new QToolButton(gridLayoutWidget_2);
	toolButton_12->setObjectName(QString::fromUtf8("toolButton_12"));
	toolButton_12->setIcon(QIcon(jiaPixmap));
	toolButton_12->resize(jiaPixmap.size());

	gridLayout_2->addWidget(toolButton_12, 2, 7, 1, 1);


	QFile file("./qssfile/myqss.qss");//绝对路径
	file.open(QFile::ReadOnly);
	this->setStyleSheet(file.readAll());

	string p1 = read_ini("./config.ini", "fangguo", "weizhi1");
	string p2 = read_ini("./config.ini", "fangguo", "weizhi2");
	string row = read_ini("./config.ini", "fangguo", "rownum");
	string col = read_ini("./config.ini", "fangguo", "colnum");
	analysisStr(p1, p2);
	rowNum = atoi(row.c_str());
	colNum = atoi(col.c_str());
	lineEdit->setText(QString::fromLocal8Bit(p1.c_str()));
	lineEdit_2->setText(QString::fromLocal8Bit(p2.c_str()));

	label_j1->setText(QString::fromLocal8Bit("0°"));
	label_j2->setText(QString::fromLocal8Bit("0°"));
	label_j3->setText(QString::fromLocal8Bit("0°"));
	label_j4->setText(QString::fromLocal8Bit("0°"));
	label_j5->setText(QString::fromLocal8Bit("0°"));
	label_j6->setText(QString::fromLocal8Bit("0°"));
	label->setText(QString::fromLocal8Bit("无"));
	label_2->setText(QString::fromLocal8Bit("当前状态:"));
	label_3->setText(QString::fromLocal8Bit("X放果数量:"));
	label_4->setText(QString::fromLocal8Bit("Y放果数量:"));
	pushButton->setText(QString::fromLocal8Bit("保存"));
	pushButton_2->setText(QString::fromLocal8Bit("获得放果点1"));
	pushButton_3->setText(QString::fromLocal8Bit("获得放果点2"));
	pushButton_4->setText(QString::fromLocal8Bit("运行至"));
	pushButton_5->setText(QString::fromLocal8Bit("清除报警"));
	pushButton_6->setText(QString::fromLocal8Bit("机械臂使能"));
	pushButton_7->setText(QString::fromLocal8Bit("全局速度设定"));
	pushButton_8->setText(QString::fromLocal8Bit("碰撞等级设定"));
	pushButton_9->setText(QString::fromLocal8Bit("机器人急停"));
	pushButton_10->setText(QString::fromLocal8Bit("打开夹爪"));
	//pushButton_4->setSizePolicy(QSizePolicy::Expanding);

	spinBox->setValue(rowNum);
	spinBox_2->setValue(colNum);
	connect(pushButton_2, &QPushButton::clicked, this, &robotWidget::getCurrentXYZ1);
	connect(pushButton_3, &QPushButton::clicked, this, &robotWidget::getCurrentXYZ2);
	connect(pushButton, &QPushButton::clicked, this, &robotWidget::savePlace);
	connect(pushButton_5, &QPushButton::clicked, this, &robotWidget::clearAlarm);
	connect(pushButton_4, &QPushButton::clicked, this, &robotWidget::setPose);
	connect(pushButton_6, &QPushButton::clicked, this, &robotWidget::enable);
	connect(pushButton_10, &QPushButton::clicked, this, &robotWidget::openJiaZhua);
	connect(signalClass::instance(), &signalClass::theSignalSetPose, this, &robotWidget::setPlace1Pose);
	connect(spinBox, QOverload<int>::of(& QSpinBox::valueChanged), this, &robotWidget::setXNum);
	connect(spinBox_2, QOverload<int>::of(&QSpinBox::valueChanged), this, &robotWidget::setYNum);
	connect(signalClass::instance(), &signalClass::theSignalCloseWait, this, [&]() {delete wa; });
	connect(signalClass::instance(), &signalClass::theSignalSetCurrentPose, this, &robotWidget::setCurrentPose);
	connect(signalClass::instance(), &signalClass::theSignalSetCurrentJoint, this, &robotWidget::setCurrentJoint);
	connect(signalClass::instance(), &signalClass::theSignalSetCurrentRobotMode, this, &robotWidget::setCurrentRobotMode);

	connect(toolButton, &QToolButton::pressed, this, &robotWidget::subJoint1);
	connect(toolButton_2, &QToolButton::pressed, this, &robotWidget::addJoint1);
	connect(toolButton_3, &QToolButton::pressed, this, &robotWidget::subJoint2);
	connect(toolButton_4, &QToolButton::pressed, this, &robotWidget::addJoint2);
	connect(toolButton_5, &QToolButton::pressed, this, &robotWidget::subJoint3);
	connect(toolButton_6, &QToolButton::pressed, this, &robotWidget::addJoint3);
	connect(toolButton_7, &QToolButton::pressed, this, &robotWidget::subJoint4);
	connect(toolButton_8, &QToolButton::pressed, this, &robotWidget::addJoint4);
	connect(toolButton_9, &QToolButton::pressed, this, &robotWidget::subJoint5);
	connect(toolButton_10, &QToolButton::pressed, this, &robotWidget::addJoint5);
	connect(toolButton_11, &QToolButton::pressed, this, &robotWidget::subJoint6);
	connect(toolButton_12, &QToolButton::pressed, this, &robotWidget::addJoint6);

	connect(toolButton, &QToolButton::released, this, &robotWidget::stopMoveJog);
	connect(toolButton_2, &QToolButton::released, this, &robotWidget::stopMoveJog);
	connect(toolButton_3, &QToolButton::released, this, &robotWidget::stopMoveJog);
	connect(toolButton_4, &QToolButton::released, this, &robotWidget::stopMoveJog);
	connect(toolButton_5, &QToolButton::released, this, &robotWidget::stopMoveJog);
	connect(toolButton_6, &QToolButton::released, this, &robotWidget::stopMoveJog);
	connect(toolButton_7, &QToolButton::released, this, &robotWidget::stopMoveJog);
	connect(toolButton_8, &QToolButton::released, this, &robotWidget::stopMoveJog);
	connect(toolButton_9, &QToolButton::released, this, &robotWidget::stopMoveJog);
	connect(toolButton_10, &QToolButton::released, this, &robotWidget::stopMoveJog);
	connect(toolButton_11, &QToolButton::released, this, &robotWidget::stopMoveJog);
	connect(toolButton_12, &QToolButton::released, this, &robotWidget::stopMoveJog);

}

void robotWidget::setXNum()
{
	rowNum = spinBox->value();
}


void robotWidget::setYNum()
{
	colNum = spinBox_2->value();
}

void robotWidget::clearAlarm()
{
	robot->ClearError();
}

void robotWidget::setPose()
{
	string p = lineEdit_3->text().toStdString();
	if (p == "")
	{
		return;
	}
	//istringstream iss(p);
	//string toke;
	//int i = 0;
	//float pose[6] = { 0 };
	//while (getline(iss, toke, ' '))
	//{
	//	pose[i++] = std::atof(toke.c_str());
	//}

	std::regex pattern("([-+]?\\d*\\.?\\d+)");
	std::smatch match;
	std::vector<float> pose;
	while (1)
	{
		if (std::regex_search(p, match, pattern))
		{
			string dfdf = match.str();
			pose.push_back(std::atof(match.str().c_str()));
			p = match.suffix().str();
		}
		else
		{
			break;
		}
	}
	string str;
	if (pose.size() != 6)
	{
		str = "输入错误";
		wa = new WaitAnimation(QString::fromStdString(str));
		wa->show();
		return;
	}
	str = std::to_string(pose[0]) + " " + std::to_string(pose[1]) + " " + std::to_string(pose[2]) + " " +
		std::to_string(pose[3]) + " " + std::to_string(pose[4]) + " " + std::to_string(pose[5]);
	wa = new WaitAnimation(QString::fromStdString(str));
	wa->show();
	float posedouble[6] = { float(pose[0]),float(pose[1]),float(pose[2]),float(pose[3]),float(pose[4]),float(pose[5]) };
	robot->widgetMovJ(posedouble);
	//robot->Movj(posedouble);
}

void robotWidget::openJiaZhua()
{
	emit signalClass::instance()->theSignalOpenJiaZhua();
}

void robotWidget::enable()
{
	robot->enableRobot();
}

void robotWidget::setCurrentPose(QList<float> pose)
{
	QString str = "(x,y,z,rx,ry,rz):" + QString::number(pose[0], 'f', 4) + " " + QString::number(pose[1], 'f', 4) + " " + QString::number(pose[2], 'f', 4) + " " +
		QString::number(pose[3], 'f', 4) + " " + QString::number(pose[4], 'f', 4) + " " + QString::number(pose[5], 'f', 4);
	textEdit->setText(str);
}

void robotWidget::setCurrentRobotMode(string mode)
{
	string str;
	QColor color(Qt::green);
	if (mode == "1")
	{
		str = "初始化";
		color = QColor(Qt::green);
	}
	else if (mode == "2")
	{
		str = "有任意关节的抱闸松开";
	}
	else if (mode == "3")
	{
		str = "本体未上电";
	}
	else if (mode == "4")
	{
		str = "未使能（无抱闸松开）";
		color = QColor(Qt::red);
	}
	else if (mode == "5")
	{
		str = "使能且空闲";
	}
	else if (mode == "6")
	{
		str = "拖拽模式";
		color = QColor(Qt::magenta);
	}
	else if (mode == "7")
	{
		str = "运动状态";
	}
	else if (mode == "8")
	{
		str = "单次运动状态";
	}
	else if (mode == "9")
	{
		str = "有未清除的报警";
		color = QColor(Qt::red);
	}
	else if (mode == "10")
	{
		str = "暂停状态";
		color = QColor(Qt::red);
	}
	else if (mode == "11")
	{
		str = "碰撞检查触发状态";
		color = QColor(Qt::red);
	}
	QPalette pe;
	pe.setColor(QPalette::WindowText, color);
	label->setPalette(pe);
	label->setText(QString::fromLocal8Bit(str.c_str()));
}

void robotWidget::stop()
{
	robot->robotStop();
}

void robotWidget::setCurrentJoint(QList<float> joint)
{
	label_j1->setText(QString::number(joint[0], 'f', 4));
	label_j2->setText(QString::number(joint[1], 'f', 4));
	label_j3->setText(QString::number(joint[2], 'f', 4));
	label_j4->setText(QString::number(joint[3], 'f', 4));
	label_j5->setText(QString::number(joint[4], 'f', 4));
	label_j6->setText(QString::number(joint[5], 'f', 4));
	currentJoint = joint;
}

void robotWidget::getCurrentXYZ1()
{
	emit signalClass::instance()->signalGetPose(1);
}

void robotWidget::getCurrentXYZ2()
{
	emit signalClass::instance()->signalGetPose(2);
}


void robotWidget::setPlace1Pose(QList<float> pose, int id)
{
	std::stringstream Strstream;
	if (id == 1)
	{
		for (int i = 0; i < 6; i++)
		{
			Strstream << std::to_string(pose[i]) + " ";
			fangguoPose1[i] = pose[i];
		}
		lineEdit->setText(QString::fromLocal8Bit(Strstream.str().c_str()));
	}
	else if (id == 2)
	{
		for (int i = 0; i < 6; i++)
		{
			Strstream << std::to_string(pose[i]) + ",";
			fangguoPose2[i] = pose[i];
		}
		lineEdit_2->setText(QString::fromLocal8Bit(Strstream.str().c_str()));
	}
}



void robotWidget::analysisStr(string p1, string p2)
{
	istringstream iss(p1);
	string toke;
	int i = 0;
	while (getline(iss, toke, ' '))
	{
		fangguoPose1[i++] = std::atof(toke.c_str());
	}

	istringstream iss2(p2);
	string toke2;
	i = 0;
	while (getline(iss2, toke2, ' '))
	{
		fangguoPose2[i++] = std::atof(toke2.c_str());
	}
}

void robotWidget::savePlace()
{
	std::stringstream Strstream1;
	std::stringstream Strstream2;
	for (int i = 0; i < 6; i++)
	{
		Strstream1 << std::to_string(fangguoPose1[i]) + " ";
		Strstream2 << std::to_string(fangguoPose2[i]) + " ";
	}
	
	write_ini("./config.ini", "fangguo", "weizhi1", Strstream1.str());
	write_ini("./config.ini", "fangguo", "weizhi2", Strstream2.str());
	write_ini("./config.ini", "fangguo", "rownum", to_string(rowNum));
	write_ini("./config.ini", "fangguo", "colnum", to_string(colNum));
}


void robotWidget::paintEvent(QPaintEvent*)
{
	QPainter Painter(this);
	int theheight = 380;
	Painter.setBrush(QColor(255, 255, 255));
	Painter.drawRect(QRect(0, 0, width(), height()));
	Painter.setBrush(QColor(255, 255, 200));
	Painter.drawLine(QPoint(0, theheight), QPoint(width()/5, theheight));
	Painter.drawLine(QPoint(width() / 5+100, theheight), QPoint(width(), theheight));
	Painter.setPen(QColor(45, 234, 123));
	Painter.setFont(QFont("Times", 15, QFont::Bold));
	Painter.drawText(QRect(width()/5, theheight - 50/2, 100, 50), Qt::AlignLeft | Qt::AlignVCenter, QString::fromLocal8Bit("示教放果位置"));
	Painter.setPen(QColor(125, 86, 175));
	Painter.setFont(QFont("Times", 17, QFont::Bold));
	Painter.drawText(QRect(buttonx-100, buttony, 80, 30), Qt::AlignLeft | Qt::AlignVCenter, QString::fromLocal8Bit("拖拽"));
	if (openStatus)
	{
		//QPainter Painter(this);
		Painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
		Painter.setPen(Qt::NoPen);
		Painter.setBrush(QColor(0, 255, 0));
		Painter.drawEllipse(QRect(buttonx - 15, buttony, 30, 30));
		Painter.drawEllipse(QRect(40 + buttonx - 15, buttony, 30, 30));
		Painter.drawRoundedRect(QRect(buttonx, buttony, 40, 30), 5, 5);
		Painter.setBrush(QColor(255, 255, 255));
		Painter.drawEllipse(QRect(buttonx - 14, buttony + 1, 28, 28));
		//drawText 之前要设置Pen 和 Font
		Painter.setPen(QColor(255, 255, 255));
		Painter.setFont(QFont("Times", 10, QFont::Bold));
		Painter.drawText(QRect(buttonx + 15, buttony, 40, 30), Qt::AlignLeft | Qt::AlignVCenter, QString::fromLocal8Bit("开启"));
	}
	else
	{
		//QPainter Painter(this);
		Painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
		Painter.setPen(Qt::NoPen);
		Painter.setBrush(QColor(255, 0, 0));
		Painter.drawEllipse(QRect(buttonx - 15, buttony, 30, 30));
		Painter.drawEllipse(QRect(40 + buttonx - 15, buttony, 30, 30));
		Painter.drawRoundedRect(QRect(buttonx, buttony, 40, 30), 5, 5);
		Painter.setBrush(QColor(255, 255, 255));
		Painter.drawEllipse(QRect(buttonx - 14 + 40, buttony + 1, 28, 28));
		//drawText 之前要设置Pen 和 Font
		Painter.setPen(QColor(255, 255, 255));
		Painter.setFont(QFont("Times", 10, QFont::Bold));
		Painter.drawText(QRect(buttonx - 5, buttony, 40, 30), Qt::AlignLeft | Qt::AlignVCenter, QString::fromLocal8Bit("关闭"));
	}
}

void robotWidget::drawButton(int x, int y, bool openStatus)
{
	QPainter Painter(this);
	if (openStatus)
	{
		Painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
		Painter.setPen(Qt::NoPen);
		Painter.setBrush(QColor(0, 255, 0));
		Painter.drawEllipse(QRect(x - 15, y, 30, 30));
		Painter.drawEllipse(QRect(40 + x - 15, y, 30, 30));
		Painter.drawRoundedRect(QRect(x, y, 40, 30), 5, 5);
		Painter.setBrush(QColor(255, 255, 255));
		Painter.drawEllipse(QRect(x - 14, y + 1, 28, 28));
		//drawText 之前要设置Pen 和 Font
		Painter.setPen(QColor(255, 255, 255));
		Painter.setFont(QFont("Times", 10, QFont::Bold));
		Painter.drawText(QRect(x + 15, y, 40, 30), Qt::AlignLeft | Qt::AlignVCenter, QString::fromLocal8Bit("开启"));
	}
	else
	{
		QPainter Painter(this);
		Painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
		Painter.setPen(Qt::NoPen);
		Painter.setBrush(QColor(255, 0, 0));
		Painter.drawEllipse(QRect(x - 15, y, 30, 30));
		Painter.drawEllipse(QRect(40 + x - 15, y, 30, 30));
		Painter.drawRoundedRect(QRect(x, y, 40, 30), 5, 5);
		Painter.setBrush(QColor(255, 255, 255));
		Painter.drawEllipse(QRect(x - 14+40, y + 1, 28, 28));
		//drawText 之前要设置Pen 和 Font
		Painter.setPen(QColor(255, 255, 255));
		Painter.setFont(QFont("Times", 10, QFont::Bold));
		Painter.drawText(QRect(x-5, y, 40, 30), Qt::AlignLeft | Qt::AlignVCenter, QString::fromLocal8Bit("关闭"));
	}
}

void robotWidget::mousePressEvent(QMouseEvent* event)
{
	if (event->pos().x() > this->buttonx && event->pos().x() < this->buttonx + 40 && event->pos().y() > this->buttony && event->pos().y() < this->buttony + 30 && event->button() == Qt::LeftButton)
	{
		openStatus = !openStatus;
		emit signalClass::instance()->theSignalSetDragStatus(openStatus);
		this->update();
	}
}

void robotWidget::addJoint1()
{
	robot->moveJog(1);
	currentJoint[0] += 1;
	float j[6] = { currentJoint[0],currentJoint[1],currentJoint[2],currentJoint[3],currentJoint[4],currentJoint[5] };
	robot->setJoint(j);
	//emit signalClass::instance()->theSignalSetCurrentJoint(currentJoint);
}

void robotWidget::subJoint1()
{
	robot->moveJog(0);
	//currentJoint[0] -= 1;	
	//float j[6] = { currentJoint[0],currentJoint[1],currentJoint[2],currentJoint[3],currentJoint[4],currentJoint[5] };
	//robot->setJoint(j);
	//emit signalClass::instance()->theSignalSetCurrentJoint(currentJoint);
}

void robotWidget::addJoint2()
{
	robot->moveJog(3);
}

void robotWidget::subJoint2()
{
	robot->moveJog(2);
}

void robotWidget::addJoint3()
{
	robot->moveJog(5);
}

void robotWidget::subJoint3()
{
	robot->moveJog(4);
}

void robotWidget::addJoint4()
{
	robot->moveJog(7);
}

void robotWidget::subJoint4()
{
	robot->moveJog(6);
}

void robotWidget::addJoint5()
{
	robot->moveJog(9);
}

void robotWidget::subJoint5()
{
	robot->moveJog(8);
}

void robotWidget::addJoint6()
{
	robot->moveJog(11);
}

void robotWidget::subJoint6()
{
	robot->moveJog(10);
}

void robotWidget::stopMoveJog()
{
	robot->stopMoveJog();
	robot->setUserTool();
}



robotWidget::~robotWidget()
{
	delete pushButton;
	delete pushButton_2;
	delete lineEdit;
	delete pushButton_3;
	delete lineEdit_2;
	delete label_2;
	delete label;
	delete pushButton_4;
	delete lineEdit_3;
	delete textEdit;
	delete label_3;
	delete spinBox;
	delete label_4;
	delete spinBox_2;
	delete pushButton_6;
	delete pushButton_7;
	delete spinBox_3;
	delete pushButton_5;
	delete pushButton_8;
	delete pushButton_9;
	delete comboBox;
	delete toolButton_3;
	delete toolButton_5;
	delete toolButton_6;
	delete label_7;
	delete label_j2;
	delete toolButton_4;
	delete toolButton;
	delete toolButton_8;
	delete label_j1;
	delete label_9;
	delete label_j3;
	delete label_11;
	delete label_5;
	delete label_j4;
	delete toolButton_7;
	delete toolButton_2;
	delete label_13;
	delete label_j5;
	delete label_15;
	delete label_j6;
	delete toolButton_9;
	delete toolButton_10;
	delete toolButton_11;
	delete toolButton_12;
	delete horizontalLayout;
	delete horizontalLayoutWidget;
	delete horizontalLayout_2;
	delete horizontalLayoutWidget_2;
	delete horizontalLayout_3;
	delete horizontalLayoutWidget_3;
	delete horizontalLayout_4;
	delete horizontalLayoutWidget_4;
	delete horizontalLayout_5;
	delete horizontalLayoutWidget_5;
	delete gridLayout;
	delete gridLayoutWidget;
	delete gridLayout_2;
	delete gridLayoutWidget_2;
	delete wa;
}


WaitAnimation::WaitAnimation(QString pose): QDialog(),
	mForeColor(QColor(255, 102, 102, 255)),
	mInterval(50),
	startIndex(0)
{
	//无边框、置顶
	setWindowFlags(this->windowFlags() | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
	this->resize(834, 574);
	//setWindowFlags(this->windowFlags() | Qt::FramelessWindowHint);
	//设置窗口背景透明
	//setWindowOpacity(0.99);
	setAttribute(Qt::WA_TranslucentBackground);
	//setAttribute(Qt::WA_MouseTracking, true);    // 启用鼠标追踪（可选）
	//setFocusPolicy(Qt::ClickFocus);
	startTimer(mInterval);
	poseStr = QString::fromLocal8Bit("正在前往：") + pose;
	//pushButton = new QPushButton(QString::fromLocal8Bit("确定"));
}

WaitAnimation::~WaitAnimation() {}

void WaitAnimation::paintEvent(QPaintEvent*)
{
	QPainter p(this);
	//p.fillRect(rect(), QColor(0, 0, 0, 1));
	p.setPen(Qt::NoPen);
	p.setRenderHint(QPainter::Antialiasing);
	drawPoints(&p);
	p.setPen(QColor(0, 255, 255));
	p.setFont(QFont("Times", 15, QFont::Bold));
	//QString str = "-199.755,551.817,710.618,-80.287,-85.49,-5.565";
	p.drawText(QRect(100, this->size().height()/2 - 35, this->size().width(), 70), Qt::AlignLeft | Qt::AlignVCenter, poseStr);
}

void WaitAnimation::timerEvent(QTimerEvent*)
{
	startIndex %= pointCounts;
	this->update();
	startIndex++;
}

void WaitAnimation::drawPoints(QPainter* p)
{
	p->save();

	quint32 curWidth = this->size().width();
	quint32 curHeight = this->size().height();
	quint32 refSize = qMin(curWidth, curHeight);
	//quint32 radius = refSize / 2;
	//quint32 pointDiameter = refSize / 12;//画圆的直径，相对窗口的大小
	quint32 radius = 50;
	quint32 pointDiameter = 10;
	//坐标原点移动到中间
	p->translate(100, curHeight / 4);
	//p->translate(refSize / 2, refSize / 2);

	//p->translate(50, curHeight);
	//第一个圆相对坐标原点的偏转角度
	p->rotate(startIndex * 360 / pointCounts);
	for (quint32 index = 0; index < pointCounts; index++)
	{
		p->setBrush(QColor(mForeColor.red(), mForeColor.green(), mForeColor.blue(), index * 255 / pointCounts));
		p->rotate(360 / pointCounts);//每画一个圆都偏转固定的角度
		p->drawEllipse(radius - pointDiameter, 0 - pointDiameter / 2, pointDiameter, pointDiameter);
	}
	p->restore();
}

QColor WaitAnimation::foreColor() const
{
	return mForeColor;
}

void WaitAnimation::setForeColor(const QColor& newForeColor)
{
	if (mForeColor == newForeColor)
		return;
	mForeColor = newForeColor;
	emit foreColorChanged();
}

quint32 WaitAnimation::interval() const
{
	return mInterval;
}

void WaitAnimation::setInterval(quint32 newInterval)
{
	if (mInterval == newInterval)
		return;
	mInterval = newInterval;
	emit intervalChanged();
}

void WaitAnimation::mouseDoubleClickEvent(QMouseEvent* e)
{
	if (e->button() == Qt::LeftButton) 
	{
		this->close();
	}
}


