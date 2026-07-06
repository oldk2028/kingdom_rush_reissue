#include "Scene/SceneManager.h"

#include <QApplication>
#include <QFrame>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QPainter>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QGraphicsScene scene;
    scene.setItemIndexMethod(QGraphicsScene::NoIndex);
    scene.setSceneRect(0, 0, 1200, 1001);

    QGraphicsView view(&scene);
    view.setWindowTitle("kingdon_rush");

    view.setRenderHint(QPainter::Antialiasing, false);
    view.setRenderHint(QPainter::SmoothPixmapTransform, false);
    view.setViewportUpdateMode(QGraphicsView::MinimalViewportUpdate);
    view.setOptimizationFlag(QGraphicsView::DontSavePainterState, true);
    view.setOptimizationFlag(QGraphicsView::DontAdjustForAntialiasing, true);
    view.setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view.setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view.setFrameStyle(QFrame::NoFrame);
    view.setAlignment(Qt::AlignLeft | Qt::AlignTop);
    view.setFixedSize(1200, 1001);

    SceneManager sceneManager(&scene, &view);
    sceneManager.showWelcome();

    view.show();

    return app.exec();
}
