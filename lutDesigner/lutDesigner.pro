#-------------------------------------------------
#
# Project created by QtCreator 2016-06-29T18:12:38
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = lutDesigner
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp\
    Lut.cpp \
    lutTrain.cpp \
    lutRepScene.cpp \
    pictureview.cpp \
    pictureThreadWorker.cpp \
    graphs.cpp \
    waveform.cpp \
    traincoordinate.cpp \
    selectionlist.cpp \
    newlutdialog.cpp \
    persistentstorage.cpp \
    cdldialog.cpp \
    Png.cpp \
    pixel.cpp \
    Jpeg.cpp

HEADERS  += mainwindow.h\
    Lut.h \
    globals.h \
    TemplateRaster.h \
    lutTrain.h \
    lutRepScene.h \
    pictureview.h \
    pictureThreadWorker.h \
    graphs.h \
    waveform.h \
    traincoordinate.h \
    selectionlist.h \
    newlutdialog.h \
    persistentstorage.h \
    cdldialog.h \
    Png.h \
    pixel.h \
    Jpeg.h

FORMS    += mainwindow.ui \
    newlutdialog.ui \
    cdldialog.ui

win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../../../../../../usr/lib/x86_64-linux-gnu/release/
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../../../../../../usr/lib/x86_64-linux-gnu/debug/
else:unix: LIBS += -L$$PWD/../../../../../../usr/lib/x86_64-linux-gnu/

INCLUDEPATH += $$PWD/../../../../../../usr/lib/x86_64-linux-gnu
DEPENDPATH += $$PWD/../../../../../../usr/lib/x86_64-linux-gnu

unix:!macx: LIBS += -lpng12

unix:!macx: LIBS += -ljpeg
