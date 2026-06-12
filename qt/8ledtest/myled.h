#ifndef MYLED_H
#define MYLED_H

#include <QMainWindow>

namespace Ui {
    class myled;
}

class myled : public QMainWindow
{
    Q_OBJECT

public:
    explicit myled(QWidget *parent = 0);
    ~myled();

private:
    Ui::myled *ui;
    int m_fd;
int value[8];
private slots:
    void on_my_close_clicked();
    void on_led4_off_clicked();
    void on_led4_on_clicked();
    void on_led3_off_clicked();
    void on_led3_on_clicked();
    void on_led2_off_clicked();
    void on_led2_on_clicked();
    void on_led1_off_clicked();
    void on_led1_on_clicked();
};

#endif // MYLED_H
