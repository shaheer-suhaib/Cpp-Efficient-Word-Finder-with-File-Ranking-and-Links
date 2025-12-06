#include "graph_visualize.h"
#include <QGraphicsEllipseItem>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include "mainwindow.h"
#include "ui_graph_visualize.h" // Include the generated UI header
#include <cmath>
#include <unordered_map>

Graph_visualize::Graph_visualize(QWidget *parent, MainWindow *homeWindow)
    : QDialog(parent)
    , ui(new Ui::Graph_visualize)
    , homeWindow(homeWindow)
    , g(new Graph()) // Initialize g
{
    ui->setupUi(this);
    const int NODE_RADIUS = 10;
    const int SCENE_WIDTH = 1000;
    const int SCENE_HEIGHT = 1000;

    QGraphicsScene *scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, SCENE_WIDTH, SCENE_HEIGHT);

    std::unordered_map<std::string, QPointF> positions;

    auto placeNodesInCircle =
        [&](const std::unordered_map<std::string, std::list<std::string>> &adjList) {
            int n = adjList.size();
            int radius = std::min(SCENE_WIDTH, SCENE_HEIGHT) / 3;
            double angleIncrement = 2 * M_PI / n;
            int i = 0;

            for (const auto &pair : adjList) {
                double angle = i * angleIncrement;
                int x = SCENE_WIDTH / 2 + radius * cos(angle);
                int y = SCENE_HEIGHT / 2 + radius * sin(angle);
                positions[pair.first] = QPointF(x, y);
                i++;
            }
        };

    placeNodesInCircle(g->getAdjList());

    for (const auto &pair : positions) {
        QGraphicsEllipseItem *node = scene->addEllipse(pair.second.x() - NODE_RADIUS,
                                                       pair.second.y() - NODE_RADIUS,
                                                       2 * NODE_RADIUS,
                                                       2 * NODE_RADIUS,
                                                       QPen(),
                                                       QBrush(Qt::blue));
        QGraphicsTextItem *label = scene->addText(QString::fromStdString(pair.first));
        label->setPos(pair.second.x() - NODE_RADIUS / 2, pair.second.y() - NODE_RADIUS / 2);
    }

    QPen edgePen(Qt::black);
    edgePen.setWidth(1);
    for (const auto &pair : g->getAdjList()) {
        for (const auto &neighbor : pair.second) {
            scene->addLine(QLineF(positions[pair.first], positions[neighbor]), edgePen);
        }
    }

    ui->graphicsView->setScene(scene);
}

Graph_visualize::~Graph_visualize()
{
    delete ui;
    delete g; // Properly delete the graph object
}
