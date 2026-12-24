#include "prepareWidget.h"
prepareWidget::prepareWidget()
{
	//if (this->objectName().isEmpty())
	//	this->setObjectName(QString::fromUtf8("采摘软件"));
	this->resize(834, 574);

	this->setAutoFillBackground(true);

	//this->setWindowFlags(Qt::FramelessWindowHint);
	QPalette palette = this->palette();
	QPixmap p = QPixmap("../image/ui1.png");
	palette.setBrush(QPalette::Window,

		QBrush(QPixmap("../image/ui1.png").scaled(

			this->size(),

			Qt::IgnoreAspectRatio,

			Qt::SmoothTransformation)));

	this->setPalette(palette);
	this->setWindowTitle(QString::fromLocal8Bit("采摘程序启动"));
	iconPixmap = new QPixmap("../image/shsicon.png");
	IconLabel = new QLabel(this);
	IconLabel->setGeometry(QRect(620, 10, 191, 71));
	IconLabel->setPixmap((*iconPixmap).scaled(IconLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));

	connect(signalClass::instance(), &signalClass::signalSetPrepareText, this, &prepareWidget::slotSetStatusText);
	connect(signalClass::instance(), &signalClass::signalSetPrepareNum, this, &prepareWidget::slotsetPrograssBarValue);

	//th = new MyThread();
	//th->start();
	//connect(th, &MyThread::signalUpdate, this, &prepareWidget::widgetUpdate);
}


void prepareWidget::paintEvent(QPaintEvent*)
{

	QPainter painter(this);
	painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
	painter.save();
	QColor slotColor;
	slotColor.setNamedColor("#213b4a");
	painter.setPen(Qt::NoPen);
	painter.setBrush(slotColor);
	QRect rect(0, height() - 50, width(), 50);
	painter.drawRect(rect);
	QRect rectbar(width() / 3, height() - 37.5, width() * 2 / 3 - 20, 25);
	painter.setBrush(slotColor);
	painter.drawRoundedRect(rectbar, 5, 5);
	painter.restore();
	setStatusText(this->text);
	setPrograssBarValue(this->value);
	int a = 0;
}

void prepareWidget::setPrograssBarValue(int value)
{

	QPainter painter(this);
	auto sdf1 = (width() * 2 / 3 - 20);
	auto sdf = (int)((width() * 2 / 3 - 20.0) / 100.0 * value);
	QRect rectbar(width() / 3, height() - 37.5, (int)((width() * 2 / 3 - 20.0) / 100.0 * value), 25);
	QColor m_BlockColorBegin, m_BlockColorEnd;
	m_BlockColorBegin.setNamedColor("#1044ee"); // 164bad 1044ee
	m_BlockColorEnd.setNamedColor("#00fff6");
	QLinearGradient linearGradient(width() / 3, height() - 37.5, width() / 3 + (int)((width() * 2 / 3 - 20.0) / 100.0 * value), height() - 37.5+ 25);

	linearGradient.setColorAt(0, m_BlockColorBegin);
	linearGradient.setColorAt(1.0, m_BlockColorEnd);

	painter.setBrush(linearGradient);
	painter.drawRoundedRect(rectbar, 5, 5);
	painter.setPen(QColor(255, 255, 255));
	painter.setFont(QFont("Times", 20, QFont::Bold));
	if (value < 10 && value >= 0 )
	{
		painter.drawText(QRect(width() / 3 + (int)((width() * 2 / 3 - 20.0) / 100.0 * value) - 30, height() - 37.5, 30, 25), Qt::AlignLeft | Qt::AlignVCenter, QString::number(value) + "%");

	}
	else if (value >= 10 && value <= 99)
	{
		painter.drawText(QRect(width() / 3 + (int)((width() * 2 / 3 - 20.0) / 100.0 * value) - 50, height() - 37.5, 50, 25), Qt::AlignLeft | Qt::AlignVCenter, QString::number(value) + "%");
	}
	else if (value == 100)
	{
		painter.drawText(QRect(width() / 3 + (int)((width() * 2 / 3 - 20.0) / 100.0 * value) - 60, height() - 37.5, 60, 25), Qt::AlignLeft | Qt::AlignVCenter, QString::number(value) + "%");
	}
}

void prepareWidget::setStatusText(std::string text)
{
	QRect rect(0, height() - 50, width(), 50);
	QPainter painter(this);
	painter.setPen(QColor(255, 255, 255));
	painter.setFont(QFont("Times", 10, QFont::Bold));
	painter.drawText(rect, Qt::AlignLeft | Qt::AlignVCenter, QString::fromLocal8Bit(text.data()));
	//painter->setPen(QColor(255, 255, 255));
	//painter->setFont(QFont("Times", 10, QFont::Bold));
	//painter->drawText(rect, Qt::AlignLeft | Qt::AlignVCenter, QString::fromLocal8Bit(text.data()));
}


void prepareWidget::slotSetStatusText(std::string text)
{
	this->text = text;
	this->update();
}


void prepareWidget::slotsetPrograssBarValue(int value)
{
	this->value = value;
	this->update();
}



prepareWidget::~prepareWidget()
{
	delete IconLabel;
	delete iconPixmap;
	delete painter;
}

MyThread::MyThread()
{

}

MyThread::~MyThread()
{

}

void MyThread::run()
{
	int i = 0;
	while (1)
	{
		Sleep(100);
		if (i % 2 == 0)
		{
			emit signalClass::instance()->signalSetPrepareText("连接机器人...");
		}
		else
		{
			emit signalClass::instance()->signalSetPrepareText("连接串口...");
		}
		emit signalClass::instance()->signalSetPrepareNum(i++);
		if (i == 100)
			i = 0;
	}
	//emit signalUpdate();
	int a = 0;
}


