#include "settinsdialog.h"
#include "ui_settinsdialog.h"

#include <QtSerialPort/QSerialPortInfo>
#include <QLineEdit>

SettingsDialog::SettingsDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SettinsDialog)
{
    ui->setupUi(this);

    /*
    validator：验证控件/验证器
    作用：
        1）整数范围约束：QIntValidator是Qt的内置验证器类，通过设置bottom（最小值）和top（最大值）属性，限制输入值必须在指定区间内。
        2）动态验证反馈：
            当用户输入时，验证器会实时检查输入内容：
            有效值：返回QValidator::Acceptable，允许输入。
            中间状态：返回QValidator::Intermediate（如输入不完整数字），允许继续编辑但提示潜在错误。
            无效值：返回QValidator::Invalid，阻止输入并触发界面警告（如文本框变红）。
        3）输入框绑定：通过QLineEdit::setValidator(intValidator)将验证器关联到对应输入框，实现实时验证。例如：
            cpp
            // 在SettingsDialog构造函数中初始化验证器
            intValidator = new QIntValidator(110, 115200, this);
            ui->baudRateLineEdit->setValidator(intValidator);
    */
    intValidator = new QIntValidator(0, 4000000, this);//设置取值范围

    /*
    QComboBox的insertPolicy决定了当用户输入不在列表中的文本时，如何处理。
    可能的策略包括NoInsert、InsertAtTop、InsertAtBottom、InsertAtCursor等等。
    用户这里设置的是NoInsert，所以应该是不允许插入新项。

    策略枚举值	行为描述
    QComboBox::NoInsert             输入内容不添加到列表，仅临时显示
    QComboBox::InsertAtTop          输入内容添加到列表顶部
    QComboBox::InsertAtCursor       输入内容添加到当前光标位置
    QComboBox::InsertAtBottom       输入内容添加到列表底部
    QComboBox::InsertAlphabetically	按字母顺序插入
    */
    ui->baudRateBox->setInsertPolicy(QComboBox::NoInsert);

    //把UI界面中的按钮绑定槽函数
    /*
    &SettingsDialog::apply 前的 & 符号是C++语言中获取成员函数指针的标准语法要求，其作用是显式获取成员函数的地址。
    在C++中，任何函数（包括普通函数和类成员函数）的地址都需要通过 & 运算符获取
    （1）对于普通函数：
        void myFunction();
        auto funcPtr = &myFunction;  // 正确：获取函数地址
    （2）对于类成员函数，语法更严格：
        class MyClass {
        public:
            void memberFunc();
        };
        auto memFuncPtr = &MyClass::memberFunc;  // 正确：获取成员函数地址
    */
    connect(ui->applyButton, &QPushButton::clicked,
            this, &SettingsDialog::apply);

    /*
    1、在Qt的信号槽机制中，QOverload<int>的作用是明确指定要连接的信号的重载版本，用于解决因信号重载导致的参数类型歧义问题。
    因为在QComboBox的currentIndexChanged信号存在两个重载版本：
        void currentIndexChanged(int index)（带int参数）
        void currentIndexChanged(const QString &text)（带QString参数）
    QOverload<int>::of(...)通过显式指定参数类型（此处为int），强制选择currentIndexChanged(int)这个重载版本
    2、 &SettingsDialog::apply 前的 & 符号是C++语言中获取成员函数指针的标准语法要求，其作用是显式获取成员函数的地址。
    在C++中，任何函数（包括普通函数和类成员函数）的地址都需要通过 & 运算符获取
    （1）对于普通函数：
        void myFunction();
        auto funcPtr = &myFunction;  // 正确：获取函数地址
    （2）对于类成员函数，语法更严格：
        class MyClass {
        public:
            void memberFunc();
        };
        auto memFuncPtr = &MyClass::memberFunc;  // 正确：获取成员函数地址
    */
    connect(ui->serialPortInfoListBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SettingsDialog::showPortInfo);

    /*
    在SettingsDialog类的实现中，checkCustomBaudRatePolicy被定义为槽函数，连接到波特率组合框的currentIndexChanged信号.
    1、checkCustomBaudRatePolicy()功能描述：
    (1)当用户选择组合框中的某个选项时，该函数会被触发。
    (2)通过检查当前选项的索引（idx）是否对应自定义波特率（例如，组合框中可能有一个“自定义”选项），来判断是否需要启用组合框的编辑功能。
    (3)如果用户选择了自定义波特率选项，函数会将组合框设置为可编辑状态，允许用户输入自定义的波特率值，并设置一个整数验证器（如QIntValidator）来确保输入的是有效数字。
    (4)如果用户选择了其他预设的波特率选项，则组合框将不可编辑，保持显示预设值。
    2、信号触发机制
    (1)用户交互触发：当用户通过鼠标点击或键盘方向键选择QComboBox中的不同选项时，控件内部会检测到当前选中项的变化。
    (2)索引计算：QComboBox内部维护一个基于0的索引列表（从0开始，按添加顺序递增）。例如，若组合框包含["9600", "19200", "自定义"]，
       则索引分别为0、1、2。
    (3)信号发射：当选中项变化时，QComboBox自动发射currentIndexChanged(int index)信号，并将当前选中项的索引作为参数传递。
       此处currentIndexChanged(int)信号的int参数会直接传递给槽函数checkCustomBaudRatePolicy(int idx).
    (4)参数自动注入:Qt的元对象系统（Meta-Object System）在信号触发时，会自动将当前索引值注入到连接的槽函数参数中，无需手动获取。

    3、在Qt的信号槽机制中，QOverload<int>的作用是明确指定要连接的信号的重载版本，用于解决因信号重载导致的参数类型歧义问题。
    因为在QComboBox的currentIndexChanged信号存在两个重载版本：
        void currentIndexChanged(int index)（带int参数）
        void currentIndexChanged(const QString &text)（带QString参数）
    QOverload<int>::of(...)通过显式指定参数类型（此处为int），强制选择currentIndexChanged(int)这个重载版本
    */
    connect(ui->baudRateBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SettingsDialog::checkCustomBaudRatePolicy);
}

SettingsDialog::~SettingsDialog()
{
    delete ui;
}

/*
SettingsDialog::settings()是一个成员函数，返回类型是SettingsDialog::Settings
为什么返回类型也要用SettingsDialog::Settings而不是直接Settings。这可能是因为Settings是一个嵌套类型（比如类或结构体），
定义在SettingsDialog内部。在这种情况下，外部作用域无法直接识别Settings，必须通过SettingsDialog::Settings来限定。
*/
SettingsDialog::Settings SettingsDialog::settings() const
{
    return currentSettings;
}

void SettingsDialog::showPortInfo(int idx)
{
    if(idx == -1)
        return;

    /*
    首先通过idx索引，然后使用itemData()获取该索引对应的用户数据，接着将其转换为字符串列表。
    说明：
        idx组合框中当前项的索引。
        itemData(idx)：获取该索引项关联的用户数据（此处存储的是串口号）。
        .toStringList()：将用户数据从QVariant类型转换为QStringList类型，即字符串列表类型。
            QVariant内部通过联合体（union） 存储具体数据，并维护一个类型标志（type flag） 标识当前存储的数据类型（如QVariant::Int、QVariant::String等）。
            若未初始化或数据被清除，类型标志设为QVariant::Invalid
      QStringList类型的用法：
            //初始化列表
            QStringList list2 << "Apple" << "Banana" << "Cherry";

            // 从字符串分割创建
            QString str = "one,two,three";
            QStringList list3 = str.split(","); // ["one", "two", "three"]

            // 跳过空项分割
            QString strWithEmpty = "Android,,Qt Creator,Java";
            QStringList list4 = strWithEmpty.split(",", QString::SkipEmptyParts); // ["Android", "Qt Creator", "Java"]
    典型应用
    多值数据存储：当列表项需要关联多个字符串值时（如串口参数列表），可通过setData()存储QStringList，再通过toStringList()提取。
    示例代码：
        // 添加带用户数据的列表项
        ui->serialPortInfoListBox->addItem("Port 1", QVariant(QStringList() << "9600" << "8N1"));

        // 获取并转换用户数据
        int idx = ui->serialPortInfoListBox->currentIndex();
        QStringList portInfo = ui->serialPortInfoListBox->itemData(idx).toStringList();
        // portInfo 此时为 ["9600", "8N1"]
    */
    const QStringList list = ui->serialPortInfoListBox->itemData(idx).toStringList();

    /*
    首先分解代码的各个部分：
    1、ui->descriptionLabel->setText(...): 这部分是在设置一个UI元素的文本，具体是descriptionLabel这个标签的文本内容。
      setText是Qt中QLabel或类似控件的成员函数，用于设置显示的文本。
    2、tr("Description: %1"): 这里使用了Qt的翻译函数tr(),tr（全称“translate”）用于国际化，将字符串"Description: %1"标记为可翻译的。%1是一个占位符，用于后续替换。
       类似于printf("Description:%d", ....);
       在Qt的应用程序中，使用tr()包裹的字符串会被提取到翻译文件中，这样当应用程序需要支持多种语言时，可以通过加载相应的翻译文件来显示对应语言的文本。
       示例：若当前语言为中文，可能翻译为"描述: %1"。
    3、 .arg(...): QString的格式化方法，用于替换%1占位符。
        类似于printf("Description:%d", x);中的x
        此处动态填充描述内容，形成最终显示的字符串。
    4、条件表达式：list.count() > 1 ? list.at(1) : tr(blankString)
        list.count() > 1：判断列表的元素数量是否大于1。如果是，返回true，否则false。
        如果条件为真，返回list.at(1)，即列表中的第二个元素（索引从0开始）。
        如果条件为假，返回tr(blankString)，这里blankString可能是一个变量，tr()同样用于翻译，但这里可能是一个空字符串或者默认的占位符。
    */
    ui->descriptionLabel->setText( tr("Description:%d").arg( list.count() > 1 ? list.at(1) : tr("blankString") ) );
    ui->manufacturerLlabel->setText( tr("manufacturer:%1").arg( list.count() > 2 ? list.at(2) : tr("blankString") ) );
    ui->serialNumberLabel->setText( tr("Serial number:%1").arg( list.count() > 3 ? list.at(3) : tr("blankString") ) );
    ui->locationLlabel->setText( tr("Location:%1").arg( list.count() > 4 ? list.at(4) : tr("blankString") ) );
    ui->vidLabel->setText( tr("Vendor ID:%1").arg( list.count() > 5 ? list.at(5) : tr("blankString") ) );
    ui->pidLabel->setText( tr("Product ID::%1").arg( list.count() > 6 ? list.at(6) : tr("blankString") ) );
}

void SettingsDialog::apply()
{
    updateSettings();//将设置的值更新保存
    hide();//设置完成后隐藏设置窗口
}

/*
在SettingsDialog类的实现中，checkCustomBaudRatePolicy被定义为槽函数，连接到波特率组合框的currentIndexChanged信号.
checkCustomBaudRatePolicy()功能描述：
(1)当用户选择组合框中的某个选项时，该函数会被触发。
(2)通过检查当前选项的索引（idx）是否对应自定义波特率（例如，组合框中可能有一个“自定义”选项），来判断是否需要启用组合框的编辑功能。
(3)如果用户选择了自定义波特率选项，函数会将组合框设置为可编辑状态，允许用户输入自定义的波特率值，并设置一个整数验证器（如QIntValidator）来确保输入的是有效数字。
(4)如果用户选择了其他预设的波特率选项，则组合框将不可编辑，保持显示预设值。
*/
void SettingsDialog::checkCustomBaudRatePolicy(int idx)
{
    /*
    1通过idx索引，然后使用itemData()获取该索引对应的用户数据.
    说明：
        idx组合框中当前项的索引。
        itemData(idx)：获取该索引项关联的用户数据（此处存储的是波特率）
        isValid()则是检查 itemData(idx) 数据的有效性.若当前索引是用户自定义波特率的索引项则当前用户数据为非有效
    itemData()返回的数据类型是 QVariant 类(中文意思：变体类)
    QVariant内部通过联合体（union） 存储具体数据，并维护一个类型标志（type flag） 标识当前存储的数据类型（如QVariant::Int、QVariant::String等）。
    若未初始化或数据被清除，类型标志设为QVariant::Invalid
    如：
        QVariant var1; // 默认构造，无效
        QVariant var2 = QVariant(); // 显式空值，无效
        QVariant var3 = 10; // 有效（存储int）
        QVariant var4 = "text"; // 有效（存储QString）

    2 QComboBox::itemData()的上下文应用
      1）绑定机制
        通过addItem(text, userData)或setItemData(idx, data)将用户数据（QVariant类型）关联到选项
        用户数据支持任意Qt兼容类型（如int、QString、QColor、自定义类等）。
      2）有效性检查场景
        未设置用户数据：调用addItem("Option")未指定userData时，默认存储QVariant()（无效）。
        数据被覆盖/清除：后续调用setItemData(idx, QVariant())会重置为无效状态。
        类型不兼容：存储自定义类型但未注册，或尝试转换不支持的类型（如QVariant::Invalid无法转换为int）。
      举例：
        QComboBox *combo = new QComboBox;
        combo->addItem("Option 1", 100); // 有效数据   添加索引0
        combo->addItem("Option 2"); // 无效数据（默认QVariant()）  添加索引1

        // 检查索引0的数据有效性
        QVariant data = combo->itemData(0);
        if (data.isValid()) { // true
            qDebug() << "Value:" << data.toInt(); // 输出100
        }

        // 检查索引1的数据有效性
        data = combo->itemData(1);
        if (!data.isValid()) { // true
            qDebug() << "Data is invalid!"; // 触发警告
        }
    */
    bool isCustomBaudRate = !ui->baudRateBox->itemData(idx).isValid();//检查itemData是否有效来判断是否为自定义选项
    ui->baudRateBox->setEditable(isCustomBaudRate);//如果用户选择了自定义波特率选项，函数会将组合框设置为可编辑状态
    if(isCustomBaudRate)
    {
        ui->baudRateBox->clearEditText(); //清空已经编辑内容.方便重新输入
        QLineEdit *edit = ui->baudRateBox->lineEdit();
        //设置参数的有效范围.有效值范围被在验证器 intValidator 中被设置了
        edit->setValidator(intValidator);
    }
}

void SettingsDialog::checkCustomDevicePathPolicy(int idx)
{
    /*
    1通过idx索引，然后使用itemData()获取该索引对应的用户数据.
    说明：
        idx组合框中当前项的索引。
        itemData(idx)：获取该索引项关联的用户数据（此处存储的是波特率）
        isValid()则是检查 itemData(idx) 数据的有效性.若当前索引是用户自定义波特率的索引项则当前用户数据为非有效
    itemData()返回的数据类型是 QVariant 类(中文意思：变体类)
    QVariant内部通过联合体（union） 存储具体数据，并维护一个类型标志（type flag） 标识当前存储的数据类型（如QVariant::Int、QVariant::String等）。
    若未初始化或数据被清除，类型标志设为QVariant::Invalid
    如：
        QVariant var1; // 默认构造，无效
        QVariant var2 = QVariant(); // 显式空值，无效
        QVariant var3 = 10; // 有效（存储int）
        QVariant var4 = "text"; // 有效（存储QString）

    2 QComboBox::itemData()的上下文应用
      1）绑定机制
        通过addItem(text, userData)或setItemData(idx, data)将用户数据（QVariant类型）关联到选项
        用户数据支持任意Qt兼容类型（如int、QString、QColor、自定义类等）。
      2）有效性检查场景
        未设置用户数据：调用addItem("Option")未指定userData时，默认存储QVariant()（无效）。
        数据被覆盖/清除：后续调用setItemData(idx, QVariant())会重置为无效状态。
        类型不兼容：存储自定义类型但未注册，或尝试转换不支持的类型（如QVariant::Invalid无法转换为int）。
      举例：
        QComboBox *combo = new QComboBox;
        combo->addItem("Option 1", 100); // 有效数据   添加索引0
        combo->addItem("Option 2"); // 无效数据（默认QVariant()）  添加索引1

        // 检查索引0的数据有效性
        QVariant data = combo->itemData(0);
        if (data.isValid()) { // true
            qDebug() << "Value:" << data.toInt(); // 输出100
        }

        // 检查索引1的数据有效性
        data = combo->itemData(1);
        if (!data.isValid()) { // true
            qDebug() << "Data is invalid!"; // 触发警告
        }
    */
    bool isCustomPath = !ui->serialPortInfoListBox->itemData(idx).isValid();
    ui->serialPortInfoListBox->setEditable(isCustomPath);
    if(isCustomPath)
    {
        ui->serialPortInfoListBox->clearEditText();//清空已经编辑内容.方便重新输入
    }
}

/*
参数选项初始化:
波特率设置：向baudRateBox组合框添加标准波特率选项（如9600、19200、38400、115200）及“Custom”自定义选项，支持用户选择或输入非标准速率。
数据位配置：在dataBitsBox中提供5-8位数据长度选项，默认选中8位（通过setCurrentIndex(3)实现）。
奇偶校验：通过parityBox提供无校验、偶校验、奇校验、标记校验和空格校验五种模式。
停止位与流控制：分别在stopBitsBox（1/2位停止位）和flowControlBox（无流控/硬件RTS-CTS/软件XON-XOFF）中配置对应选项。
*/
void SettingsDialog::fillPortsParameters()
{
    /*
    QStringLiteral是一个宏，用于在编译时将字符串字面量转换为QString对象，而不是在运行时进行转换。
    QStringLiteral("9600")这里QStringLiteral用于创建QString对象，作为组合框的显示文本。
    原理：
    编译期字符串转换优化
    机制原理：QStringLiteral在编译阶段将字符串字面量（如"9600"）直接转换为QString对象并存储在程序的只读内存段（通常位于.rodata节）。
        这避免了运行时通过QString构造函数动态分配内存和复制字符数据的开销。
    性能对比：若使用普通字符串字面量（如"9600"）配合QString构造函数（如QString("9600")），每次调用都会在堆栈上创建临时QString对象，
        涉及内存分配、字符复制和析构操作。而QStringLiteral通过编译期优化，将字符串“内联”为静态数据，运行时直接引用，显著减少开销。
    */
    ui->baudRateBox->addItem(QStringLiteral("9600"), QSerialPort::Baud9600);
    ui->baudRateBox->addItem(QStringLiteral("19200"), QSerialPort::Baud19200);
    ui->baudRateBox->addItem(QStringLiteral("38400"), QSerialPort::Baud38400);
    ui->baudRateBox->addItem(QStringLiteral("115200"), QSerialPort::Baud115200);
    /*
    使用tr()包裹的字符串会被提取到翻译文件中，这样当应用程序需要支持多种语言时，可以通过加载相应的翻译文件来显示对应语言的文本。
    串口设置对话框：在fillPortsParameters()中，tr("Custom")使“自定义波特率”选项可翻译。
        当用户使用中文界面时，组合框显示“自定义”；英文界面则显示“Custom”，无需修改代码。
    代码可维护性：若需修改翻译文本（如将“Custom”改为“User-defined”），仅需更新翻译文件，无需重构代码，降低维护成本。
    */
    ui->baudRateBox->addItem(tr("Custom"));

    //数据位
    ui->dataBitsBox->addItem(QStringLiteral("5"), QSerialPort::Data5);
    ui->dataBitsBox->addItem(QStringLiteral("6"), QSerialPort::Data6);
    ui->dataBitsBox->addItem(QStringLiteral("7"), QSerialPort::Data7);
    ui->dataBitsBox->addItem(QStringLiteral("8"), QSerialPort::Data8);
    ui->dataBitsBox->setCurrentIndex(3);//设置默认的数据位为8

    //校验
    ui->parityBox->addItem(QStringLiteral("None"), QSerialPort::NoParity);
    ui->parityBox->addItem(QStringLiteral("Even"), QSerialPort::EvenParity);
    ui->parityBox->addItem(QStringLiteral("Odd"), QSerialPort::OddParity);
    ui->parityBox->addItem(QStringLiteral("Space"), QSerialPort::SpaceParity);
    ui->parityBox->addItem(QStringLiteral("Mark"), QSerialPort::MarkParity);

    //停止位
    ui->stopBitsBox->addItem(QStringLiteral("1"), QSerialPort::OneStop);
    ui->stopBitsBox->addItem(QStringLiteral("1.5"), QSerialPort::OneAndHalfStop);
    ui->stopBitsBox->addItem(QStringLiteral("2"), QSerialPort::TwoStop);

    //流控
    ui->flowControlBox->addItem(QStringLiteral("None"), QSerialPort::NoFlowControl);
    ui->flowControlBox->addItem(QStringLiteral("RTS/CTS"), QSerialPort::HardwareControl);
    ui->flowControlBox->addItem(QStringLiteral("XON/XOFF"), QSerialPort::SoftwareControl);
}

void SettingsDialog::updateSettings()
{
    /*
    这条语句获取的是用户当前在串口列表中选择的那个串口的名称或描述。
    具体来说，serialPortInfoListBox中的每个项应该对应一个可用的串口，
    而currentText()返回的是当前选中的那个串口的文本，比如“COM3”或者“/dev/ttyUSB0”等
    */
    currentSettings.name = ui->serialPortInfoListBox->currentText();

    /*
    baudRateBox的类型是一个QComboBox，用于选择串口波特率。示例中通常预置了常见波特率选项（如9600、19200、38400、57600、115200等），
    并可能包含一个“自定义”（Custom）选项。
    在默认实现中，索引4通常对应“自定义”选项（具体索引值可能因示例版本略有差异，需结合代码确认）。例如：

    // 典型初始化代码（示例片段）
    ui->baudRateBox->addItem(QStringLiteral("9600"), 9600);
    ui->baudRateBox->addItem(QStringLiteral("19200"), 19200);
    ui->baudRateBox->addItem(QStringLiteral("38400"), 38400);
    ui->baudRateBox->addItem(QStringLiteral("57600"), 57600);
    ui->baudRateBox->addItem(QStringLiteral("115200"), 115200);
    ui->baudRateBox->addItem(QStringLiteral("Custom"), -1); // 索引4或5，取决于添加顺序
    */
    if(ui->baudRateBox->currentIndex() == 4)//currentIndex() 是当前项的索引号.因为第4项是用户自定义波特率所以要特别提出来
    {
        currentSettings.baudRate = ui->baudRateBox->currentText().toInt();//因为输入的是字符串所以要将字符串转换成整数类型
    }
    else
    {
        /*
        baudRateBox->currentIndex() 中除了第4项目是自定义波特率外其他的都是固定的波特率
        因为有很多项所以用索引号来对各项进行查找
        首先通过currentIndex()获取当前选中的索引，然后使用itemData()获取该索引对应的用户数据，接着将其转换为整数。
        说明：
            ui->baudRateBox->currentIndex()：获取当前选中的组合框项索引。
            itemData(index)：获取该索引项关联的用户数据（此处存储的是波特率的枚举值）。
            .toInt()：将用户数据从QVariant类型转换为int类型（因为QSerialPort::BaudRate是枚举，底层用整数存储）。
            static_cast：将整数强制转换为QSerialPort::BaudRate枚举类型，用于设置串口波特率。
        */
        currentSettings.baudRate = static_cast<QSerialPort::BaudRate>(ui->baudRateBox->itemData(ui->baudRateBox->currentIndex()).toInt());
    }
    currentSettings.stringBaudRate = QString::number(currentSettings.baudRate);

    currentSettings.dataBits = static_cast<QSerialPort::DataBits>(ui->dataBitsBox->itemData(ui->baudRateBox->currentIndex()).toInt());
    currentSettings.stringDataBits = ui->dataBitsBox->currentText();

    currentSettings.parity = static_cast<QSerialPort::Parity>(ui->parityBox->itemData(ui->parityBox->currentIndex()).toInt());
    currentSettings.stringParity = ui->parityBox->currentText();

    currentSettings.stopBits = static_cast<QSerialPort::StopBits>(ui->stopBitsBox->itemData(ui->stopBitsBox->currentIndex()).toInt());
    currentSettings.stringStopBits = ui->stopBitsBox->currentText();

    currentSettings.flowControl = static_cast<QSerialPort::FlowControl>(ui->flowControlBox->itemData(ui->flowControlBox->currentIndex()).toInt());
    currentSettings.stringFlowControl = ui->flowControlBox->currentText();

    /*
    在Qt框架中，QCheckBox::isChecked()函数的作用是获取复选框（QCheckBox）当前是否处于选中状态，并返回对应的布尔值（true表示选中，false表示未选中）
    */
    currentSettings.localEchoEnabled = ui->localEchoCheckBox->isChecked();
}
