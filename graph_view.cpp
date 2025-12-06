#include "graph_view.h"
#include "ui_graph_view.h"
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <unordered_map>
#include <string>
using namespace std;
#include <cmath>

Graph_view::Graph_view(QWidget *parent, Graph *g)
    : QDialog(parent), ui(new Ui::Graph_view), g(g)
{
    ui->setupUi(this);

     int NODE_RADIUS = 10; // Change this to adjust node size
     int SCENE_WIDTH = 1000; // Change this to adjust the overall view width
     int SCENE_HEIGHT = 1000; // Change this to adjust the overall view height

    QGraphicsScene* scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, SCENE_WIDTH, SCENE_HEIGHT);

    std::unordered_map<std::string, QPointF> positions;

    auto placeNodesInCircle = [&](const std::unordered_map<std::string, list<string>>& adjList) {
        int n = adjList.size();
        int radius = std::min(SCENE_WIDTH, SCENE_HEIGHT) / 3; // Reduce radius for better fit
        double angleIncrement = 2 * M_PI / n;
        int i = 0;

        for (const auto& pair : adjList) {
            double angle = i * angleIncrement;
            int x = SCENE_WIDTH / 2 + radius * cos(angle);
            int y = SCENE_HEIGHT / 2 + radius * sin(angle);
            positions[pair.first] = QPointF(x, y);
            i++;
        }
    };

    placeNodesInCircle(g->getAdjList());

    // Draw nodes
    for (const auto& pair : positions) {
        QGraphicsEllipseItem* node = scene->addEllipse(pair.second.x() - NODE_RADIUS, pair.second.y() - NODE_RADIUS,
                                                       2 * NODE_RADIUS, 2 * NODE_RADIUS, QPen(), QBrush(Qt::blue));
        QGraphicsTextItem* label = scene->addText(QString::fromStdString(pair.first));
        label->setPos(pair.second.x() - NODE_RADIUS / 2, pair.second.y() - NODE_RADIUS / 2);
    }

    // Draw edges
    QPen edgePen(Qt::black);
    edgePen.setWidth(1); // Change this to adjust edge thickness
    for (const auto& pair : g->getAdjList()) {
        for (const auto& neighbor : pair.second) {
            scene->addLine(QLineF(positions[pair.first], positions[neighbor]), edgePen);
        }
    }

    ui->graphicsView->setScene(scene);



}

Graph_view::~Graph_view()
{
    delete ui;
}

