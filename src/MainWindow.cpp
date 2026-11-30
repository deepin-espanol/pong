#include "MainWindow.h"
#include "PongWidget.h"
#include <DTitlebar>
#include <QAction>
#include <QApplication>
#include <QFont>
#include <QKeyEvent>
#include <QTimer>
#include <QLabel>
#include <QMenu>
#include <QSettings>
#include <QVBoxLayout>

DWIDGET_USE_NAMESPACE

MainWindow::MainWindow(QWidget *parent)
    : DMainWindow(parent)
{
    setWindowTitle("Pong");

    QMenu *menu = new QMenu(this);
    QAction *newGameAction = menu->addAction(tr("Nuevo juego"));
    newGameAction->setShortcut(QKeySequence("Ctrl+N"));
    QAction *cpuAction = menu->addAction(tr("1 jugador (contra la CPU)"));
    cpuAction->setCheckable(true);
    // La tecla P la gestiona el propio campo de juego
    QAction *pauseAction = menu->addAction(tr("Pausa (P)"));
    menu->addSeparator();
    QAction *quitAction = menu->addAction(tr("Salir"));
    quitAction->setShortcut(QKeySequence("Ctrl+Q"));
    titlebar()->setMenu(menu);
    // Los atajos del menu de la barra de titulo solo funcionan con el menu
    // abierto; anadirlas tambien a la ventana los activa siempre.
    addAction(newGameAction);
    addAction(quitAction);

    auto *centralWidget = new QWidget(this);
    auto *layout = new QVBoxLayout(centralWidget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    m_scoreLabel = new QLabel("0 : 0", this);
    m_scoreLabel->setAlignment(Qt::AlignCenter);
    QFont scoreFont = m_scoreLabel->font();
    scoreFont.setPointSize(14);
    scoreFont.setBold(true);
    m_scoreLabel->setFont(scoreFont);
    m_scoreLabel->setFixedHeight(40);

    m_pongWidget = new PongWidget(this, m_scoreLabel);

    layout->addWidget(m_scoreLabel);
    layout->addWidget(m_pongWidget, 1);

    setCentralWidget(centralWidget);

    // El tamano de la ventana incluye la barra de titulo de DTK
    setFixedSize(m_pongWidget->width(),
                 m_scoreLabel->height() + m_pongWidget->height() + titlebar()->sizeHint().height());

    const bool vsCpu = QSettings().value("vsCpu", false).toBool();
    cpuAction->setChecked(vsCpu);
    m_pongWidget->setVsCpu(vsCpu);

    // Sin esto el teclado no responde hasta hacer clic en el campo
    m_pongWidget->setFocus();

    connect(newGameAction, &QAction::triggered, m_pongWidget, &PongWidget::resetGame);
    connect(cpuAction, &QAction::toggled, this, [this](bool on) {
        QSettings().setValue("vsCpu", on);
        m_pongWidget->setVsCpu(on);
    });
    connect(pauseAction, &QAction::triggered, m_pongWidget, &PongWidget::togglePause);
    connect(quitAction, &QAction::triggered, this, &QWidget::close);

    // Al usar el menu de la barra de titulo (por ejemplo para activar el modo
    // contra la CPU) el foco se quedaba en el boton del menu y el teclado
    // dejaba de mover la pala. Al cerrarse el menu, el foco vuelve al campo.
    // Los botones de la barra de titulo no necesitan el teclado: asi nunca
    // le quitan el foco al campo (las flechas movian el foco entre botones).
    QTimer::singleShot(0, this, [this]() {
        for (QWidget *b : titlebar()->findChildren<QWidget *>())
            b->setFocusPolicy(Qt::NoFocus);
        m_pongWidget->setFocus(Qt::OtherFocusReason);
    });
    connect(menu, &QMenu::aboutToHide, this, [this]() {
        QTimer::singleShot(0, m_pongWidget, [this]() { m_pongWidget->setFocus(Qt::OtherFocusReason); });
    });
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (QApplication::focusWidget() != m_pongWidget) {
        m_pongWidget->setFocus(Qt::OtherFocusReason);
        QApplication::sendEvent(m_pongWidget, event);
        return;
    }
    DMainWindow::keyPressEvent(event);
}

void MainWindow::keyReleaseEvent(QKeyEvent *event)
{
    if (QApplication::focusWidget() != m_pongWidget) {
        QApplication::sendEvent(m_pongWidget, event);
        return;
    }
    DMainWindow::keyReleaseEvent(event);
}

void MainWindow::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::ActivationChange && isActiveWindow())
        m_pongWidget->setFocus(Qt::ActiveWindowFocusReason);
    DMainWindow::changeEvent(event);
}
