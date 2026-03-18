#include "console.h"

#include <QScrollBar>

/*
在C++中，构造函数的初始化列表使用冒号(:)开始，然后是一系列成员变量的初始化，每个成员之间用逗号分隔。
通过parent参数建立父子关系，确保内存自动管理；当父部件销毁时，Console实例会被自动销毁，避免内存泄漏
    1）调用基类构造函数 QPlainTextEdit(parent)，将父对象传递给基类，确保 Console 对象正确嵌入 Qt 的对象树中。
    2）成员变量 localEchoEnabled 初始化为 false，表示默认情况下不启用本地回显功能。
    3）在构造函数体内设置文档的最大块数为100，限制文本行数，防止内存占用过高。
    4）配置调色板，将文本背景设置为黑色，文本颜色设置为绿色，营造传统终端的视觉效果。
*/
Console::Console(QWidget *parent) 
    : QPlainTextEdit(parent)    // 基类构造函数调用
{
    // 设置文档最大块数为 100，限制显示行数，防止内存占用过高
    /*
    1.功能解释
        document()：调用 QPlainTextEdit 类的方法，返回当前文本编辑控件关联的 QTextDocument 对象指针
        setMaximumBlockCount(100)：设置文档的最大块数为 100。
        块（block）是 QTextDocument 中的一个基本文本单位，通常对应于一行文本。
        因为 Console 是一个基于 QPlainTextEdit 的类，所以可以直接调用 document() 方法获取 QTextDocument 对象指针，
        然后调用 setMaximumBlockCount(100) 方法设置最大块数。
    2.技术原理
        什么是 QTextDocument 中的 "块"？
        QTextDocument 中的 "块"（block）是一个基本的文本单位，通常对应于一行文本。
    */
    document()->setMaximumBlockCount(100); // 限制最大行数为100.防止数据过多导致内存占用过高，保持界面响应速度
    
    // 获取当前调色板并修改颜色属性
    QPalette p = palette();
    p.setColor(QPalette::Base, Qt::black); // 设置背景颜色为黑色，模拟终端风格
    p.setColor(QPalette::Text, Qt::green); // 设置文本颜色为绿色，模拟终端风格
    setPalette(p); // 应用修改后的调色板到控制台
}

/**
 * @brief 将数据插入控制台显示
 * @param data 要显示的数据，作为字节数组传入
 * @details 将 QByteArray 转换为文本插入到编辑区，并自动滚动到底部
 * 功能解释
 *       1.将 QByteArray 转换为文本并插入到编辑区
 *       2.获取垂直滚动条并将其值设置为最大，以自动滚动到底部
 * 技术原理
 *       1.将 QByteArray 转换为文本并插入到编辑区
 *           insertPlainText(data)：QPlainTextEdit 类的方法，将传入的 QByteArray 数据作为文本插入到编辑区。
 *           QByteArray 会被自动转换为 QString 进行显示。
 *       2.获取垂直滚动条并将其值设置为最大，以自动滚动到底部
 *           verticalScrollBar()：QPlainTextEdit 类的方法，返回一个指向垂直滚动条的指针。
 *           setValue(bar->maximum())：将滚动条的值设置为其最大范围，即自动滚动到底部。  
 * 调用流程
 * 串口设备 ──(数据)──> QSerialPort ──(readyRead信号)──> MainWindow::readData()
                                                              │
                                                              ▼
                                                    m_console->putData(data)
                                                              │
                                                              ▼
                                                    Console界面显示数据                                                                                                    
 */ 
 void Console::putData(const QByteArray &data)
{   
    /*  
    引用和指针的区别
    1、指针是一个变量，只不过这个变量存储的是一个地址，指向内存的一个存储单元；
    而引用跟原来的变量实质上是同一个东西，只不过是原变量的一个别名而已。如：
        int a=1;int *p=&a;
        int a=1;int &b=a;
    举例说明：
        int main() {
            int a = 10;
            int b = 20;
            
            // 使用指针
            int *p = &a;
            cout << "指针指向a的值: " << *p << endl;
            p = &b;  // 指针可以重新指向
            cout << "指针指向b的值: " << *p << endl;
            
            // 使用引用
            int &r = a;
            cout << "引用a的值: " << r << endl;
            // r = &b;  // 错误：引用不能重新绑定
            
            // 修改值
            *p = 100;  // 通过指针修改
            cout << "b的值: " << b << endl;
            
            r = 200;  // 通过引用修改
            cout << "a的值: " << a << endl;
            
            return 0;
        }
        输出：
            指针指向a的值: 10
            指针指向b的值: 20
            引用a的值: 10
            b的值: 100
            a的值: 200
    2、详细对比： 
        1）定义方式
            引用：使用 & 符号定义，例如：int &ref = original;
            指针：使用 * 符号定义，例如：int *ptr = &original;
        2）初始化要求
            引用：必须在定义时初始化，并且一旦绑定到一个对象，就不能再改变引用的对象。
            指针：可以在定义时不初始化，可以指向不同的对象，也可以指向 nullptr。
        3）访问方式
            引用：直接使用引用变量访问对象成员，例如：ref++;
            指针：需要使用解引用操作符 * 来访问对象成员，例如：(*ptr)++;
        4）内存管理
            引用：由编译器自动管理，不需要手动释放内存。
            指针：需要手动管理内存，使用 new 分配内存后需要使用 delete 释放内存，否则会导致内存泄漏。
        5）空值处理
            引用：不能为 null，必须引用一个有效的对象。
            指针：可以为 null，表示不指向任何对象。
    */

    // 将字节数组转换为文本并插入到编辑区
    insertPlainText(data);

    /*
    获取垂直滚动条并将其值设置为最大，以自动滚动到底部.
    串口设备 ──(数据)──> QSerialPort ──(readyRead信号)──> MainWindow::readData()
                                                              │
                                                              ▼
                                                    m_console->putData(data)
                                                              │
                                                              ▼
    设置滚动条最大值<──获取滚动条最大值<──获取垂直滚动条<──insertPlainText(data)插入文本到文档末尾   
    */ 
    QScrollBar *bar = verticalScrollBar();
    bar->setValue(bar->maximum());
}

/**
 * @brief 设置本地回显功能是否启用
 * @param set 布尔值，表示是否启用本地回显
 * @details 当本地回显启用时，用户输入的字符会在控制台中显示；
 *          当本地回显禁用时，用户输入的字符不会在控制台中显示，
 *          但仍然会通过 getData 信号发送出去。
 * 本地回显是什么？
 * 就是用户在控制台输入字符时，是否在界面上显示这些字符。
 * 启用本地回显：用户可以看到自己输入的内容，适合常规终端操作
 * 禁用本地回显：用户输入的内容不显示，适合输入密码等敏感信息的场景
 */
void Console::setLocalEchoEnabled(bool set)
{
    // 设置本地回显功能是否启用
    m_localEchoEnabled = set;
}


/**
 * @brief 处理键盘按下事件
 * @param e 键盘事件对象
 * @details 处理用户在控制台的键盘输入，过滤导航键，控制本地回显，并发送输入数据
 */
void Console::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) 
    {
    //忽略方向键盘和退格键  
    case Qt::Key_Backspace: //退格键Backspace
    case Qt::Key_Up:        //上方向键	↑
    case Qt::Key_Down:      //下方向键	↓
    case Qt::Key_Left:      //左方向键	←
    case Qt::Key_Right:     //右方向键	→
        break;
    
    default:
        if (m_localEchoEnabled) //先判断是否开启回显
        {
            /*显示输入的字符
            为什么用 QPlainTextEdit::keyPressEvent(e) 而不是insertPlainText(e->text())？
            1. 功能完整性
            QPlainTextEdit::keyPressEvent() 会处理完整的键盘事件，包括显示输入的字符.
            作为 Qt 标准控件 QPlainTextEdit 的默认键盘事件处理方法，它会：
                1)处理键盘输入：捕获用户按下的按键
                2)显示输入字符：在文本编辑区域显示用户输入的字符
                3)处理光标位置：自动更新光标位置到输入字符之后
                4)处理特殊按键：如退格键、删除键等
                5)维护编辑状态：如撤销/重做历史记录等
            insertPlainText()：仅执行单一功能 - 向文本编辑区域插入纯文本，不会处理其他键盘事件相关的逻辑.
            还需要手动处理光标位置、特殊按键等
            */
            QPlainTextEdit::keyPressEvent(e);// 每输入一个字符，都会调用基类的 keyPressEvent() 方法来处理输入事件，从而在控制台中显示输入的字符。
        }
        /*发送按键数据到主窗口.每次按键输入的值都会下发到串口发送模块，供串口发送到设备端。
        1. e->text()获取按键对应的文本（类型为 QString）
        2. toLocal8Bit() 是 Qt 中 QString 类的成员方法，用于将字符串转换为本地编码的字节数组（QByteArray）。
        作用是将用户按键对应的文本转换为适合串口传输的字节格式。因为串口传输的是二进制数据（字节流）.
        3. 举一反三，其他可选编码
            toUtf8()：转换为 UTF-8 编码（跨平台通用）
            toLatin1()：转换为 Latin-1 编码（仅支持西欧字符）
            toAscii()：转换为 ASCII 编码（已弃用，推荐使用 toLatin1()）
        */
        emit getData(e->text().toLocal8Bit()); // 将按键转换为 QByteArray 发送出去，供 MainWindow 传给串口。
        break;
    }
}

/**
 * @brief 处理鼠标按下事件
 * @param e 鼠标事件对象（未使用）
 * @details 当用户点击控制台时，此函数会被调用，
 *          它会将焦点设置到控制台控件上，但不会触发默认的文本选择行为。
 *          这样设计可以确保用户点击控制台后，键盘输入能够正确地被捕获。
 */
void Console::mousePressEvent(QMouseEvent *e)
{
    /*
    1.功能解释
        1.仅聚焦到控件，不触发文本选择
        setFocus()：将输入焦点设置到当前控件，使其成为活动窗口，准备接受用户输入。
    2.Q_UNUSED(e)：
        Qt 宏，用于标记参数 e 未被使用，避免编译器产生未使用参数的警告
        表明此函数不关心鼠标事件的具体细节（如点击位置、按键状态等）
    3. setFocus()：
        1) 调用 QWidget::setFocus() 方法
        2) 将键盘焦点设置到当前 Console 控件
        3) 使控件成为活动的输入接收器，能够接收后续的键盘事件
        深入说明：比如当用户打开软件后并点击了连接按钮（就是工具栏中两个插头对接的图标）后。若此时鼠标移动到控制台（软件的黑色区域），
        点击键盘的输入字符会发现控制台并没有显示字符，原因就是控制台没有获得输入焦点。只有当用户点击了控制台区域后，
        控制台才会获得输入焦点，此时键盘输入的字符才会显示在控制台上。
    */
    Q_UNUSED(e);
    // 仅聚焦到控件，不触发文本选择
    /*
    其实焦点可以简单理解为当前光标的位置，用户输入的字符会显示在这个位置。
    通过 setFocus() 将焦点设置到 Console 控件上，使得用户点击控制台后，键盘输入能够正确地被捕获并显示在控制台上。
    */
    setFocus();
}

void Console::mouseDoubleClickEvent(QMouseEvent *e)
{
    Q_UNUSED(e);
}
