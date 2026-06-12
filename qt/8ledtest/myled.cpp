#include "myled.h"
#include "ui_myled.h"
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include<QMessageBox>

myled::myled(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::myled)
{
    int i;
    ui->setupUi(this);
    //m_fd = ::open("/dev/BQA8_8led", O_RDWR);
    m_fd = ::open("/dev/BQA8_led8", O_RDWR);    //用的是全局函数 限定符::
   for(i=0;i<8;i++)
    {
       value[i]=0;
    }
    if (m_fd < 0) {
        QMessageBox::warning(this, tr("Error"), tr("Fail to open device!"));
        //QMessageBox::about(NULL,Qobject::tr("About"));
        return;
    }
}

myled::~myled()
{
    delete ui;
}
//按钮1灯1
void myled::on_led1_on_clicked()
{   if(value[0]==0)
    {
        ::ioctl(m_fd, 1, 0);
        value[0]=1;
    }
    else
    {
        ::ioctl(m_fd, 0, 0);
        value[0]=0;
    }

}
//按钮5灯5
void myled::on_led1_off_clicked()
{
    if(value[4]==0)
       {
           ::ioctl(m_fd, 1, 4);
           value[4]=1;
       }
       else
       {
           ::ioctl(m_fd, 0, 4);
           value[4]=0;
       }
}
//按钮2灯2
void myled::on_led2_on_clicked()
{
    if(value[1]==0)
       {
           ::ioctl(m_fd, 1, 1);
           value[1]=1;
       }
       else
       {
           ::ioctl(m_fd, 0, 1);
           value[1]=0;
       }
}
//按钮6灯6
void myled::on_led2_off_clicked()
{
    if(value[5]==0)
       {
           ::ioctl(m_fd, 1, 5);
           value[5]=1;
       }
       else
       {
           ::ioctl(m_fd, 0,5);
           value[5]=0;
       }
}
//按钮3灯3
void myled::on_led3_on_clicked()
{
    if(value[2]==0)
       {
           ::ioctl(m_fd, 1, 2);
           value[2]=1;
       }
       else
       {
           ::ioctl(m_fd, 0, 2);
           value[2]=0;
       }
}
//按钮7灯7
void myled::on_led3_off_clicked()
{
    if(value[6]==0)
       {
           ::ioctl(m_fd, 1, 6);
           value[6]=1;
       }
       else
       {
           ::ioctl(m_fd, 0, 6);
           value[6]=0;
       }
}
//按钮4灯4
void myled::on_led4_on_clicked()
{
    if(value[3]==0)
       {
           ::ioctl(m_fd, 1, 3);
           value[3]=1;
       }
       else
       {
           ::ioctl(m_fd, 0, 3);
           value[3]=0;
       }
}
//按钮8灯8
void myled::on_led4_off_clicked()
{
    if(value[7]==0)
       {
           ::ioctl(m_fd, 1, 7);
           value[7]=1;
       }
       else
       {
           ::ioctl(m_fd, 0, 7);
           value[7]=0;
       }
}




void myled::on_my_close_clicked()
{
    close();
}
