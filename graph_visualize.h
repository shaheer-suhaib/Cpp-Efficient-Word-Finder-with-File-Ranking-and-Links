#ifndef GRAPH_VISUALIZE_H
#define GRAPH_VISUALIZE_H

#include <QDialog>
#include "Graph.h"

namespace Ui {
class Graph_visualize; // Forward declaration
}

class MainWindow;

class Graph_visualize : public QDialog
{
    Q_OBJECT

public:
    explicit Graph_visualize(QWidget *parent = nullptr, MainWindow *homeWindow = nullptr);
    ~Graph_visualize();

private slots:
    void on_pushButton_clicked();

private:
    Ui::Graph_visualize *ui;
    MainWindow *homeWindow; // Pointer to hold the reference to MainWindow
    Graph *g;               // Ensure this is initialized properly
};

#endif // GRAPH_VISUALIZE_H
