#pragma once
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
#include <QtGui/QImage>
#include <QtWidgets/qgraphicsitem.h>
#include <QtWidgets/QListView>
#include "action.h"
#include <opencv2/opencv.hpp>
#include "mySignal.h"
#include "global.h"
#include <ctime>
#include <QtCore/qpropertyanimation.h>
#include <QtWidgets/qtablewidget.h>
#include <QtWidgets/qheaderview.h>
#include <QtWidgets/qscroller.h>
#include <QtWidgets/qradiobutton.h>

class tableWidget : public QTableWidget
{
	Q_OBJECT
public:
	tableWidget();
	~tableWidget();
};




class mainTabWidget : public QWidget
{
	Q_OBJECT
public:
	mainTabWidget();
	~mainTabWidget();
	controlAction ca;
	QHBoxLayout* horizontalLayout;
	QLabel* label;
	QTabWidget* tabWidget;
	QWidget* tab;
	QGraphicsView* graphicsView;
	QPushButton* pushButton;
	QPushButton* pushButton_0;
	QTextEdit* actionText;
	QWidget* horizontalLayoutWidget_2;
	QHBoxLayout* horizontalLayout_2;
	QLabel* label_2;
	QComboBox* comboBox_2;
	QWidget* horizontalLayoutWidget_3;
	QHBoxLayout* horizontalLayout_3;
	QLabel* label_3;
	QComboBox* comboBox;
	QPushButton* pushButton_2;
	QPushButton* chargePushButton;
	QWidget* horizontalLayoutWidget_4;
	QHBoxLayout* horizontalLayout_4;
	QLabel* label_4;
	QLineEdit* lineEdit;
	QPushButton* pushButton_3;
	QWidget* tab_2;
	QGroupBox* groupBox;
	QCheckBox* checkBox;
	QCheckBox* checkBox_2;
	QCheckBox* checkBox_3;
	QGroupBox* groupBox_2;
	QWidget* verticalLayoutWidget;
	QVBoxLayout* verticalLayout;
	QHBoxLayout* horizontalLayout_5;
	QLabel* label_5;
	QLineEdit* lineEdit_2;
	QHBoxLayout* horizontalLayout_6;
	QLabel* label_6;
	QLineEdit* lineEdit_3;
	QHBoxLayout* horizontalLayout_7;
	QLabel* label_7;
	QLineEdit* lineEdit_4;
	QHBoxLayout* horizontalLayout_8;
	QLabel* label_8;
	QLineEdit* lineEdit_5;
	QTextEdit* textEdit;
	QTableWidget* menuWidget;
	QGraphicsScene* scene;
	QGraphicsPixmapItem* item;
	QTableWidget* m_tableWidget;
	QLabel* levelLabel;
	QComboBox* levelCombobox;
	QCheckBox* menuCheckBox;
	QLabel* maturityLabel;
	QComboBox* maturityCombobox;
	QComboBox* comboxModel;
	QList<float> actionIDVec;
	QVector<QTableWidgetItem*> vtw;
	void getSizeMaturityLevel(int& size, int& maturity);
	int getModelLevel();
public slots:

	void initSystem();
	void startSystem();
	void stopSystem();
	void addtheAction(int row, int col);
	void setSum(int sum);
	//void appendTextEdit(string text);
	void appendTextEdit(string text, InfoLevel info);
	void showImage(cv::Mat image);
	void setButtonStatus(int s);
	void switchShow();
	void EvenHide();
	void OddHide();
	void noHide();
	void selectItem();
	void setOverIndex(int index);

private:
	time_t t = time(nullptr);
	int showflag = 1;
	int fristItem = -1;
};


