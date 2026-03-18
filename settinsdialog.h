#ifndef SETTINSDIALOG_H
#define SETTINSDIALOG_H

#include <QDialog>
#include <QtSerialPort/QSerialPort>
#include <QIntValidator>

QT_USE_NAMESPACE

QT_BEGIN_NAMESPACE
namespace Ui {
class SettinsDialog;
}
QT_END_NAMESPACE

class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    struct Settings {
        QString name;//保存链接成功的串口名字;ui->serialPortInfoListBox 中的信息
        qint32 baudRate;
        QString stringBaudRate;
        QSerialPort::DataBits dataBits;
        QString stringDataBits;
        QSerialPort::Parity parity;
        QString stringParity;
        QSerialPort::StopBits stopBits;
        QString stringStopBits;
        QSerialPort::FlowControl flowControl;
        QString stringFlowControl;
        bool localEchoEnabled;
    };//用来接受设置ui界面的设置参数

    /*
    explicit关键字主要用于修饰构造函数或转换运算符，其核心作用是禁止编译器进行隐式类型转换，
    强制要求开发者通过显式方式（如直接调用构造函数或使用static_cast）完成类型转换。
    例子：
      1）拷贝初始化（如MyClass obj = value;）可能触发隐式转换，而explicit可确保仅允许直接初始化（如MyClass obj(value);）
      2）Qt的某些类（如QString）若构造函数未用explicit，可能允许QString s = "hello";（隐式转换），
        但若构造函数标记为explicit，则需显式转换：QString s("hello");或QString s = QString::fromUtf8("hello");
    */
    explicit SettingsDialog(QWidget *parent = 0);//构造函数
    ~SettingsDialog();//析构函数

    /*
    const成员函数表示该函数不会修改类的成员变量,也不会调用其他非const成员函数。保证对象状态不变性、提升代码安全性和可维护性
    在Qt中，很多getter函数都会被声明为const，因为它们只是返回数据而不修改对象。
    例如QWidget::size() const、QLineEdit::text() const、QPushButton::isEnabled() const等，均通过const修饰符表明“只读”属性
    */
    Settings settings() const;//将当前的设置传递出去的API.属于getter函数

private slots:
    void showPortInfo(int idx);//显示当前串口信息
    void apply();//点击apply按钮后的槽函数.会调用 updateSettings()
    void checkCustomBaudRatePolicy(int idx);//该函数的作用是检查用户选择的波特率是否为自定义值，并据此调整波特率组合框的编辑状态
    void checkCustomDevicePathPolicy(int idx);//检查串口选项中的自定义选项

private:
    void fillPortsParameters();
    void updateSettings();//将设置的值保存到 currentSettings

private:
    Ui::SettinsDialog *ui;
    Settings currentSettings;//用来接受设置ui界面的设置参数
    QIntValidator *intValidator;//数据有效性的验证器
};

#endif // SETTINSDIALOG_H
