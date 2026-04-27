#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "myglwidget.h"

#include <QGridLayout>
#include <QDir>
#include <QCoreApplication>
#include <QDebug>
#include <QFileInfo>
#include <QFrame>
#include <QList>
#include <QColor>
#include <QGraphicsDropShadowEffect>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , glWidget(nullptr)
{

    ui->setupUi(this);
    this->showFullScreen();
    // //ANA LAYOUT TEMİZ DÜZEN
    //             Sol: Kamera + Log
    //                       Sağ: 3D Model + IMU GPS
    //     ========================================================= */

          /* Kamera label kesin 1200x800 */
          ui->cameraLabel->setFixedSize(1200, 800);
    /* Kamera görüntü alanı kesin 1200x800 */
          ui->cameraLabel->setFixedSize(1200, 800);
          ui->cameraLabel->setAlignment(Qt::AlignCenter);
          ui->cameraLabel->setAttribute(Qt::WA_TranslucentBackground);
          ui->cameraLabel->setStyleSheet("background: transparent;");
          ui->cameraLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

          ui->cameraFrame->setFixedSize(1240, 870);
          ui->cameraFrame->setAttribute(Qt::WA_TranslucentBackground);
          ui->cameraFrame->setStyleSheet("background: transparent;");
          ui->cameraFrame->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    /*
 * Log frame:
 * Kamera altında kalacak.
 * Çok yüksek vermiyoruz ki ekran taşmasın.
 */
          ui->logFrame->setFixedWidth(1240);
          ui->logFrame->setMinimumHeight(110);
          ui->logFrame->setMaximumHeight(150);
          ui->logFrame->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    /*
 * Sağ üst 3D model:
 * Kalan sağ genişliği alır.
 */
    ui->glFrame->setMinimumSize(420, 420);
    ui->glFrame->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    /*
 * Sağ alt IMU GPS:
 * Kalan sağ alanı alır.
 */
    ui->dataFrame->setMinimumSize(420, 300);
    ui->dataFrame->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);


    /* Eğer centralwidget üzerinde eski layout varsa temizle */
    QLayout *oldLayout = ui->centralwidget->layout();
    if (oldLayout) {
        QLayoutItem *item;
        while ((item = oldLayout->takeAt(0)) != nullptr) {
            delete item;
        }
        delete oldLayout;
    }


    /* Sol kolon: Kamera üstte, Log altta */
    /* Sol kolon: Kamera üstte, Log altta */
    QVBoxLayout *leftColumnLayout = new QVBoxLayout;
    leftColumnLayout->setContentsMargins(0, 0, 0, 0);
    leftColumnLayout->setSpacing(12);
    leftColumnLayout->addWidget(ui->cameraFrame, 0, Qt::AlignTop);
    leftColumnLayout->addWidget(ui->logFrame, 0, Qt::AlignTop);
    leftColumnLayout->addStretch(1);

    /* Sağ kolon: Model üstte, IMU GPS altta */
    QVBoxLayout *rightColumnLayout = new QVBoxLayout;
    rightColumnLayout->setContentsMargins(0, 0, 0, 0);
    rightColumnLayout->setSpacing(12);
    rightColumnLayout->addWidget(ui->glFrame, 2);
    rightColumnLayout->addWidget(ui->dataFrame, 2);

    /* Ana yatay layout */
    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(12);

    /*
 * Sol kolon sabit 1240 px.
 * Sağ kolon kalan genişliği alır.
 */
    mainLayout->addLayout(leftColumnLayout, 0);
    mainLayout->addLayout(rightColumnLayout, 1);

    ui->centralwidget->setLayout(mainLayout);

    QFont titleFont("Segoe UI", 16, QFont::Bold);
    ui->cameraTitleLabel->setFont(titleFont);
    ui->glTitleLabel->setFont(titleFont);
    ui->logTitleLabel->setFont(titleFont);
    ui->dataTitleLabel->setFont(titleFont);



    this->setStyleSheet(R"(

/* =========================
   GENEL ARKA PLAN
   ========================= */
QMainWindow,
QWidget#centralwidget {
    background-color: #3F4644;
    color: #F4F6F5;
    font-family: "Segoe UI";
}

/* =========================
   ANA FRAME'LER
   ========================= */
QFrame#cameraFrame,
QFrame#glFrame,
QFrame#logFrame,
QFrame#dataFrame {
    background-color: #565E5C;
    border: 1px solid rgba(224, 122, 47, 110);
    border-radius: 16px;
}

/* =========================
   HEADER FRAME'LER
   ========================= */
QFrame#cameraHeaderFrame,
QFrame#glHeaderFrame,
QFrame#logHeaderFrame,
QFrame#dataHeaderFrame {
    background-color: transparent;
    border: none;
    border-bottom: 1px solid rgba(224, 122, 47, 90);
}

/* =========================
   TÜM İÇ ALANLAR
   Daha açık gri
   ========================= */
QFrame#cameraContentFrame,
QFrame#dataContentFrame,
QWidget#modelWidget,
QTextEdit#logTextEdit,
QFrame#imuFrame,
QFrame#gpsFrame,
QFrame#colorFrame,
QFrame#glPlaceholder,
QLabel#glPlaceholder {
    background-color: #8A918F;
    border: 1px solid rgba(255, 255, 255, 30);
    border-radius: 12px;
}

/* =========================
   CAMERA LABEL
   Transparan
   ========================= */
QLabel#cameraLabel {
    background-color: transparent;
    color: #F4F6F5;
    border: none;
    qproperty-alignment: AlignCenter;
    font-size: 16px;
}

/* =========================
   OPENGL / MODEL ALANI
   ========================= */
QOpenGLWidget,
MyGLWidget {
    background-color: #485156;
    border: none;
}

/* =========================
   LOG
   ========================= */
QTextEdit#logTextEdit {
    color: #F4F6F5;
    padding: 10px;
    font-size: 14px;
}

/* =========================
   HOVER
   ========================= */
QFrame#imuFrame:hover,
QFrame#gpsFrame:hover,
QFrame#colorFrame:hover {
    background-color: #939A98;
    border: 1px solid rgba(224, 122, 47, 95);
}

/* =========================
   LABEL
   ========================= */
QLabel {
    color: #F1F4F3;
    background-color: transparent;
}

/* =========================
   BAŞLIKLAR
   ========================= */
QLabel#cameraTitleLabel,
QLabel#glTitleLabel,
QLabel#logTitleLabel,
QLabel#dataTitleLabel {
    color: #FFFFFF;
    font-size: 22px;
    font-weight: 700;
    letter-spacing: 2px;
    background-color: transparent;
    border-left: 3px solid #E07A2F;
    padding-left: 12px;
}

/* =========================
   BUTON
   ========================= */
QPushButton {
    background-color: #66706D;
    color: #FFFFFF;
    border: 1px solid rgba(224, 122, 47, 110);
    border-radius: 10px;
    padding: 8px 14px;
    font-size: 14px;
}

QPushButton:hover {
    background-color: #7D8683;
    border: 1px solid rgba(224, 122, 47, 160);
}

QPushButton:pressed {
    background-color: #555D5B;
}

/* =========================
   SCROLLBAR
   ========================= */
QScrollBar:vertical {
    background: #4A514F;
    width: 10px;
    border-radius: 5px;
}

QScrollBar::handle:vertical {
    background: #8A918F;
    border-radius: 5px;
}

QScrollBar::handle:vertical:hover {
    background: #9AA29F;
}

QScrollBar::add-line:vertical,
QScrollBar::sub-line:vertical {
    height: 0px;
}

QLabel#sectionTitleLabel {
    color: #FFFFFF;
    font-size: 15px;
    font-weight: 800;
    letter-spacing: 1px;
    padding-left: 4px;
    padding-bottom: 8px;
    border-bottom: 1px solid rgba(255, 122, 26, 150);
    background-color: transparent;
}

QFrame#imuFrame QLabel,
QFrame#gpsFrame QLabel {
    color: #F4F6F5;
    font-size: 18px;
    background-color: transparent;
}

QFrame#imuFrame QLabel:last-child,
QFrame#gpsFrame QLabel:last-child {
    color: #FFFFFF;
    font-weight: 600;
}

QLabel#dataNameLabel {
    color: #F0F4F2;
    font-size: 16px;
    font-weight: 500;
    background-color: transparent;
}

QLabel#dataValueLabel {
    color: #FFFFFF;
    font-size: 16px;
    font-weight: 700;
    background-color: transparent;
    qproperty-alignment: AlignRight;
}
QFrame#imuFrame,
QFrame#gpsFrame {
    background-color: rgba(245, 248, 246, 28);
    border: 1px solid rgba(255, 255, 255, 55);
    border-radius: 10px;
}
)");


    glWidget = ui->modelWidget;
    glWidget->setFocusPolicy(Qt::StrongFocus);

    QString basePath = QCoreApplication::applicationDirPath();
    QString projectPath = QDir(basePath).absoluteFilePath("../../");
    QString modelPath = QDir(projectPath).absoluteFilePath("models");
    QString turretPath = QDir(modelPath).absoluteFilePath("bebek.gltf");

    qDebug() << "turretPath =" << turretPath;
    qDebug() << "var mı =" << QFileInfo::exists(turretPath);

    if (!glWidget->loadModel(turretPath))
    {
        qDebug() << "Model yüklenemedi.";
    }



    // this->showMaximized();
    glWidget->activateWindow();
    glWidget->setFocus();

    QTimer::singleShot(0, this, [this]() {
        this->showMaximized();
    });


}
void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        this->showNormal();
        return;
    }

    if (event->key() == Qt::Key_F11) {
        if (this->isFullScreen())
            this->showNormal();
        else
            this->showFullScreen();

        return;
    }

    QMainWindow::keyPressEvent(event);
}

MainWindow::~MainWindow()
{
    delete ui;
}
