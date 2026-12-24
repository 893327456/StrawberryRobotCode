#include "myWidget.h"
#include "mysignal.h"
extern bool startWorkFlag;
extern int usedWidget;

mainTabWidget::mainTabWidget()
{
	tab = new QWidget(this);
	tab->setObjectName(QString::fromUtf8("tab"));
	tab->setStyleSheet("QPushButton{background-color:orange;color:white;font-size:15px;border:3px}QPushButton:hover{background-color: #45a049;}QCombobox{background-color:orange;color:white;font-size:15px;}");
	graphicsView = new QGraphicsView(tab);
	graphicsView->setObjectName(QString::fromUtf8("graphicsView"));
	graphicsView->setGeometry(QRect(0, 0, 631, 621));
	graphicsView->setStyleSheet(QString::fromUtf8("background-color:rgb(0, 0, 0)"));

	QPalette pal(this->palette());
	QColor color("#4CAF50");
	pal.setColor(QPalette::Window, QColor(57, 58, 60));
	this->setAutoFillBackground(true);
	this->setPalette(pal);

	scene = new QGraphicsScene();
	graphicsView->setScene(scene);
	graphicsView->show();

	//actionText = new QTextEdit(tab);
	//actionText->setGeometry(QRect(640, 10, 220, 130));

	m_tableWidget = new QTableWidget(tab);
	m_tableWidget->setGeometry(QRect(640, 10, 350, 250));
	m_tableWidget->horizontalHeader()->setVisible(false);
	m_tableWidget->verticalHeader()->setVisible(false);
	m_tableWidget->setColumnCount(2);
	m_tableWidget->setStyleSheet("QTableWidget { gridline-color: (57,58,60);background-color:rgb(57,58,60);color:white;}");
	//m_tableWidget->setFrameShape(QFrame::NoFrame);
	m_tableWidget->setShowGrid(false);
	m_tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

	QScroller* pScroller = QScroller::scroller(m_tableWidget);

	// 捕获滚动手势.
	pScroller->grabGesture(m_tableWidget, QScroller::LeftMouseButtonGesture);

	// 设置垂直滚动模式为逐像素滚动.
	m_tableWidget->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
	m_tableWidget->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff); //隐藏垂直滚动条
	m_tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
	m_tableWidget->setSelectionMode(QAbstractItemView::NoSelection);
	m_tableWidget->setFocusPolicy(Qt::NoFocus);
	pushButton_0 = new QPushButton(tab);
	pushButton_0->setObjectName(QString::fromUtf8("pushButton"));
	pushButton_0->setGeometry(QRect(1000, 80, 120, 60));
	pushButton_0->setText(QString::fromLocal8Bit("▼展开信息栏"));

	pushButton = new QPushButton(tab);
	pushButton->setObjectName(QString::fromUtf8("pushButton"));
	pushButton->setGeometry(QRect(1130, 10, 120, 60));
	horizontalLayoutWidget_2 = new QWidget();
	label_2 = new QLabel();
	/*
	horizontalLayoutWidget_2 = new QWidget(tab);
	horizontalLayoutWidget_2->setObjectName(QString::fromUtf8("horizontalLayoutWidget_2"));
	horizontalLayoutWidget_2->setGeometry(QRect(640, 10, 201, 80));
	horizontalLayout_2 = new QHBoxLayout(horizontalLayoutWidget_2);
	horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
	horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
	label_2 = new QLabel(horizontalLayoutWidget_2);
	label_2->setObjectName(QString::fromUtf8("label_2"));
	horizontalLayout_2->addWidget(label_2);
	label_2->setMinimumHeight(70);
	*/
	//comboBox_2 = new QComboBox(horizontalLayoutWidget_2);

	levelCombobox = new QComboBox(tab);
	levelCombobox->setGeometry(QRect(1000, 150, 80, 60));
	levelCombobox->addItem(QString());
	levelCombobox->addItem(QString());
	levelCombobox->setItemText(0, QString::fromLocal8Bit("不区分（尺寸）"));
	levelCombobox->setItemText(1, QString::fromLocal8Bit("小果"));
	levelCombobox->setStyleSheet("QComboBox QAbstractItemView::item { min-height: 70px; min-width: 60px;}");
	levelCombobox->setView(new QListView());
	//levelCombobox->setStyleSheet(
	//	"QComboBox {"
	//	"    background: #FFA500;"
	//	"    color: white;"
	//	"    border: 1px solid gray;"
	//	"}"
	//	"QComboBox QAbstractItemView {"
	//	"    background: #FFA500;"
	//	"    color: white;"
	//	"}"
	//);


	maturityCombobox = new QComboBox(tab);
	maturityCombobox->setGeometry(QRect(1090, 150, 80, 60));
	maturityCombobox->addItem(QString());
	maturityCombobox->addItem(QString());
	maturityCombobox->setItemText(0, QString::fromLocal8Bit("不区分（成熟度）"));
	maturityCombobox->setItemText(1, QString::fromLocal8Bit("7-8成熟"));
	maturityCombobox->setStyleSheet("QComboBox QAbstractItemView::item { min-height: 70px; min-width: 60px;}");
	maturityCombobox->setView(new QListView());
	//maturityCombobox->setStyleSheet(
	//	"QComboBox {"
	//	"    background: #FFA500;"
	//	"    color: black;"
	//	"    border: 1px solid gray;"
	//	"}"
	//	"QComboBox QAbstractItemView {"
	//	"    background: #FFA500;"
	//	"    color: black;"
	//	"}"
	//);
	comboxModel = new QComboBox(tab);
	comboxModel->setObjectName(QString::fromUtf8("comboxModel"));
	comboxModel->setGeometry(QRect(1180, 150, 80, 60));
	comboxModel->addItem(QString::fromLocal8Bit("塑料果模型"));
	comboxModel->addItem(QString::fromLocal8Bit("白果模型"));
	comboxModel->addItem(QString::fromLocal8Bit("红果模型"));
	comboxModel->setStyleSheet("QComboBox QAbstractItemView::item { min-height: 70px; min-width: 60px;}");
	comboxModel->setView(new QListView());


	chargePushButton = new QPushButton(tab);
	chargePushButton->setObjectName(QString::fromUtf8("pushButton"));
	chargePushButton->setGeometry(QRect(1000, 220, 250, 40));
	chargePushButton->setText(QString::fromLocal8Bit("充电"));

	pushButton_2 = new QPushButton(tab);
	pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));
	pushButton_2->setGeometry(QRect(1130, 80, 120, 60));
	horizontalLayoutWidget_4 = new QWidget(tab);//采摘数量
	horizontalLayoutWidget_4->setObjectName(QString::fromUtf8("horizontalLayoutWidget_4"));
	horizontalLayoutWidget_4->setGeometry(QRect(880, 620, 160, 41));
	horizontalLayout_4 = new QHBoxLayout(horizontalLayoutWidget_4);
	horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
	horizontalLayout_4->setContentsMargins(0, 0, 0, 0);
	label_4 = new QLabel(horizontalLayoutWidget_4);
	label_4->setObjectName(QString::fromUtf8("label_4"));
	horizontalLayoutWidget_4->setStyleSheet("QLineEdit{color: white;background-color: rgb(57,58,60);border:2px solid rgb(255, 165, 0);}QLabel{color:orange}");
	horizontalLayout_4->addWidget(label_4);

	lineEdit = new QLineEdit(horizontalLayoutWidget_4);
	lineEdit->setObjectName(QString::fromUtf8("lineEdit"));
	lineEdit->setFrame(false);
	//lineEdit->setEchoMode(QLineEdit::PasswordEchoOnEdit);
	//lineEdit->setReadOnly(false);

	horizontalLayout_4->addWidget(lineEdit);

	pushButton_3 = new QPushButton(tab);
	pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));
	pushButton_3->setGeometry(QRect(1000, 10, 120, 60));

	

	menuWidget = new QTableWidget(tab);
	QRadioButton* allColRadioButton = new QRadioButton(menuWidget);
	allColRadioButton->setGeometry(50, 300, 100, 40);
	allColRadioButton->setText(QString::fromLocal8Bit("默认"));

	QRadioButton* oddColRadioButton = new QRadioButton(menuWidget);
	oddColRadioButton->setGeometry(150, 300, 100, 40);
	oddColRadioButton->setText(QString::fromLocal8Bit("奇数列"));
	QRadioButton* evenColRadioButton = new QRadioButton(menuWidget);
	evenColRadioButton->setGeometry(250, 300, 100, 40);
	evenColRadioButton->setText(QString::fromLocal8Bit("偶数列"));
	QPalette palette = oddColRadioButton->palette();
	palette.setColor(QPalette::WindowText, Qt::yellow);  // 或 QColor(255, 0, 0)
	oddColRadioButton->setPalette(palette);
	palette.setColor(QPalette::WindowText, Qt::yellow);  // 或 QColor(255, 0, 0)
	evenColRadioButton->setPalette(palette);
	allColRadioButton->setPalette(palette);
	allColRadioButton->setChecked(true);

	menuCheckBox = new QCheckBox(menuWidget);
	menuCheckBox->setGeometry(350, 300, 100, 40);
	menuCheckBox->setText(QString::fromLocal8Bit("单选"));
	menuCheckBox->setPalette(palette);

	menuWidget->setGeometry(QRect(640, 270, 600, 350));
	menuWidget->setRowCount(8);
	menuWidget->setColumnCount(6);

	menuWidget->horizontalHeader()->setVisible(false);
	menuWidget->verticalHeader()->setVisible(false);
	menuWidget->setStyleSheet("QTableWidget { gridline-color: (255,255,255);background-color:rgb(57,58,60);color:white;}");
	//m_tableWidget->setFrameShape(QFrame::NoFrame);
	//menuWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	
	QPalette menuPalette = menuWidget->palette();
	menuPalette.setColor(QPalette::Highlight, QColor("#FFA500"));
	menuPalette.setColor(QPalette::HighlightedText, Qt::white);
	menuWidget->setPalette(menuPalette);
	
	int rowHeight = (menuWidget->height() - 50) / menuWidget->rowCount();
	int colWidth = menuWidget->width() / menuWidget->columnCount();
	for (int i = 0; i < menuWidget->rowCount(); i++)
	{
		menuWidget->setRowHeight(i, rowHeight);
	}
	for (int i = 0; i < menuWidget->columnCount(); i++)
	{
		menuWidget->setColumnWidth(i, colWidth-1);
	}
	for (int i = 0; i < (menuWidget->rowCount() * menuWidget->columnCount()); i++)
	{
		QString text = QString::fromLocal8Bit("采摘第") + QString::number(i+1) + QString::fromLocal8Bit("号");
		QTableWidgetItem* item = new QTableWidgetItem(text);
		item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
		menuWidget->setItem(i / menuWidget->columnCount(), i % menuWidget->columnCount(), item);
		vtw.push_back(item);
	}

	textEdit = new QTextEdit(tab);
	textEdit->setObjectName(QString::fromUtf8("textEdit"));
	textEdit->setGeometry(QRect(1000, 140, 250, 500));
	textEdit->show();

	pushButton->setText(QCoreApplication::translate("Form", "\345\274\200\345\247\213\344\275\234\344\270\232", nullptr));
	pushButton_2->setText(QCoreApplication::translate("Form", "\345\201\234\346\255\242\344\275\234\344\270\232", nullptr));
	label_4->setText(QCoreApplication::translate("Form", "\351\207\207\346\221\230\346\200\273\346\225\260\357\274\232", nullptr));
	//pushButton_3->setText(QCoreApplication::translate("Form", "\347\263\273\347\273\237\345\210\235\345\247\213\345\214\226", nullptr));
	pushButton_3->setText(QString::fromLocal8Bit("清除任务列表"));
	item = new QGraphicsPixmapItem();
	connect(pushButton_3, &QPushButton::clicked, this, &mainTabWidget::initSystem);
	connect(pushButton, &QPushButton::clicked, this, &mainTabWidget::startSystem);
	connect(pushButton_2, &QPushButton::clicked, this, &mainTabWidget::stopSystem);
	connect(pushButton_0, &QPushButton::clicked, this, &mainTabWidget::switchShow);
	//connect(comboBox_2, &QComboBox::currentTextChanged, this, &mainTabWidget::addtheAction);
	connect(oddColRadioButton, &QRadioButton::clicked, this, &mainTabWidget::EvenHide);
	connect(evenColRadioButton, &QRadioButton::clicked, this, &mainTabWidget::OddHide);
	connect(allColRadioButton, &QRadioButton::clicked, this, &mainTabWidget::noHide);
	connect(menuWidget, &QTableWidget::cellClicked, this, &mainTabWidget::selectItem);
	//void sdsfgf(int a);
	connect(signalClass::instance(), &signalClass::theSignalSetImage, this, &mainTabWidget::showImage);
	connect(signalClass::instance(), &signalClass::signalSetText, this, &mainTabWidget::appendTextEdit);
	connect(signalClass::instance(), &signalClass::theSignalSetTaskStatus, this, &mainTabWidget::setButtonStatus);
	connect(signalClass::instance(), &signalClass::theSignalSetSum, this, &mainTabWidget::setSum);
	
	connect(signalClass::instance(), &signalClass::signalSetEndIndex, this, &mainTabWidget::setOverIndex);


//	connect(signalClass::instance(), &signalClass::signalSetText1, this, &mainTabWidget::appendTextEdit1);
}

void mainTabWidget::EvenHide()
{
	for (int i = 0; i < menuWidget->rowCount() * menuWidget->columnCount(); i++)
	{
		QTableWidgetItem* item = menuWidget->item(i / menuWidget->columnCount(), i % menuWidget->columnCount());
		if (i % 2 == 1)
		{
			item->setForeground(Qt::transparent); // 文字透明
			item->setFlags(Qt::NoItemFlags);
		}
		else
		{
			item->setForeground(Qt::white); // 文字透明
			item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEditable | Qt::ItemIsEnabled);
		}
	}

}

void mainTabWidget::noHide()
{
	for (int i = 0; i < menuWidget->rowCount() * menuWidget->columnCount(); i++)
	{
		QTableWidgetItem* item = menuWidget->item(i / menuWidget->columnCount(), i % menuWidget->columnCount());
		item->setForeground(Qt::white); // 文字透明
		item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEditable | Qt::ItemIsEnabled);
	}
}

void mainTabWidget::OddHide()
{
	for (int i = 0; i < menuWidget->rowCount() * menuWidget->columnCount(); i++)
	{
		QTableWidgetItem* item = menuWidget->item(i / menuWidget->columnCount(), i % menuWidget->columnCount());
		if (i % 2 == 0)
		{
			item->setForeground(Qt::transparent); // 文字透明
			item->setFlags(Qt::NoItemFlags);
		}
		else
		{
			item->setForeground(Qt::white); // 文字透明
			item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEditable | Qt::ItemIsEnabled);
		}
	}
}

void mainTabWidget::selectItem()
{
	bool enable = menuCheckBox->isChecked();
	if (enable == true)
	{
		addtheAction(menuWidget->currentRow(), menuWidget->currentColumn());
	}
	else
	{
		int secondItem = menuWidget->currentRow() * menuWidget->columnCount() + menuWidget->currentColumn();
		if (secondItem > fristItem && fristItem != -1)
		{
			for (int i = fristItem; i < secondItem + 1; i++)
			{
				QTableWidgetItem* item = menuWidget->item(i / menuWidget->columnCount(), i % menuWidget->columnCount());
				if (item->foreground() != Qt::transparent)
				{
					item->setSelected(true);
					int a = i / menuWidget->columnCount();
					int b = i % menuWidget->columnCount();
					addtheAction(i / menuWidget->columnCount(), i % menuWidget->columnCount());
				}
				else
				{
					item->setSelected(false);
				}
			}
			fristItem = -1;
			return;
		}
		fristItem = menuWidget->currentRow() * menuWidget->columnCount() + menuWidget->currentColumn();
	}
}

void mainTabWidget::setOverIndex(int index)
{
	QTableWidgetItem* item = m_tableWidget->item(index-1, 1);
	item->setText(QString::fromLocal8Bit("已完成"));
	item->setForeground(Qt::green);
}

void mainTabWidget::switchShow()
{
	if (showflag)
	{
		showflag = 0;
		//QRect(900, 50, 300, 600)
		QPropertyAnimation* anim = new QPropertyAnimation(this, "geometry");
		anim->setDuration(200); // 300ms
		anim->setTargetObject(textEdit);
		anim->setStartValue(QRect(1000, 140, 250, 0));
		anim->setEndValue(QRect(1000, 140, 250, 500));
		anim->setEasingCurve(QEasingCurve::OutCubic); // 更自然的缓动效果
		anim->start(QAbstractAnimation::DeleteWhenStopped);
		pushButton_0->setText(QString::fromLocal8Bit("▲收起信息栏"));
	}
	else
	{
		//textEdit->show();
		showflag = 1;
		QPropertyAnimation* anim = new QPropertyAnimation(this, "geometry");
		anim->setDuration(200); // 300ms
		anim->setTargetObject(textEdit);
		anim->setStartValue(QRect(1000, 140, 250, 500));
		anim->setEndValue(QRect(1000, 140, 250, 0));
		anim->setEasingCurve(QEasingCurve::OutCubic); // 更自然的缓动效果
		anim->start(QAbstractAnimation::DeleteWhenStopped);
		pushButton_0->setText(QString::fromLocal8Bit("▼展开信息栏"));
	}



}

int mainTabWidget::getModelLevel()
{
	return comboxModel->currentIndex();
}


void mainTabWidget::getSizeMaturityLevel(int &size, int& maturity)
{
	levelCombobox->setView(new QListView());
	size = levelCombobox->currentIndex();
	maturity = maturityCombobox->currentIndex();
}

void mainTabWidget::initSystem()
{
	//ca.SystemInitialize();
	//actionText->clear();
	//m_tableWidget->clear();
	m_tableWidget->clearContents();   // 清除所有单元格内容，但保留行列数和表头文字
	m_tableWidget->setRowCount(0);
	actionIDVec.clear();
}

void mainTabWidget::startSystem()
{
	//ca.actionID = comboBox_2->currentIndex();
	usedWidget = 0;
	//emit signalClass::instance()->signalChangeTask(comboBox_2->currentIndex());
	emit signalClass::instance()->signalStartSystem();
	emit signalClass::instance()->sigalSetTaskID(actionIDVec);

	//ca.SystemStart();
}

void mainTabWidget::appendTextEdit(string text, InfoLevel info)
{
	time_t t = time(nullptr);
	struct tm* now = localtime(&t); // 把毫秒转换为日期时间的结构体
	textEdit->setFontPointSize(20.0);
	std::stringstream timeStr;
	timeStr << "【";
	timeStr << now->tm_year + 1900 << "/";
	timeStr << now->tm_mon + 1 << "/";
	timeStr << now->tm_mday << " ";
	timeStr << now->tm_hour << ":";
	timeStr << now->tm_min << ":";
	timeStr << now->tm_sec << "】" << "：";


	if (info == InfoLevel::Error)
	{
		textEdit->setTextColor(Qt::red);
	}
	textEdit->append(QString::fromLocal8Bit((timeStr.str() + text).c_str()));
	textEdit->setTextColor(Qt::black);
}

void mainTabWidget::showImage(cv::Mat image)
{

	//scene->clear();
	QImage disImage = QImage(image.data, image.cols, image.rows, static_cast<int>(image.step), QImage::Format_RGB888);

	item->setPixmap(QPixmap::fromImage(disImage));
	scene->addItem(item);
	scene->update();

	// 设置图像缩放模式为平滑缩放
	(*item).setTransformationMode(Qt::SmoothTransformation);

	// 调整视图以适应窗口大小
	graphicsView->fitInView(item, Qt::KeepAspectRatio);


	//scene->addPixmap(QPixmap::fromImage(disImage));

}

void mainTabWidget::stopSystem()
{
	//emit signalClass::instance()->signalChangeTask(comboBox_2->currentIndex());
	emit signalClass::instance()->signalStopSystem();
	//ca.SystemStop();
}

void mainTabWidget::addtheAction(int row, int col)
{
	actionIDVec.append(row*menuWidget->columnCount() + col + 1);
	m_tableWidget->insertRow(m_tableWidget->rowCount());
	QTableWidgetItem* item = new QTableWidgetItem(menuWidget->item(row, col)->text());
	QTableWidgetItem* item1 = new QTableWidgetItem(QString::fromLocal8Bit("未完成"));
	item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
	item1->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
	item1->setForeground(Qt::red);
	m_tableWidget->setItem(m_tableWidget->rowCount()-1, 0, item);
	m_tableWidget->setItem(m_tableWidget->rowCount()-1, 1, item1);
	m_tableWidget->scrollToBottom();
	
	//actionText->append(comboBox_2->itemText(comboBox_2->currentIndex()));
}

void mainTabWidget::setSum(int sum)
{
	lineEdit->setText(QString::number(sum));
}

void mainTabWidget::setButtonStatus(int s)
{
	if (s == 1)
	{
		pushButton->setEnabled(false);
		chargePushButton->setEnabled(false);
		pushButton->setStyleSheet("QPushButton{background-color:red;color:white;font-size:15px;border:3px}QPushButton:hover{background-color: #45a049;}QCombobox{background-color:orange;color:white;font-size:15px;}");
		chargePushButton->setStyleSheet("QPushButton{background-color:red;color:white;font-size:15px;border:3px}QPushButton:hover{background-color: #45a049;}QCombobox{background-color:orange;color:white;font-size:15px;}");

	}
	else if (s == 0)
	{
		pushButton->setEnabled(true);
		chargePushButton->setEnabled(true);
		pushButton->setStyleSheet("QPushButton{background-color:orange;color:white;font-size:15px;border:3px}QPushButton:hover{background-color: #45a049;}QCombobox{background-color:orange;color:white;font-size:15px;}");
		chargePushButton->setStyleSheet("QPushButton{background-color:orange;color:white;font-size:15px;border:3px}QPushButton:hover{background-color: #45a049;}QCombobox{background-color:orange;color:white;font-size:15px;}");

	}
}

/*
void mainTabWidget::appendTextEdit(string text)
{
	//QString::fromLocal8Bit
	textEdit->append(QString::fromLocal8Bit(text.c_str()));
}
*/
mainTabWidget::~mainTabWidget()
{

}


tableWidget::tableWidget()
{
	//this->resize(800, 600);

	this->horizontalHeader()->setVisible(false);
	this->verticalHeader()->setVisible(false);
	this->setRowCount(4);
	this->setColumnCount(2);
	this->setStyleSheet("QTableWidget { gridline-color: orange;background-color:rgb(57,58,60)};");
	this->setFrameShape(QFrame::NoFrame);
	QTableWidgetItem* item = new QTableWidgetItem(QString::fromLocal8Bit("动作:采摘第一条"));

	item->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
	this->setItem(0, 0, item);
}

tableWidget::~tableWidget()
{

}


