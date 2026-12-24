#include "agvWidget.h"
extern int globalNowStation;

AGVWidget::AGVWidget()
{
	client = new httplib::Client(("http://10.42.0.1"));

	groupBox = new QGroupBox(this);
	groupBox->setObjectName(QString::fromUtf8("groupBox"));
	groupBox->setGeometry(QRect(810, 270, 400, 300));
	toolButton_2 = new QToolButton(groupBox);
	toolButton_2->setObjectName(QString::fromUtf8("toolButton_2"));
	toolButton_2->setGeometry(QRect(140, 20, 120, 70));
	toolButton_3 = new QToolButton(groupBox);
	toolButton_3->setObjectName(QString::fromUtf8("toolButton_3"));
	toolButton_3->setGeometry(QRect(140, 230, 120, 70));
	toolButton_4 = new QToolButton(groupBox);
	toolButton_4->setObjectName(QString::fromUtf8("toolButton_4"));
	toolButton_4->setGeometry(QRect(330, 90, 70, 120));
	toolButton_5 = new QToolButton(groupBox);
	toolButton_5->setObjectName(QString::fromUtf8("toolButton_5"));
	toolButton_5->setGeometry(QRect(0, 90, 70, 120));
	/*
	horizontalLayoutWidget = new QWidget(groupBox);
	horizontalLayoutWidget->setObjectName(QString::fromUtf8("horizontalLayoutWidget"));
	horizontalLayoutWidget->setGeometry(QRect(410, 20, 151, 51));
	horizontalLayout = new QHBoxLayout();
	horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
	horizontalLayout->setContentsMargins(0, 0, 0, 0);
	label = new QLabel(horizontalLayoutWidget);
	label->setObjectName(QString::fromUtf8("label"));

	horizontalLayout->addWidget(label);

	spinBox = new QSpinBox(horizontalLayoutWidget);
	spinBox->setObjectName(QString::fromUtf8("spinBox"));

	horizontalLayout->addWidget(spinBox);

	horizontalLayoutWidget_2 = new QWidget(groupBox);
	horizontalLayoutWidget_2->setObjectName(QString::fromUtf8("horizontalLayoutWidget_2"));
	horizontalLayoutWidget_2->setGeometry(QRect(410, 80, 151, 51));
	horizontalLayout_2 = new QHBoxLayout();
	horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
	horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
	label_2 = new QLabel(horizontalLayoutWidget_2);
	label_2->setObjectName(QString::fromUtf8("label_2"));

	horizontalLayout_2->addWidget(label_2);

	spinBox_2 = new QSpinBox(horizontalLayoutWidget_2);
	spinBox_2->setObjectName(QString::fromUtf8("spinBox_2"));

	horizontalLayout_2->addWidget(spinBox_2);
	*/
	groupBox_2 = new QGroupBox(this);
	groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
	groupBox_2->setGeometry(QRect(810, 30, 400, 220));
	label_4 = new QLabel(groupBox_2);
	label_4->setObjectName(QString::fromUtf8("label_4"));
	label_4->setGeometry(QRect(10, 25, 54, 22));
	label_4->setText(QString::fromLocal8Bit("当前站点:"));
	label_id = new QLabel(groupBox_2);
	label_id->setObjectName(QString::fromUtf8("label_id"));
	label_id->setGeometry(QRect(150, 25, 54, 22));

	horizontalLayoutWidget_3 = new QWidget(groupBox_2);
	horizontalLayoutWidget_3->setObjectName(QString::fromUtf8("horizontalLayoutWidget_3"));
	horizontalLayoutWidget_3->setGeometry(QRect(10, 70, 191, 41));
	horizontalLayout_3 = new QHBoxLayout(horizontalLayoutWidget_3);
	horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
	horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
	label_5 = new QLabel(horizontalLayoutWidget_3);
	label_5->setObjectName(QString::fromUtf8("label_5"));
	label_5->setText(QString::fromLocal8Bit("目标站点:"));
	horizontalLayout_3->addWidget(label_5);

	lineEdit = new QSpinBox(horizontalLayoutWidget_3);
	lineEdit->setObjectName(QString::fromUtf8("lineEdit"));
	lineEdit->setValue(1);
	horizontalLayout_3->addWidget(lineEdit);

	pushButton = new QPushButton(groupBox_2);
	pushButton->setObjectName(QString::fromUtf8("pushButton"));
	pushButton->setGeometry(QRect(200, 150, 155, 53));
	pushButton->setText(QString::fromLocal8Bit("执行"));
	pushButton_1 = new QPushButton(groupBox_2);
	pushButton_1->setObjectName(QString::fromUtf8("pushButton_1"));
	pushButton_1->setGeometry(QRect(10, 150, 155, 53));
	pushButton_1->setText(QString::fromLocal8Bit("停止"));

	groupBox->setTitle(QCoreApplication::translate("Form", "GroupBox", nullptr));
	toolButton_2->setText(QCoreApplication::translate("Form", "...", nullptr));
	toolButton_2->setIcon(QIcon("../image/agvup.png"));
	toolButton_2->setIconSize(toolButton_2->size());
	toolButton_3->setText(QCoreApplication::translate("Form", "...", nullptr));
	toolButton_3->setIcon(QIcon("../image/agvdown.png"));
	toolButton_3->setIconSize(toolButton_3->size());
	toolButton_4->setText(QCoreApplication::translate("Form", "...", nullptr));
	toolButton_4->setIcon(QIcon("../image/agvright.png"));
	toolButton_4->setIconSize(toolButton_4->size());
	toolButton_5->setText(QCoreApplication::translate("Form", "...", nullptr));
	toolButton_5->setIcon(QIcon("../image/agvleft.png"));
	toolButton_5->setIconSize(toolButton_5->size());

	item = new QGraphicsPixmapItem();
	itemcar = new QGraphicsPixmapItem();
	QPixmap pixmap = QPixmap("../image/carIcon.png");
	pixmap = pixmap.scaled(QSize(20, 10));
	itemcar->setPixmap(pixmap);

	mapView= new testView();
	mapView->setParent(this);
	mapView->setGeometry(QRect(0, 0, 800, 622));
	mapView->setObjectName(QString::fromUtf8("mapView"));
	//graphicsView->setStyleSheet(QString::fromUtf8("background-color:rgb(135, 206, 235)"));
	mapView->setStyleSheet(QString::fromUtf8("background-color:rgb(0, 0, 0)"));
	mapView->Scene->addItem(item);
	mapView->Scene->addItem(itemcar);
	itemcar->setOpacity(0.5);
	showImage(getMAP());
	//setCarXY(1, 1);
	//label->setText(QCoreApplication::translate("Form", "TextLabel", nullptr));
	//label->setText(QString::fromLocal8Bit("线速度:"));
	//label_2->setText(QCoreApplication::translate("Form", "TextLabel", nullptr));
	//label_2->setText(QString::fromLocal8Bit("角速度:"));
	connect(toolButton_2, &QToolButton::pressed, this, &AGVWidget::goforwartSlot);
	connect(toolButton_2, &QToolButton::released, this, &AGVWidget::goforwartstopSlot);
	connect(toolButton_3, &QToolButton::pressed, this, &AGVWidget::godownSlot);
	connect(toolButton_3, &QToolButton::released, this, &AGVWidget::godownstopSlot);
	connect(toolButton_4, &QToolButton::pressed, this, &AGVWidget::goleftSlot);
	connect(toolButton_4, &QToolButton::released, this, &AGVWidget::goleftstopSlot);
	connect(toolButton_5, &QToolButton::pressed, this, &AGVWidget::gorightSlot);
	connect(toolButton_5, &QToolButton::released, this, &AGVWidget::gorightstopSlot);
	connect(pushButton, &QPushButton::clicked, this, &AGVWidget::AGVMovetoStation);
	connect(pushButton_1, &QPushButton::clicked, this, &AGVWidget::AGVRosStop);
	connect(signalClass::instance(), &signalClass::signalgetStationID, this, &AGVWidget::setStationID);
	connect(signalClass::instance(), &signalClass::signalchangeAGVMode, this, &AGVWidget::setAGVmode);
	connect(signalClass::instance(), &signalClass::theSignalSetTaskStatus, this, &AGVWidget::setAGVButton);
	connect(signalClass::instance(), &signalClass::theSignalGetCarPos, this, &AGVWidget::setCarXY);

	this->setStyleSheet("font-size: 18px;");
	//void signalAGVROSStop();
	//groupBox->setEnabled(false);
}



void AGVWidget::paintEvent(QPaintEvent*)
{
	QPainter painter(this);
	painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
	painter.save();
	QColor slotColor;
	slotColor.setNamedColor("#213b4a");
	painter.setPen(Qt::NoPen);
	painter.setBrush(slotColor);
	painter.drawRect(120, 85, 50, 10);
	QPolygon triangle;
	triangle << QPoint(190, 90) << QPoint(170, 75) << QPoint(170, 105);
	painter.drawPolygon(triangle);
	painter.setPen(slotColor);
	painter.setFont(QFont("Times", 10, QFont::Bold));
	painter.drawText(QPoint(140, 70), QString::fromLocal8Bit("前往"));
	painter.restore();
}



void AGVWidget::goforwartSlot()
{
	emit signalClass::instance()->signalforward();
}

void AGVWidget::goforwartstopSlot()
{
	emit signalClass::instance()->signalforwardStop();
}

void AGVWidget::godownSlot()
{
	emit signalClass::instance()->signalretreat();
}

void AGVWidget::godownstopSlot()
{
	emit signalClass::instance()->signalretreatStop();
}

void AGVWidget::goleftSlot()
{
	emit signalClass::instance()->signalleftRotate();
}

void AGVWidget::goleftstopSlot()
{
	emit signalClass::instance()->signalleftRotateStop();
}

void AGVWidget::gorightSlot()
{
	emit signalClass::instance()->signalrightRotate();
}
void AGVWidget::gorightstopSlot()
{
	emit signalClass::instance()->signalrightRotateStop();
}

void AGVWidget::AGVRosStop()
{
	emit signalClass::instance()->signalAGVROSStop();
}

void AGVWidget::AGVMovetoStation()
{
	moveStationID = lineEdit->value();
	emit signalClass::instance()->signalAGVMoveStation(moveStationID);
	emit signalClass::instance()->signalSetText("小车前往" + std::to_string(moveStationID) + "站点", InfoLevel::Normal);
	//signalAGVMoveStation
}


void AGVWidget::setAGVButton(int s)
{
	if (s == 1)
	{
		pushButton->setEnabled(false);
	}
	else if (s == 0)
	{
		pushButton->setEnabled(true);
	}
}

void AGVWidget::setStationID(int id)
{
	nowStationID = id;
	globalNowStation = nowStationID;
	label_id->setText(QString::fromLocal8Bit(std::to_string(nowStationID).c_str()));
}

void AGVWidget::setAGVmode(int mode)
{
	if (mode == 77)
	{
		groupBox_2->setEnabled(true);
		groupBox->setEnabled(false);
	}
	else if (mode == 88)
	{
		groupBox->setEnabled(true);
		groupBox_2->setEnabled(false);
	}
}

void AGVWidget::showImage(cv::Mat image)
{
	QImage disImage = QImage(image.data, image.cols, image.rows, static_cast<int>(image.step), QImage::Format_RGB888);

	item->setPixmap(QPixmap::fromImage(disImage));

	// 设置图像缩放模式为平滑缩放
	(*item).setTransformationMode(Qt::SmoothTransformation);

	// 调整视图以适应窗口大小
	mapView->fitInView(item, Qt::KeepAspectRatio);
	QPen m_pen;
	m_pen.setStyle(Qt::SolidLine);
	m_pen.setColor(Qt::blue);
	int num = 1;
	QColor fillColor(0, 120, 215, 180);  // RGBA: 蓝色，alpha=180（约70%不透明）
	// alpha 取值范围：0（完全透明）~ 255（完全不透明）
	QBrush brush(fillColor);
	for (auto item : station_all)
	{
		float nowpixelX = -(int)((mapx - item[0]) / resolution);
		float nowpixelY = -(int)((mapy - item[1]) / resolution);
		mapView->Scene->addEllipse(QRectF(nowpixelX - 4.5, nowpixelY - 4.5, 10, 10), m_pen, fillColor);
		mapView->Scene->addEllipse(QRectF(nowpixelX, nowpixelY, 1, 1), m_pen, fillColor);
		//QString Name = QString::fromLocal8Bit(stationName.front().c_str());
		//stationName.pop_back();
		QGraphicsTextItem* titem = new QGraphicsTextItem(QString::number(num++));
		titem->setFont(QFont("Arial", 8));
		titem->setPos(QPoint(nowpixelX, nowpixelY - 10));
		mapView->Scene->addItem(titem);
		//scene->addText(Name);
	}
	m_pen.setColor(Qt::blue);
	for (auto item : line_all)
	{
		double x1 = -(int)((mapx - item[0]) / resolution);
		double y1 = -(int)((mapy - item[1]) / resolution);
		double x2 = -(int)((mapx - item[2]) / resolution);
		double y2 = -(int)((mapy - item[3]) / resolution);
		mapView->Scene->addLine(QLine(x1, y1, x2, y2), m_pen);
	}

}

cv::Mat AGVWidget::getMAP()
{
	//httplib::Client client(("http://192.168.0.102"));
	nlohmann::json j;

	auto res = client->Get("/public/api/get_map_data");
	if(res == nullptr)
	{
		cv::Mat image = cv::Mat::zeros(cv::Size(1, 1), CV_8UC1);
		return image;
	}
	std::string boby = res->body;
	nlohmann::json json_data = j.parse(boby);
	std::vector<int> hh = json_data["data"];
	int height = json_data["info"]["height"];
	int width = json_data["info"]["width"];
	cv::Mat image = cv::Mat::zeros(cv::Size(width, height), CV_8UC1);
	double x = json_data["info"]["origin"]["position"]["x"];
	double y = json_data["info"]["origin"]["position"]["y"];
	resolution = json_data["info"]["resolution"];
	mapx = x;
	mapy = y;
	int pixelX = -(int)(x / resolution);
	int pixelY = -(int)(y / resolution);
	cv::cvtColor(image, image, cv::COLOR_GRAY2BGR);
	for (int i = 0; i < image.cols; i++)
	{
		for (int j = 0; j < image.rows; j++)
		{
			//image.at<unsigned char>(i * height + j) = 255 - hh[i * height + j];
			if (hh[i * height + j] == -1)
			{
				image.at<cv::Vec3b>(i * height + j)[0] = 135;
				image.at<cv::Vec3b>(i * height + j)[1] = 206;
				image.at<cv::Vec3b>(i * height + j)[2] = 235;
			}
			else
			{
				image.at<cv::Vec3b>(i * height + j)[0] = 255 - hh[i * height + j];
				image.at<cv::Vec3b>(i * height + j)[1] = 255 - hh[i * height + j];
				image.at<cv::Vec3b>(i * height + j)[2] = 255 - hh[i * height + j];
			}
		}
	}

	res = client->Get("/assets/PHP/MapDataAPI/MapDataAPI.php?path=MapData.json");
	boby = res->body;
	nlohmann::json station_data = j.parse(boby);
	//line层

	for (auto item : station_data["data"]["children"][1]["children"])
	{
		std::vector<double> v = item["children"][0]["attrs"]["points"];
		line_all.push_back(v);
		int a = 0;
	}

	for (auto item : station_data["data"]["children"][2]["children"])
	{
		double x = item["attrs"]["x"];
		double y = item["attrs"]["y"];
		std::string text = item["children"][2]["attrs"]["text"];
		std::vector<double> v;
		v.push_back(x);
		v.push_back(y);
		station_all.push_back(v);
	}

	//cv::cvtColor(image, image, cv::COLOR_GRAY2BGR);
	//image.at<cv::Vec3b>(1712, 912)[0] = 255;
	//image.at<cv::Vec3b>(1712, 912)[1] = 0;
	//image.at<cv::Vec3b>(1712, 912)[2] = 0;
	//image.at<cv::Vec3b>(pixelY, pixelX)[0] = 255;
	//image.at<cv::Vec3b>(pixelY, pixelX)[1] = 0;
	//image.at<cv::Vec3b>(pixelY, pixelX)[2] = 0;

	res = client->Get("/public/api/get_robot_pose");
	boby = res->body;
	nlohmann::json car_data = j.parse(boby);

	double nowx = car_data["robot_pose"]["position"]["x"];
	double nowy = car_data["robot_pose"]["position"]["y"];

	int nowpixelX = -(int)((x - nowx) / resolution);
	int nowpixelY = -(int)((y - nowy) / resolution);

	image.at<cv::Vec3b>(nowpixelY, nowpixelX)[0] = 0;
	image.at<cv::Vec3b>(nowpixelY, nowpixelX)[1] = 0;
	image.at<cv::Vec3b>(nowpixelY, nowpixelX)[2] = 255;


	return image;
}


void AGVWidget::setCarXY(double nowx, double nowy, double yawDegrees)
{

	double resolution = 0.05000000074505806;

		//yawDegrees = 45;
		int nowpixelX = -(int)((mapx - nowx) / resolution);
		int nowpixelY = -(int)((mapy - nowy) / resolution);
		//itemcar->setPos(nowpixelX, nowpixelY);
		//itemcar->setPos(nowpixelX-10, nowpixelY-5);
		//itemcar->setPos(-10, -5);
		itemcar->setRotation(yawDegrees);
		double offsetx = (10 * cos(yawDegrees / 180 * 3.14159) - 5 * sin(yawDegrees / 180 * 3.14159));
		double offsety = (10 * sin(yawDegrees / 180 * 3.14159) + 5 * cos(yawDegrees / 180 * 3.14159));
		itemcar->setPos(nowpixelX - (10 * cos(yawDegrees / 180 * 3.14159) - 5 * sin(yawDegrees / 180 * 3.14159)), nowpixelY - (10 * sin(yawDegrees / 180 * 3.14159) + 5 * cos(yawDegrees / 180 * 3.14159)));

}



AGVWidget::~AGVWidget()
{
	delete label_4;
	delete label_id;
	delete label_5;
	delete lineEdit;
	delete pushButton;
	delete pushButton_1;
	delete toolButton_3;
	delete toolButton_2;
	delete toolButton_4;
	delete toolButton_5;
	delete horizontalLayout_3;
	delete horizontalLayoutWidget_3;
	delete groupBox;
	delete groupBox_2;

	delete item;
	delete itemcar;
	delete mapView;
	delete client;
}



testView::testView()
{
	Scene = new QGraphicsScene();
	this->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	this->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	this->setScene(Scene);
	this->setResizeAnchor(QGraphicsView::AnchorUnderMouse);
	this->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
	this->setCursor(QCursor(Qt::OpenHandCursor));
}


void testView::mousePressEvent(QMouseEvent* event)
{
	if (event->button() == Qt::LeftButton)
	{
		lastPos = QPoint(0, 0);
		this->setCursor(QCursor(Qt::ClosedHandCursor));
	}
}

void testView::mouseReleaseEvent(QMouseEvent* event)
{
	this->setCursor(QCursor(Qt::OpenHandCursor));
}



void testView::mouseMoveEvent(QMouseEvent* event)
{
	event->pos();
	if (event->buttons() == Qt::LeftButton)
	{
		if (lastPos == QPoint(0, 0))
		{
			lastPos = mapToScene(event->pos());
			return;
		}
		QList<QGraphicsItem*> allItems = this->scene()->items();
		for (auto i : allItems)
		{
			i->setPos(i->pos() + (mapToScene(event->pos()) - lastPos));
		}
		lastPos = mapToScene(event->pos());

		return;
	}
}


void testView::wheelEvent(QWheelEvent* event)
{
	// 滚轮的滚动量
	QPoint scrollAmount = event->angleDelta();

	if (scrollAmount.y() > 0)
	{
		this->scale(1.25, 1.25);
		wheelRadio *= 0.8;
	}
	if (scrollAmount.y() < 0)
	{
		this->scale(0.8, 0.8);
		wheelRadio *= 1.25;
	}
}




testView::~testView()
{
	delete item;
	delete Scene;
}

