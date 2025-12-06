#ifndef GRAPH_VIEW_H
#define GRAPH_VIEW_H

#include <QDialog>
#include <QGraphicsScene>
#include "Graph.h"

namespace Ui {
class Graph_view;
}

class Graph_view : public QDialog
{
    Q_OBJECT

public:
    explicit Graph_view(QWidget *parent = nullptr, Graph *g=nullptr );
    ~Graph_view();


private:
    Ui::Graph_view *ui;
    void drawTree(QGraphicsScene* scene, const Graph& graph, const std::string& node, QPointF position, double xOffset, double levelHeight, std::unordered_map<std::string, QPointF>& positions);
     Graph *g;
};

#endif // GRAPH_VIEW_H
