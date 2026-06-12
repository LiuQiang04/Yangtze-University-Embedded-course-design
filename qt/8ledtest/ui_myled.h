/********************************************************************************
** Form generated from reading UI file 'myled.ui'
**
** Created: Tue Feb 28 14:51:51 2023
**      by: Qt User Interface Compiler version 4.7.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MYLED_H
#define UI_MYLED_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QApplication>
#include <QtGui/QButtonGroup>
#include <QtGui/QGridLayout>
#include <QtGui/QHBoxLayout>
#include <QtGui/QHeaderView>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

QT_BEGIN_NAMESPACE

class Ui_myled
{
public:
    QWidget *centralWidget;
    QHBoxLayout *horizontalLayout;
    QGridLayout *gridLayout;
    QLabel *label;
    QPushButton *led1_on;
    QPushButton *led1_off;
    QPushButton *led2_on;
    QPushButton *led2_off;
    QPushButton *led3_on;
    QPushButton *led3_off;
    QPushButton *led4_on;
    QPushButton *led4_off;
    QPushButton *my_close;

    void setupUi(QMainWindow *myled)
    {
        if (myled->objectName().isEmpty())
            myled->setObjectName(QString::fromUtf8("myled"));
        myled->resize(800, 480);
        centralWidget = new QWidget(myled);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        horizontalLayout = new QHBoxLayout(centralWidget);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        gridLayout = new QGridLayout();
        gridLayout->setSpacing(6);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        gridLayout->setContentsMargins(100, -1, 100, -1);
        label = new QLabel(centralWidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setMaximumSize(QSize(16777215, 50));
        QFont font;
        font.setPointSize(16);
        label->setFont(font);
        label->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label, 0, 0, 1, 2);

        led1_on = new QPushButton(centralWidget);
        led1_on->setObjectName(QString::fromUtf8("led1_on"));
        led1_on->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(led1_on, 1, 0, 1, 1);

        led1_off = new QPushButton(centralWidget);
        led1_off->setObjectName(QString::fromUtf8("led1_off"));
        led1_off->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(led1_off, 1, 1, 1, 1);

        led2_on = new QPushButton(centralWidget);
        led2_on->setObjectName(QString::fromUtf8("led2_on"));
        led2_on->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(led2_on, 2, 0, 1, 1);

        led2_off = new QPushButton(centralWidget);
        led2_off->setObjectName(QString::fromUtf8("led2_off"));
        led2_off->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(led2_off, 2, 1, 1, 1);

        led3_on = new QPushButton(centralWidget);
        led3_on->setObjectName(QString::fromUtf8("led3_on"));
        led3_on->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(led3_on, 3, 0, 1, 1);

        led3_off = new QPushButton(centralWidget);
        led3_off->setObjectName(QString::fromUtf8("led3_off"));
        led3_off->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(led3_off, 3, 1, 1, 1);

        led4_on = new QPushButton(centralWidget);
        led4_on->setObjectName(QString::fromUtf8("led4_on"));
        led4_on->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(led4_on, 4, 0, 1, 1);

        led4_off = new QPushButton(centralWidget);
        led4_off->setObjectName(QString::fromUtf8("led4_off"));
        led4_off->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(led4_off, 4, 1, 1, 1);

        my_close = new QPushButton(centralWidget);
        my_close->setObjectName(QString::fromUtf8("my_close"));
        my_close->setMinimumSize(QSize(0, 50));

        gridLayout->addWidget(my_close, 5, 0, 1, 2);

        gridLayout->setColumnMinimumWidth(0, 200);
        gridLayout->setColumnMinimumWidth(1, 200);

        horizontalLayout->addLayout(gridLayout);

        myled->setCentralWidget(centralWidget);

        retranslateUi(myled);

        QMetaObject::connectSlotsByName(myled);
    } // setupUi

    void retranslateUi(QMainWindow *myled)
    {
        myled->setWindowTitle(QApplication::translate("myled", "myled", 0, QApplication::UnicodeUTF8));
        label->setText(QApplication::translate("myled", "BQA8 8Led Test", 0, QApplication::UnicodeUTF8));
        led1_on->setText(QApplication::translate("myled", "led1_on_off", 0, QApplication::UnicodeUTF8));
        led1_off->setText(QApplication::translate("myled", "led5_on_off", 0, QApplication::UnicodeUTF8));
        led2_on->setText(QApplication::translate("myled", "led2_on_off", 0, QApplication::UnicodeUTF8));
        led2_off->setText(QApplication::translate("myled", "led6_on_off", 0, QApplication::UnicodeUTF8));
        led3_on->setText(QApplication::translate("myled", "len3_on_off", 0, QApplication::UnicodeUTF8));
        led3_off->setText(QApplication::translate("myled", "led7_on_off", 0, QApplication::UnicodeUTF8));
        led4_on->setText(QApplication::translate("myled", "led4_on_off", 0, QApplication::UnicodeUTF8));
        led4_off->setText(QApplication::translate("myled", "led8_on_off", 0, QApplication::UnicodeUTF8));
        my_close->setText(QApplication::translate("myled", "Close", 0, QApplication::UnicodeUTF8));
    } // retranslateUi

};

namespace Ui {
    class myled: public Ui_myled {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MYLED_H
