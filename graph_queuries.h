#ifndef GRAPH_QUEURIES_H
#define GRAPH_QUEURIES_H
#include "graph.h"

#include <QDialog>

namespace Ui {
class Graph_queuries;
}

class Graph_queuries : public QDialog
{
    Q_OBJECT

public:
    explicit Graph_queuries(QWidget *parent = nullptr,Graph *g=nullptr);
    ~Graph_queuries();

private slots:
    void on_pushButton_clicked();

    void on_comboBox_currentTextChanged(const QString &arg1);

private:
    Ui::Graph_queuries *ui;
    Graph *g;
};

#endif // GRAPH_QUEURIES_H
