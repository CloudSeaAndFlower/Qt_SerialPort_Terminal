#ifndef CONSOLE_H
#define CONSOLE_H

/*
新建 class console 这个类的时候
选择 Base class 的时候，选择的是 QWidget
然后在将
#include <QWidget> 改为 #include <QPlainTextEdit>
*/
#include <QPlainTextEdit>


/*
简介:
Console类是整个应用程序的核心，继承自QPlainTextEdit，专门用于串口通信的终端界面。其设计遵循单一职责原则，专注于控制台相关的功能实现。
主要特性
    文本显示优化：支持绿色文本在黑色背景上的经典终端外观
    输入处理：提供本地回显功能，模拟传统终端行为
    数据流管理：自动滚动到最新数据，保持用户关注焦点
    事件处理：重写关键事件处理器以实现终端特定行为

1.创建 Console 类主要是为了扩展 QPlainTextEdit 基类的功能。将终端逻辑封装在独立的console类中，
可以避免直接修改QPlainTextEdit的代码，保持其职责单一（仅负责文本渲染和基础交互）。
    1） 职责
        1）继承 QPlainTextEdit，限制最大行数，设置深色背景与绿色文字。
            文本背景黑、前景绿，块数限制为100 行，看起来像传统终端。
        2）接收来自串口的数据并追加显示，滚动到底部
            putData() 把 QByteArray 转为文本插入到编辑区，并自动滚动到底部。
        3）捕获键盘事件，根据本地回显开关决定是否回显字符，并发出 getData 信号
            重写 keyPressEvent()，将按键转换成 getData 信号发出，供 MainWindow 传给串口。
            支持“本地回显”（localEchoEnabled），即输入时本身也在控件里显示。
        4）屏蔽不需要的交互
            重写鼠标/上下文菜单事件，只保留聚焦功能，避免选中、双击或右键菜单干扰终端操作。
        5）信号接口
            signals: void getData(const QByteArray &data);
            让上层窗体连接到串口发送逻辑。
    2） 行为要点
        putData：插入文本并滚动到底部
        keyPressEvent：除方向键外，若启用本地回显则回显字符，并发出发送数据信号
        mousePressEvent：聚焦自身，便于输入
    3） 类型被使用的位置
        在 mainwindow.cpp 中创建并放到 UI 布局里。
        MainWindow 通过 console->getData → 串口写；串口读到的数据再调用 console->putData()。
2.为什么不直接修改 QPlainTextEdit 的代码？因为 QPlainTextEdit 是 Qt 库中的一个通用文本编辑控件，修改它会影响所有使用它的地方。
而 Console 是我们自己定义的类，专门用于串口终端显示和交互，可以避免直接修改QPlainTextEdit的代码，保持其职责单一（仅负责文本渲染和基础交互）。
console类可以重写QPlainTextEdit的虚函数（如keyPressEvent、paintEvent）以实现终端特有的行为。
3.将这部分逻辑从MainWindow中分离出来，使得：
- MainWindow 专注于串口管理和协调
- Console 专注于数据的显示和用户输入处理
4.实现了哪些功能？
- 显示从串口收到的数据：putData() 把 QByteArray 转为文本插入到编辑区，并自动滚动到底部。
- 处理用户键盘输入：重写 keyPressEvent()，将按键转换成 getData 信号发出，供 MainWindow 传给串口。
- 支持“本地回显”（localEchoEnabled），即输入时本身也在控件里显示。
- 屏蔽不需要的交互：重写鼠标/上下文菜单事件，只保留聚焦功能，避免选中、双击或右键菜单干扰终端操作。
5.类型被使用的位置
- Console 类在 MainWindow 中被实例化为成员变量 console，作为串口数据的显示和输入界面。
- MainWindow 通过 console->getData → 串口写；串口读到的数据再调用 console->putData()，实现了串口数据的双向交互。例如：
    connect(console, &Console::getData, this, [this](const QByteArray &data){
        serial->write(data);
    });
    connect(serial, &QSerialPort::readyRead, this, [this](){
        QByteArray data = serial->readAll();
        console->putData(data);
    });
6.输入输出示例
- 用户在 Console 中输入文本（如 "ls"），keyPressEvent() 会将文本转换为 getData 信号，MainWindow 收到后通过串口发送。  
  输入：用户在控制台输入字母 "A"
  处理：如果 m_localEchoEnabled 为 true，界面显示 "A"，同时发送信号 getData("A")
  输出：串口发送模块接收到信号后，将 "A" 发送到串口设备
- 串口收到数据（如目录列表），readyRead 信号触发，MainWindow 调用 console->putData() 显示在 Console 中。

总结：Console 就是负责 “看（输出）” 与 “发（输入）” 的终端文本控件，是整个示例里串口交互的用户界面核心。
*/
class Console : public QPlainTextEdit
{
    Q_OBJECT

public:
    /*
    1.explicit 关键词的作用是防止类被隐式转换为其他类型（可以简单类比为C语言中的强制类型转换）。
    比如 
        // 错误：隐式转换不被允许
        Console c = someWidget;  // 编译错误！

        // 正确：必须使用显式构造
        Console c(someWidget);           // 直接构造
        Console c = Console(someWidget); // 显式转换
    2.Console(QWidget *parent = nullptr)中parent参数的作用是指定父对象，Qt中的对象树结构通过父子关系管理内存和事件传递。默认值nullptr表示没有父对象。
        通常是在创建Console实例时由调用者提供的。例如：在主窗口中创建 Console实例时，可以传入主窗口作为父对象：
        MainWindow::MainWindow(QWidget *parent)
        : QMainWindow(parent)
        {
            // 创建Console实例，将主窗口作为父部件
            Console *console = new Console(this);
            // 设置Console为中心部件
            setCentralWidget(console);
        }
    3.为什么这里的构造函数的有一个父对象？
        首先并不是所有的构造函数都有一个父对象。
        1）但是继承自 QWidget 的类通常会在构造函数中接受一个 QWidget* 类型的父对象参数。
            如：QWidget(QWidget *parent = nullptr)
                QPlainTextEdit(QWidget *parent = nullptr)
                Console(QWidget *parent = nullptr)也是继承自 QPlainTextEdit 的构造函数，因此它也接受一个 QWidget* 类型的父对象参数。
            指定一个父对象的作用是将该 Console 实例添加到父对象的子部件列表中。这是因为 Qt 的对象树结构通过父子关系来管理内存和事件传递。
            当一个 QWidget 对象被创建时，如果指定了父对象，那么这个 QWidget 就会成为父对象的子部件。
            这意味着：
            1. 父对象会负责管理子对象的生命周期（即当父对象被销毁时，所有子对象也会被自动销毁）。
            2. 子对象的位置和大小会受到父对象的布局管理（如 QVBoxLayout、QHBoxLayout 等）的影响。
            3. 事件（如鼠标点击、键盘输入等）会先传递给父对象，然后再传递给子对象。
        2）非Widget类（如数据模型、工具类等）通常不需要父对象参数，例如：QString  QByteArray  QFile  QSerialPort
            // 非Widget类构造函数
            QString text = "Hello";
            QByteArray data = "Test data";
            QSerialPort *serial = new QSerialPort();
    4. 父对象的概念
        在 Qt 中，父对象是一个重要的概念，它用于管理对象的生命周期和事件传递。每个 QObject（包括 QWidget）都可以有一个父对象。
        当一个 QObject 被创建时，如果指定了父对象，那么这个 QObject 就会成为父对象的子对象。
        1）父对象的作用：
            1. 内存管理：当父对象被销毁时，所有子对象也会被自动销毁。这避免了内存泄漏的问题。
            2. 事件传递：事件（如鼠标点击、键盘输入等）会先传递给父对象，然后再传递给子对象。这使得事件处理更加灵活。
            3. 布局管理：对于 QWidget 类，父对象还负责管理子部件的位置和大小。通过布局管理器（如 QVBoxLayout、QHBoxLayout 等），父对象可以自动调整子部件的布局。
        2）父对象参数的默认值
            默认值 nullptr：表示默认情况下不设置父对象
            顶级对象：无父对象的QWidget会成为顶级窗口（独立窗口）
            内存管理：无父对象的QObject需要手动管理生命周期（或通过其他方式，如智能指针）
        3）父对象关系的建立需要两个条件：
            1. 构造函数支持：构造函数声明了父对象参数
            2. 调用时传递：调用构造函数时传递了有效的父对象指针
            举例说明：
                // 创建一个QPushButton，设置父对象为mainWindow
                QPushButton *button = new QPushButton("Click", mainWindow);
                // button的父对象是mainWindow，当mainWindow销毁时，button会被自动销毁
            
                // 创建一个QPushButton，不设置父对象（使用默认值nullptr）
                QPushButton *button = new QPushButton("Click");
                // button没有父对象，需要手动delete，否则会内存泄漏
                // delete button; // 需要手动释放 
    5.为什么用 QWidget * 而不是 QPlainTextEdit *
    原因分析：
        1) Qt所有UI组件都继承自QWidget
            - QPlainTextEdit → QAbstractScrollArea → QFrame → QWidget
            - 所以QPlainTextEdit 是 一种QWidget
        2) 多态性和灵活性
            - MainWindow可能传入任何QWidget作为父对象
            - 不限制具体类型，使API更通用
        3) 接口统一
            Qt的统一设计：所有UI组件的构造函数都用 QWidget *parent
    */
    explicit Console(QWidget *parent = nullptr);//explicit 明确的，直白的

    /*
    自定义信号的使用。简单举例:
    1.头文件 (counter.h)
        #ifndef COUNTER_H
        #define COUNTER_H
        #include <QObject>
        class Counter : public QObject
        {
            Q_OBJECT
        public:
            Counter() { m_value = 0; }
            void increment() { m_value++; if (m_value >= 10) emit thresholdReached(m_value); }
        signals:
            void thresholdReached(int value);  // 自定义信号
        private:
            int m_value;
        };
        #endif // COUNTER_H
    2.实现文件 (counter.cpp)：
        #include "counter.h"
        // 发射信号在 increment() 中已处理，无需额外实现
    3.使用示例 (main.cpp)：
        #include <QCoreApplication>
        #include <QDebug>
        #include "counter.h"
        class Receiver : public QObject
        {
            Q_OBJECT
        public slots:
            void onThresholdReached(int value) {
                qDebug() << "Threshold reached with value:" << value;
            }
        };
        int main(int argc, char *argv[])
        {
            QCoreApplication a(argc, argv);
            Counter counter;
            Receiver receiver;
            // 连接信号到槽
            QObject::connect(&counter, SIGNAL(thresholdReached(int)), &receiver, SLOT(onThresholdReached(int)));
            // 触发信号
            for (int i = 0; i < 12; ++i) {
                counter.increment();
            }
            return a.exec();
        }
        在这个例子中，Counter 的 increment() 方法在计数达到 10 时发射 thresholdReached 信号，Receiver 的槽函数接收并打印消息。
        注意，信号声明后无需实现，Qt 的元对象编译器 (moc) 会自动处理连接逻辑。
        可以看到信号 void thresholdReached(int value) 中的形参 value 被传递给了槽函数。让槽函数知道具体发生了什么。
    4. qt中自定义的信号通过 emit 关键字进行发射，与槽函数进行连接。形成信号-槽机制。通常自定义的信号函数的返回值为 void
    */
signals:
    void getData(const QByteArray &data);// 自定义信号，用于将用户输入的数据发送到主窗口

public:
    void putData(const QByteArray &data); // 插入数据到编辑区
    void setLocalEchoEnabled(bool set); // 设置是否启用本地回显

/*
override 关键词的作用是告诉编译器这个函数是重写基类中的虚函数。
如果基类中没有这个函数，或者函数签名不匹配，编译器会报错。这有助于避免因为拼写错误或参数不匹配而导致的错误。
*/    
protected: 
    void keyPressEvent(QKeyEvent *e) override; // 处理键盘事件. 拦截Enter键触发命令执行. 支持“本地回显”（localEchoEnabled），即输入时本身也在控件里显示.
    void mousePressEvent(QMouseEvent *e) override; // 处理鼠标点击事件. 仅聚焦到控件，不触发文本选择。
    void mouseDoubleClickEvent(QMouseEvent *e) override; // 处理鼠标双击事件. 禁止双击选中。
    void contextMenuEvent(QContextMenuEvent *e) override; // 处理上下文菜单事件. 禁止弹出上下文菜单。

private:
    bool m_localEchoEnabled = false; // 是否启用本地回显
};

#endif // CONSOLE_H
