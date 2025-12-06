#include "graph_queuries.h"
#include "qgraphicsitem.h"
#include "ui_graph_queuries.h"


Graph_queuries::Graph_queuries(QWidget *parent,Graph *g)
    : QDialog(parent)
    , ui(new Ui::Graph_queuries),g(g)
{
    ui->setupUi(this);
    ui->label_2->setVisible(false);
    ui->graphicsView->setVisible(false);
    ui->label_5->setVisible(false);
    ui->formLayoutWidget->setVisible(false);


}
void Graph_queuries::on_pushButton_clicked()
{
      int selected = ui->comboBox->currentIndex();
    std::string start = ui->lineEdit->text().toStdString();
    std::string end = ui->lineEdit_2->text().toStdString();
    switch (selected) {

    case 1:


        if(g->is_edge(start, end)){

               ui->label_2->setVisible(true);
        }else{


         ui->label_5->setVisible(true);
        }
        break;
    case 2:

        // here calculate short path and the simplly after that show on graphisview

        std::vector<std::string> path = g->shortestPath(start, end);

        if (!path.empty()) {
            ui->label_2->setVisible(true);
            ui->graphicsView->setVisible(true);

            const int NODE_RADIUS = 10;
            const int SCENE_WIDTH = 800;
            const int SCENE_HEIGHT = 800;

            QGraphicsScene* scene = new QGraphicsScene(this);
            scene->setSceneRect(0, 0, SCENE_WIDTH, SCENE_HEIGHT);

            std::unordered_map<std::string, QPointF> positions;

            auto placeNodesInCircle = [&](const std::vector<std::string>& nodes) {
                int n = nodes.size();
                int radius = std::min(SCENE_WIDTH, SCENE_HEIGHT) / 3;
                double angleIncrement = 2 * M_PI / n;
                int i = 0;

                for (const auto& node : nodes) {
                    double angle = i * angleIncrement;
                    int x = SCENE_WIDTH / 2 + radius * cos(angle);
                    int y = SCENE_HEIGHT / 2 + radius * sin(angle);
                    positions[node] = QPointF(x, y);
                    i++;
                }
            };

            placeNodesInCircle(path);

            for (const auto& node : path) {
                QGraphicsEllipseItem* nodeItem = scene->addEllipse(positions[node].x() - NODE_RADIUS, positions[node].y() - NODE_RADIUS,
                                                                   2 * NODE_RADIUS, 2 * NODE_RADIUS, QPen(), QBrush(Qt::blue));
                QGraphicsTextItem* label = scene->addText(QString::fromStdString(node));
                label->setPos(positions[node].x() - NODE_RADIUS / 2, positions[node].y() - NODE_RADIUS / 2);
            }

            QPen edgePen(Qt::black);
            edgePen.setWidth(1);
            for (size_t i = 1; i < path.size(); ++i) {
                scene->addLine(QLineF(positions[path[i-1]], positions[path[i]]), edgePen);
            }

            ui->graphicsView->setScene(scene);
        } else {
            ui->label_5->setVisible(true);
        }

        break;

    }
}

void Graph_queuries::on_comboBox_currentTextChanged(const QString &arg1)
{
    ui->formLayoutWidget->setVisible(true);
    // ui->label_2->setVisible(false);
    // ui->graphicsView->setVisible(false);
    // ui->label_5->setVisible(false);
    // ui->formLayoutWidget->setVisible(false);


}

Graph_queuries::~Graph_queuries()
{
    delete ui;
}




