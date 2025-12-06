#include "result.h"
#include "ui_result.h"
#include "mainwindow.h" // Include MainWindow here
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <iostream>
#include <regex>
#include <string>
#include <stack>

using namespace std;

result::result(QWidget *parent, MainWindow *homeWindow)
    : QDialog(parent), ui(new Ui::result), homeWindow(homeWindow)
{
    ui->setupUi(this);
    connect(ui->textBrowser, &QTextBrowser::anchorClicked, this, &result::handleAnchorClicked);
}

string extract_number(string url) {
    std::regex pattern(R"(https://0\.0\.0\.(\d+))");
    std::smatch matches;

    if (std::regex_search(url, matches, pattern)) {
        if (matches.size() > 1) {
            std::string number = matches[1].str();
            cout << "Extracted number: " << number << std::endl;
            return number;
        } else {


            return "-1";
        }
    } else {
        string no = "";
        for (char c : url) {
            if (isdigit(c)) {
                no += c;
            }
        }


        return no;
    }

    return "-1";
}

void result::clearBrowser() {
    cout << "clearing" << endl;
    ui->textBrowser->clear();
}

void result::handleAnchorClicked(QUrl url) {
    stack<string>().swap(sForward);
    clearBrowser();

    string input = url.path().toStdString();

    string no = "";
    for (char c : input) {
        if (isdigit(c)) {
            no += c;
        }
    }

    string u = "https://0.0.0." + no;

    setBrowser(u);
}

void result::setBrowser(string url) {

    ui->plainTextEdit->setPlainText(url.c_str());
    clearBrowser();
    Stack.push(url);


    string path = "D:\\DE 44 CE 2022\\mySemData\\sem 4\\dsa\\project\\SearchEngine\\data\\";
    string no = extract_number(url);
    string name = path + no + ".txt";

    QString qName = QString::fromStdString(name);

    QFile file(qName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "File Error", "Unable to open file: " + qName);
        return;
    }

    QTextStream in(&file);
    QString content = in.readAll();
    file.close();

    ui->textBrowser->insertHtml(content);

}

void result::on_pushButton_2_clicked() {
    if (!sForward.empty()) {
        string top = sForward.top();
        sForward.pop();
        setBrowser(top);
    } else {
        cout << "error" << endl;
    }
}

void result::on_pushButton_clicked() {
    if (Stack.size() != 1) {
        sForward.push(Stack.top());
        Stack.pop();
        string top = Stack.top();
        Stack.pop();
        setBrowser(top);
    } else {
        Stack.pop();
        this->hide();
        if (homeWindow) {
            homeWindow->show();
        }
    }
}



QTextBrowser* result::getTextBrowser() {
    return ui->textBrowser;
}

result::~result() {
    delete ui;
}
