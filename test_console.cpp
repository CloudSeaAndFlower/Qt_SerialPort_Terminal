#include <QtTest/QtTest>
#include "console.h"

class TestConsole : public QObject
{
    Q_OBJECT

private slots:
    void test_setLocalEchoEnabled();
    void test_putData_appendsTextAndScrolls();
};

void TestConsole::test_setLocalEchoEnabled()
{
    Console console;
    // 默认应为 false
    QVERIFY(!console.isLocalEchoEnabled());

    console.setLocalEchoEnabled(true);
    QVERIFY(console.isLocalEchoEnabled());

    console.setLocalEchoEnabled(false);
    QVERIFY(!console.isLocalEchoEnabled());
}

void TestConsole::test_putData_appendsTextAndScrolls()
{
    Console console;
    QByteArray data("Hello, World!\n");

    int oldBlockCount = console.document()->blockCount();
    console.putData(data);

    // 检查文本是否被追加
    QString text = console.toPlainText();
    QVERIFY(text.endsWith("Hello, World!\n"));

    // 检查块数增加
    int newBlockCount = console.document()->blockCount();
    QVERIFY(newBlockCount > oldBlockCount);

    // 检查滚动条是否在底部
    QScrollBar *bar = console.verticalScrollBar();
    QCOMPARE(bar->value(), bar->maximum());
}

QTEST_MAIN(TestConsole)
#include "test_console.moc"


void TestConsole::test_keyPressEvent_localEchoEnabled()
{
    Console console;
    console.setLocalEchoEnabled(true);

    QSignalSpy spy(&console, SIGNAL(getData(QString)));

    QKeyEvent event(QEvent::KeyPress, Qt::Key_A, Qt::NoModifier, "a");
    QTest::sendEvent(&event, &console);

    // 检查文本是否被插入
    QVERIFY(console.toPlainText().endsWith("a"));
    // 检查信号是否发出
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.takeFirst().at(0).toString(), QString("a"));
}

void TestConsole::test_keyPressEvent_localEchoDisabled()
{
    Console console;
    console.setLocalEchoEnabled(false);

    QSignalSpy spy(&console, SIGNAL(getData(QString)));

    QKeyEvent event(QEvent::KeyPress, Qt::Key_A, Qt::NoModifier, "a");
    QTest::sendEvent(&event, &console);

    // 检查文本未插入
    QVERIFY(!console.toPlainText().endsWith("a"));
    // 检查信号未发出
    QCOMPARE(spy.count(), 0);
}

void TestConsole::test_keyPressEvent_ignoreSpecialKeys()
{
    Console console;
    console.setLocalEchoEnabled(true);

    QString before = console.toPlainText();

    QList<int> ignoreKeys = {Qt::Key_Backspace, Qt::Key_Up, Qt::Key_Down, Qt::Key_Left, Qt::Key_Right};
    for (int key : ignoreKeys) {
        QKeyEvent event(QEvent::KeyPress, key, Qt::NoModifier, "");
        QTest::sendEvent(&event, &console);
        // 文本不变
        QCOMPARE(console.toPlainText(), before);
    }
}
