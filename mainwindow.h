#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "graph.h"

#include "tst.h"
#include "result.h"

#include <QMainWindow>
#include <QListWidget>

#include <vector>

#include <iostream>
using namespace std;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class result; // Forward declaration

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void explore(const string& name, unordered_map<string, bool>& is_explored, Graph& graph, const string& path);
    void showResult(string word);


private slots:
    void on_pushButton_clicked();
    void handleAnchorClicked(const QUrl &url);
    void onSearchTextChanged(const QString &text);
    void onSuggestionClicked(QListWidgetItem *item);
    void visualizeGraph(const Graph& graph);


    void on_actionQUIT_triggered();

    void on_actionExplored_Files_triggered();

    void on_actionUnexplored_Files_triggered();



    void on_visualizeButton_clicked();

    void on_actionVisulaize_Graph_triggered();

    void on_actionShow_Explored_Files_triggered();

    void on_actionShow_Unexplored_Files_triggered();

    void on_actionAsk_Graph_Question_triggered();

    void on_actionDo_Explore_Remaining_triggered();

private:
    Ui::MainWindow *ui;
    unordered_map<string, bool> is_explored;
    vector<int> file_hist;    // files histroy
    result *ptrresult;
  //  Graph_visualize *ptrGraphVis;
    Graph graph;
    TST tst;
    // vector<string,  vector<pair<int, int>>>  cache;

};

#endif // MAINWINDOW_H
