/****************************************************************************
** Meta object code from reading C++ file 'pictureThreadWorker.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.5.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../lutDesigner/pictureThreadWorker.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QVector>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'pictureThreadWorker.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.5.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
struct qt_meta_stringdata_PictureThreadWorker_t {
    QByteArrayData data[39];
    char stringdata0[547];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_PictureThreadWorker_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_PictureThreadWorker_t qt_meta_stringdata_PictureThreadWorker = {
    {
QT_MOC_LITERAL(0, 0, 19), // "PictureThreadWorker"
QT_MOC_LITERAL(1, 20, 18), // "loadFinishedSignal"
QT_MOC_LITERAL(2, 39, 0), // ""
QT_MOC_LITERAL(3, 40, 6), // "result"
QT_MOC_LITERAL(4, 47, 16), // "showResultSignal"
QT_MOC_LITERAL(5, 64, 7), // "QImage*"
QT_MOC_LITERAL(6, 72, 5), // "image"
QT_MOC_LITERAL(7, 78, 23), // "graphPictureReadySignal"
QT_MOC_LITERAL(8, 102, 23), // "selectionsChangedSignal"
QT_MOC_LITERAL(9, 126, 21), // "lutTrainChangedSignal"
QT_MOC_LITERAL(10, 148, 26), // "waveformPictureReadySignal"
QT_MOC_LITERAL(11, 175, 4), // "load"
QT_MOC_LITERAL(12, 180, 8), // "filename"
QT_MOC_LITERAL(13, 189, 5), // "close"
QT_MOC_LITERAL(14, 195, 9), // "picNumber"
QT_MOC_LITERAL(15, 205, 4), // "show"
QT_MOC_LITERAL(16, 210, 12), // "reloadImages"
QT_MOC_LITERAL(17, 223, 13), // "applyLutTrain"
QT_MOC_LITERAL(18, 237, 8), // "applyLut"
QT_MOC_LITERAL(19, 246, 4), // "Lut&"
QT_MOC_LITERAL(20, 251, 3), // "lut"
QT_MOC_LITERAL(21, 255, 10), // "usePostLut"
QT_MOC_LITERAL(22, 266, 9), // "LutTrain&"
QT_MOC_LITERAL(23, 276, 8), // "lutTrain"
QT_MOC_LITERAL(24, 285, 5), // "noLut"
QT_MOC_LITERAL(25, 291, 7), // "getSize"
QT_MOC_LITERAL(26, 299, 12), // "const QSize*"
QT_MOC_LITERAL(27, 312, 19), // "handleColourPressed"
QT_MOC_LITERAL(28, 332, 15), // "TrainCoordinate"
QT_MOC_LITERAL(29, 348, 23), // "handleChangedSelections"
QT_MOC_LITERAL(30, 372, 33), // "handleLutTrainChangedViaSelec..."
QT_MOC_LITERAL(31, 406, 24), // "handleLutTrainLutChanged"
QT_MOC_LITERAL(32, 431, 12), // "QVector<int>"
QT_MOC_LITERAL(33, 444, 12), // "carriageList"
QT_MOC_LITERAL(34, 457, 18), // "handleNewGraphSize"
QT_MOC_LITERAL(35, 476, 21), // "handleNewWaveformSize"
QT_MOC_LITERAL(36, 498, 15), // "handlePrevImage"
QT_MOC_LITERAL(37, 514, 15), // "handleNextImage"
QT_MOC_LITERAL(38, 530, 16) // "handleCloseImage"

    },
    "PictureThreadWorker\0loadFinishedSignal\0"
    "\0result\0showResultSignal\0QImage*\0image\0"
    "graphPictureReadySignal\0selectionsChangedSignal\0"
    "lutTrainChangedSignal\0waveformPictureReadySignal\0"
    "load\0filename\0close\0picNumber\0show\0"
    "reloadImages\0applyLutTrain\0applyLut\0"
    "Lut&\0lut\0usePostLut\0LutTrain&\0lutTrain\0"
    "noLut\0getSize\0const QSize*\0"
    "handleColourPressed\0TrainCoordinate\0"
    "handleChangedSelections\0"
    "handleLutTrainChangedViaSelection\0"
    "handleLutTrainLutChanged\0QVector<int>\0"
    "carriageList\0handleNewGraphSize\0"
    "handleNewWaveformSize\0handlePrevImage\0"
    "handleNextImage\0handleCloseImage"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_PictureThreadWorker[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      25,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,  139,    2, 0x06 /* Public */,
       4,    1,  142,    2, 0x06 /* Public */,
       7,    1,  145,    2, 0x06 /* Public */,
       8,    0,  148,    2, 0x06 /* Public */,
       9,    0,  149,    2, 0x06 /* Public */,
      10,    1,  150,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      11,    1,  153,    2, 0x0a /* Public */,
      13,    1,  156,    2, 0x0a /* Public */,
      15,    1,  159,    2, 0x0a /* Public */,
      16,    0,  162,    2, 0x0a /* Public */,
      17,    0,  163,    2, 0x0a /* Public */,
      18,    2,  164,    2, 0x0a /* Public */,
      18,    1,  169,    2, 0x2a /* Public | MethodCloned */,
      18,    1,  172,    2, 0x0a /* Public */,
      24,    0,  175,    2, 0x0a /* Public */,
      25,    1,  176,    2, 0x0a /* Public */,
      27,    1,  179,    2, 0x0a /* Public */,
      29,    0,  182,    2, 0x0a /* Public */,
      30,    0,  183,    2, 0x0a /* Public */,
      31,    1,  184,    2, 0x0a /* Public */,
      34,    2,  187,    2, 0x0a /* Public */,
      35,    2,  192,    2, 0x0a /* Public */,
      36,    0,  197,    2, 0x0a /* Public */,
      37,    0,  198,    2, 0x0a /* Public */,
      38,    0,  199,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void, 0x80000000 | 5,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 5,    2,

 // slots: parameters
    QMetaType::Void, QMetaType::QString,   12,
    QMetaType::Void, QMetaType::Int,   14,
    QMetaType::Void, QMetaType::Int,   14,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 19, QMetaType::Bool,   20,   21,
    QMetaType::Void, 0x80000000 | 19,   20,
    QMetaType::Void, 0x80000000 | 22,   23,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 26,    2,
    QMetaType::Void, 0x80000000 | 28,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 32,   33,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,    2,    2,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,    2,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void PictureThreadWorker::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        PictureThreadWorker *_t = static_cast<PictureThreadWorker *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->loadFinishedSignal((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 1: _t->showResultSignal((*reinterpret_cast< QImage*(*)>(_a[1]))); break;
        case 2: _t->graphPictureReadySignal((*reinterpret_cast< QImage*(*)>(_a[1]))); break;
        case 3: _t->selectionsChangedSignal(); break;
        case 4: _t->lutTrainChangedSignal(); break;
        case 5: _t->waveformPictureReadySignal((*reinterpret_cast< QImage*(*)>(_a[1]))); break;
        case 6: _t->load((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 7: _t->close((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 8: _t->show((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 9: _t->reloadImages(); break;
        case 10: _t->applyLutTrain(); break;
        case 11: _t->applyLut((*reinterpret_cast< Lut(*)>(_a[1])),(*reinterpret_cast< bool(*)>(_a[2]))); break;
        case 12: _t->applyLut((*reinterpret_cast< Lut(*)>(_a[1]))); break;
        case 13: _t->applyLut((*reinterpret_cast< LutTrain(*)>(_a[1]))); break;
        case 14: _t->noLut(); break;
        case 15: _t->getSize((*reinterpret_cast< const QSize*(*)>(_a[1]))); break;
        case 16: _t->handleColourPressed((*reinterpret_cast< TrainCoordinate(*)>(_a[1]))); break;
        case 17: _t->handleChangedSelections(); break;
        case 18: _t->handleLutTrainChangedViaSelection(); break;
        case 19: _t->handleLutTrainLutChanged((*reinterpret_cast< QVector<int>(*)>(_a[1]))); break;
        case 20: _t->handleNewGraphSize((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 21: _t->handleNewWaveformSize((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 22: _t->handlePrevImage(); break;
        case 23: _t->handleNextImage(); break;
        case 24: _t->handleCloseImage(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 19:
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
            typedef void (PictureThreadWorker::*_t)(int );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureThreadWorker::loadFinishedSignal)) {
                *result = 0;
            }
        }
        {
            typedef void (PictureThreadWorker::*_t)(QImage * );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureThreadWorker::showResultSignal)) {
                *result = 1;
            }
        }
        {
            typedef void (PictureThreadWorker::*_t)(QImage * );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureThreadWorker::graphPictureReadySignal)) {
                *result = 2;
            }
        }
        {
            typedef void (PictureThreadWorker::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureThreadWorker::selectionsChangedSignal)) {
                *result = 3;
            }
        }
        {
            typedef void (PictureThreadWorker::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureThreadWorker::lutTrainChangedSignal)) {
                *result = 4;
            }
        }
        {
            typedef void (PictureThreadWorker::*_t)(QImage * );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureThreadWorker::waveformPictureReadySignal)) {
                *result = 5;
            }
        }
    }
}

const QMetaObject PictureThreadWorker::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_PictureThreadWorker.data,
      qt_meta_data_PictureThreadWorker,  qt_static_metacall, Q_NULLPTR, Q_NULLPTR}
};


const QMetaObject *PictureThreadWorker::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PictureThreadWorker::qt_metacast(const char *_clname)
{
    if (!_clname) return Q_NULLPTR;
    if (!strcmp(_clname, qt_meta_stringdata_PictureThreadWorker.stringdata0))
        return static_cast<void*>(const_cast< PictureThreadWorker*>(this));
    return QObject::qt_metacast(_clname);
}

int PictureThreadWorker::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 25)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 25;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 25)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 25;
    }
    return _id;
}

// SIGNAL 0
void PictureThreadWorker::loadFinishedSignal(int _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void PictureThreadWorker::showResultSignal(QImage * _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void PictureThreadWorker::graphPictureReadySignal(QImage * _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void PictureThreadWorker::selectionsChangedSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 3, Q_NULLPTR);
}

// SIGNAL 4
void PictureThreadWorker::lutTrainChangedSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 4, Q_NULLPTR);
}

// SIGNAL 5
void PictureThreadWorker::waveformPictureReadySignal(QImage * _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}
QT_END_MOC_NAMESPACE
