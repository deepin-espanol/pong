#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <DMainWindow>

class PongWidget;
class QLabel;

DWIDGET_USE_NAMESPACE

class MainWindow : public DMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    // Si una tecla llega a la ventana (el foco quedo en otro sitio), se pasa
    // al campo de juego; al volver a la ventana el foco vuelve al campo.
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void changeEvent(QEvent *event) override;

private:
    PongWidget *m_pongWidget;
    QLabel *m_scoreLabel;
};

#endif // MAINWINDOW_H
