#ifndef RESULT_H
#define RESULT_H

#include <QDialog>
#include <QTextBrowser>
#include <stack>

class MainWindow; // Forward declaration

namespace Ui {
class result;
}

class result : public QDialog
{
    Q_OBJECT

public:
    explicit result(QWidget *parent = nullptr, MainWindow *homeWindow = nullptr);
    ~result();

    // Method to get the QTextBrowser
    QTextBrowser* getTextBrowser();

    void setBrowser(std::string url);

    void clearBrowser();

private slots:
    void handleAnchorClicked(QUrl url);
    void on_pushButton_clicked();
    void on_pushButton_2_clicked();


private:
    Ui::result *ui;
    std::stack<std::string> Stack;
    std::stack<std::string> sForward;
    MainWindow *homeWindow; // Pointer to hold the reference to MainWindow
};

#endif // RESULT_H
