QT += core gui widgets opengl openglwidgets

LIBS += -lassimp

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    myglwidget.cpp

HEADERS += \
    mainwindow.h \
    myglwidget.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    models/21.glb \
    models/21.gltf \
    models/27.glb \
    models/MachinegunTurret.obj \
    models/SON.gltf \
    models/SON1.gltf \
    models/SON2.gltf \
    models/SON3.gltf \
    models/SON4.gltf \
    models/SON5.gltf \
    models/SON6.gltf \
    models/Turret.obj \
    models/barrel.obj \
    models/full.obj \
    models/namlu.obj \
    models/ooo.obj \
    models/platform.obj \
    models/renkli.glb \
    models/son.obj \
    models/turret.obj \
    models/untitled.glb
