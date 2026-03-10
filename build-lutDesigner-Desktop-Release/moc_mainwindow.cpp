/****************************************************************************
** Meta object code from reading C++ file 'mainwindow.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.5.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../lutDesigner/mainwindow.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QVector>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mainwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.5.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
struct qt_meta_stringdata_MainWindow_t {
    QByteArrayData data[56];
    char stringdata0[987];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MainWindow_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MainWindow_t qt_meta_stringdata_MainWindow = {
    {
QT_MOC_LITERAL(0, 0, 10), // "MainWindow"
QT_MOC_LITERAL(1, 11, 18), // "newGraphSizeSignal"
QT_MOC_LITERAL(2, 30, 0), // ""
QT_MOC_LITERAL(3, 31, 5), // "width"
QT_MOC_LITERAL(4, 37, 6), // "height"
QT_MOC_LITERAL(5, 44, 21), // "newWaveformSizeSignal"
QT_MOC_LITERAL(6, 66, 21), // "setLutPositionSpinBox"
QT_MOC_LITERAL(7, 88, 26), // "setCarriagePositionSpinBox"
QT_MOC_LITERAL(8, 115, 19), // "applyLutTrainSignal"
QT_MOC_LITERAL(9, 135, 22), // "lutChangedFromPosition"
QT_MOC_LITERAL(10, 158, 12), // "QVector<int>"
QT_MOC_LITERAL(11, 171, 9), // "carriages"
QT_MOC_LITERAL(12, 181, 17), // "nextPictureSignal"
QT_MOC_LITERAL(13, 199, 17), // "prevPictureSignal"
QT_MOC_LITERAL(14, 217, 25), // "executeCheckeredSelection"
QT_MOC_LITERAL(15, 243, 15), // "handleLoadImage"
QT_MOC_LITERAL(16, 259, 10), // "handleExit"
QT_MOC_LITERAL(17, 270, 14), // "handleSaveCube"
QT_MOC_LITERAL(18, 285, 13), // "handleSaveACV"
QT_MOC_LITERAL(19, 299, 17), // "handleNewLutTrain"
QT_MOC_LITERAL(20, 317, 18), // "handleLoadLutTrain"
QT_MOC_LITERAL(21, 336, 18), // "handleSaveLutTrain"
QT_MOC_LITERAL(22, 355, 20), // "handleSaveAsLutTrain"
QT_MOC_LITERAL(23, 376, 15), // "handleCDLdialog"
QT_MOC_LITERAL(24, 392, 18), // "handlePrevLutLayer"
QT_MOC_LITERAL(25, 411, 18), // "handleNextLutLayer"
QT_MOC_LITERAL(26, 430, 22), // "carriageSpinBoxChanged"
QT_MOC_LITERAL(27, 453, 8), // "newValue"
QT_MOC_LITERAL(28, 462, 17), // "lutSpinBoxChanged"
QT_MOC_LITERAL(29, 480, 25), // "handleLutDepthSliderMoved"
QT_MOC_LITERAL(30, 506, 16), // "handleInkPressed"
QT_MOC_LITERAL(31, 523, 12), // "setInkColour"
QT_MOC_LITERAL(32, 536, 3), // "red"
QT_MOC_LITERAL(33, 540, 5), // "green"
QT_MOC_LITERAL(34, 546, 4), // "blue"
QT_MOC_LITERAL(35, 551, 18), // "handleShovePressed"
QT_MOC_LITERAL(36, 570, 23), // "handleSaturationPressed"
QT_MOC_LITERAL(37, 594, 23), // "handleBrightnessPressed"
QT_MOC_LITERAL(38, 618, 19), // "handleColourPressed"
QT_MOC_LITERAL(39, 638, 23), // "handlePushMiddlePressed"
QT_MOC_LITERAL(40, 662, 16), // "handleRedWarning"
QT_MOC_LITERAL(41, 679, 18), // "handleGreenWarning"
QT_MOC_LITERAL(42, 698, 17), // "handleBlueWarning"
QT_MOC_LITERAL(43, 716, 22), // "paintLutRepresentation"
QT_MOC_LITERAL(44, 739, 16), // "handleShowPreLut"
QT_MOC_LITERAL(45, 756, 16), // "handleLoadPreLut"
QT_MOC_LITERAL(46, 773, 17), // "handleShowPostLut"
QT_MOC_LITERAL(47, 791, 17), // "handleLoadPostLut"
QT_MOC_LITERAL(48, 809, 27), // "handleIncludePreLutInExport"
QT_MOC_LITERAL(49, 837, 34), // "handleDontPaintOnLutControlCh..."
QT_MOC_LITERAL(50, 872, 32), // "handleDoPaintOnLutControlChanges"
QT_MOC_LITERAL(51, 905, 18), // "handleSwapCarriage"
QT_MOC_LITERAL(52, 924, 13), // "handleSwapLut"
QT_MOC_LITERAL(53, 938, 24), // "handleCheckeredSelection"
QT_MOC_LITERAL(54, 963, 10), // "closeEvent"
QT_MOC_LITERAL(55, 974, 12) // "QCloseEvent*"

    },
    "MainWindow\0newGraphSizeSignal\0\0width\0"
    "height\0newWaveformSizeSignal\0"
    "setLutPositionSpinBox\0setCarriagePositionSpinBox\0"
    "applyLutTrainSignal\0lutChangedFromPosition\0"
    "QVector<int>\0carriages\0nextPictureSignal\0"
    "prevPictureSignal\0executeCheckeredSelection\0"
    "handleLoadImage\0handleExit\0handleSaveCube\0"
    "handleSaveACV\0handleNewLutTrain\0"
    "handleLoadLutTrain\0handleSaveLutTrain\0"
    "handleSaveAsLutTrain\0handleCDLdialog\0"
    "handlePrevLutLayer\0handleNextLutLayer\0"
    "carriageSpinBoxChanged\0newValue\0"
    "lutSpinBoxChanged\0handleLutDepthSliderMoved\0"
    "handleInkPressed\0setInkColour\0red\0"
    "green\0blue\0handleShovePressed\0"
    "handleSaturationPressed\0handleBrightnessPressed\0"
    "handleColourPressed\0handlePushMiddlePressed\0"
    "handleRedWarning\0handleGreenWarning\0"
    "handleBlueWarning\0paintLutRepresentation\0"
    "handleShowPreLut\0handleLoadPreLut\0"
    "handleShowPostLut\0handleLoadPostLut\0"
    "handleIncludePreLutInExport\0"
    "handleDontPaintOnLutControlChanges\0"
    "handleDoPaintOnLutControlChanges\0"
    "handleSwapCarriage\0handleSwapLut\0"
    "handleCheckeredSelection\0closeEvent\0"
    "QCloseEvent*"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MainWindow[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      45,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       9,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    2,  239,    2, 0x06 /* Public */,
       5,    2,  244,    2, 0x06 /* Public */,
       6,    1,  249,    2, 0x06 /* Public */,
       7,    1,  252,    2, 0x06 /* Public */,
       8,    0,  255,    2, 0x06 /* Public */,
       9,    1,  256,    2, 0x06 /* Public */,
      12,    0,  259,    2, 0x06 /* Public */,
      13,    0,  260,    2, 0x06 /* Public */,
      14,    1,  261,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      15,    0,  264,    2, 0x08 /* Private */,
      16,    0,  265,    2, 0x08 /* Private */,
      17,    0,  266,    2, 0x08 /* Private */,
      18,    0,  267,    2, 0x08 /* Private */,
      19,    0,  268,    2, 0x08 /* Private */,
      20,    0,  269,    2, 0x08 /* Private */,
      21,    0,  270,    2, 0x08 /* Private */,
      22,    0,  271,    2, 0x08 /* Private */,
      23,    0,  272,    2, 0x08 /* Private */,
      24,    0,  273,    2, 0x08 /* Private */,
      25,    0,  274,    2, 0x08 /* Private */,
      26,    1,  275,    2, 0x08 /* Private */,
      28,    1,  278,    2, 0x08 /* Private */,
      29,    1,  281,    2, 0x08 /* Private */,
      30,    0,  284,    2, 0x08 /* Private */,
      31,    3,  285,    2, 0x08 /* Private */,
      35,    1,  292,    2, 0x08 /* Private */,
      36,    1,  295,    2, 0x08 /* Private */,
      37,    1,  298,    2, 0x08 /* Private */,
      38,    1,  301,    2, 0x08 /* Private */,
      39,    1,  304,    2, 0x08 /* Private */,
      40,    1,  307,    2, 0x08 /* Private */,
      41,    1,  310,    2, 0x08 /* Private */,
      42,    1,  313,    2, 0x08 /* Private */,
      43,    0,  316,    2, 0x08 /* Private */,
      44,    1,  317,    2, 0x08 /* Private */,
      45,    0,  320,    2, 0x08 /* Private */,
      46,    1,  321,    2, 0x08 /* Private */,
      47,    0,  324,    2, 0x08 /* Private */,
      48,    1,  325,    2, 0x08 /* Private */,
      49,    0,  328,    2, 0x08 /* Private */,
      50,    0,  329,    2, 0x08 /* Private */,
      51,    0,  330,    2, 0x08 /* Private */,
      52,    0,  331,    2, 0x08 /* Private */,
      53,    0,  332,    2, 0x08 /* Private */,
      54,    1,  333,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int, QMetaType::Int,    3,    4,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,    3,    4,
    QMetaType::Void, QMetaType::Int,    2,
    QMetaType::Void, QMetaType::Int,    2,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 10,   11,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    2,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   27,
    QMetaType::Void, QMetaType::Int,   27,
    QMetaType::Void, QMetaType::Int,   27,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Double, QMetaType::Double, QMetaType::Double,   32,   33,   34,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 55,   54,

       0        // eod
};

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        MainWindow *_t = static_cast<MainWindow *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->newGraphSizeSignal((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 1: _t->newWaveformSizeSignal((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 2: _t->setLutPositionSpinBox((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->setCarriagePositionSpinBox((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 4: _t->applyLutTrainSignal(); break;
        case 5: _t->lutChangedFromPosition((*reinterpret_cast< QVector<int>(*)>(_a[1]))); break;
        case 6: _t->nextPictureSignal(); break;
        case 7: _t->prevPictureSignal(); break;
        case 8: _t->executeCheckeredSelection((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 9: _t->handleLoadImage(); break;
        case 10: _t->handleExit(); break;
        case 11: _t->handleSaveCube(); break;
        case 12: _t->handleSaveACV(); break;
        case 13: _t->handleNewLutTrain(); break;
        case 14: _t->handleLoadLutTrain(); break;
        case 15: _t->handleSaveLutTrain(); break;
        case 16: _t->handleSaveAsLutTrain(); break;
        case 17: _t->handleCDLdialog(); break;
        case 18: _t->handlePrevLutLayer(); break;
        case 19: _t->handleNextLutLayer(); break;
        case 20: _t->carriageSpinBoxChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 21: _t->lutSpinBoxChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 22: _t->handleLutDepthSliderMoved((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 23: _t->handleInkPressed(); break;
        case 24: _t->setInkColour((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])),(*reinterpret_cast< double(*)>(_a[3]))); break;
        case 25: _t->handleShovePressed((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 26: _t->handleSaturationPressed((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 27: _t->handleBrightnessPressed((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 28: _t->handleColourPressed((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 29: _t->handlePushMiddlePressed((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 30: _t->handleRedWarning((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 31: _t->handleGreenWarning((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 32: _t->handleBlueWarning((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 33: _t->paintLutRepresentation(); break;
        case 34: _t->handleShowPreLut((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 35: _t->handleLoadPreLut(); break;
        case 36: _t->handleShowPostLut((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 37: _t->handleLoadPostLut(); break;
        case 38: _t->handleIncludePreLutInExport((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 39: _t->handleDontPaintOnLutControlChanges(); break;
        case 40: _t->handleDoPaintOnLutControlChanges(); break;
        case 41: _t->handleSwapCarriage(); break;
        case 42: _t->handleSwapLut(); break;
        case 43: _t->handleCheckeredSelection(); break;
        case 44: _t->closeEvent((*reinterpret_cast< QCloseEvent*(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 5:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QVector<int> >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (MainWindow::*_t)(int , int );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&MainWindow::newGraphSizeSignal)) {
                *result = 0;
            }
        }
        {
            typedef void (MainWindow::*_t)(int , int );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&MainWindow::newWaveformSizeSignal)) {
                *result = 1;
            }
        }
        {
            typedef void (MainWindow::*_t)(int );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&MainWindow::setLutPositionSpinBox)) {
                *result = 2;
            }
        }
        {
            typedef void (MainWindow::*_t)(int );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&MainWindow::setCarriagePositionSpinBox)) {
                *result = 3;
            }
        }
        {
            typedef void (MainWindow::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&MainWindow::applyLutTrainSignal)) {
                *result = 4;
            }
        }
        {
            typedef void (MainWindow::*_t)(QVector<int> );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&MainWindow::lutChangedFromPosition)) {
                *result = 5;
            }
        }
        {
            typedef void (MainWindow::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&MainWindow::nextPictureSignal)) {
                *result = 6;
            }
        }
        {
            typedef void (MainWindow::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&MainWindow::prevPictureSignal)) {
                *result = 7;
            }
        }
        {
            typedef void (MainWindow::*_t)(int );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&MainWindow::executeCheckeredSelection)) {
                *result = 8;
            }
        }
    }
}

const QMetaObject MainWindow::staticMetaObject = {
    { &QMainWindow::staticMetaObject, qt_meta_stringdata_MainWindow.data,
      qt_meta_data_MainWindow,  qt_static_metacall, Q_NULLPTR, Q_NULLPTR}
};


const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return Q_NULLPTR;
    if (!strcmp(_clname, qt_meta_stringdata_MainWindow.stringdata0))
        return static_cast<void*>(const_cast< MainWindow*>(this));
    return QMainWindow::qt_metacast(_clname);
}

int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 45)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 45;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 45)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 45;
    }
    return _id;
}

// SIGNAL 0
void MainWindow::newGraphSizeSignal(int _t1, int _t2)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void MainWindow::newWaveformSizeSignal(int _t1, int _t2)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void MainWindow::setLutPositionSpinBox(int _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void MainWindow::setCarriagePositionSpinBox(int _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void MainWindow::applyLutTrainSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 4, Q_NULLPTR);
}

// SIGNAL 5
void MainWindow::lutChangedFromPosition(QVector<int> _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void MainWindow::nextPictureSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 6, Q_NULLPTR);
}

// SIGNAL 7
void MainWindow::prevPictureSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 7, Q_NULLPTR);
}

// SIGNAL 8
void MainWindow::executeCheckeredSelection(int _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}
QT_END_MOC_NAMESPACE
