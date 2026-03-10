/****************************************************************************
** Meta object code from reading C++ file 'pictureview.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.5.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../lutDesigner/pictureview.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'pictureview.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.5.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
struct qt_meta_stringdata_PictureView_t {
    QByteArrayData data[30];
    char stringdata0[508];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_PictureView_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_PictureView_t qt_meta_stringdata_PictureView = {
    {
QT_MOC_LITERAL(0, 0, 11), // "PictureView"
QT_MOC_LITERAL(1, 12, 14), // "loadFileSignal"
QT_MOC_LITERAL(2, 27, 0), // ""
QT_MOC_LITERAL(3, 28, 8), // "filename"
QT_MOC_LITERAL(4, 37, 13), // "setSizeSignal"
QT_MOC_LITERAL(5, 51, 12), // "const QSize*"
QT_MOC_LITERAL(6, 64, 10), // "showSignal"
QT_MOC_LITERAL(7, 75, 13), // "pictureNumber"
QT_MOC_LITERAL(8, 89, 17), // "forceReloadSignal"
QT_MOC_LITERAL(9, 107, 19), // "applyLutTrainSignal"
QT_MOC_LITERAL(10, 127, 28), // "lutChangedViaSelectionSignal"
QT_MOC_LITERAL(11, 156, 27), // "updateDrawDataDisplaySignal"
QT_MOC_LITERAL(12, 184, 16), // "redWarningSignal"
QT_MOC_LITERAL(13, 201, 18), // "greenWarningSignal"
QT_MOC_LITERAL(14, 220, 17), // "blueWarningSignal"
QT_MOC_LITERAL(15, 238, 11), // "noLutSignal"
QT_MOC_LITERAL(16, 250, 28), // "colourOnPicturePressedSignal"
QT_MOC_LITERAL(17, 279, 39), // "colourOnPicturePressedToColou..."
QT_MOC_LITERAL(18, 319, 14), // "loadFileResult"
QT_MOC_LITERAL(19, 334, 6), // "result"
QT_MOC_LITERAL(20, 341, 10), // "showResult"
QT_MOC_LITERAL(21, 352, 7), // "QImage*"
QT_MOC_LITERAL(22, 360, 5), // "image"
QT_MOC_LITERAL(23, 366, 16), // "stopApplyingLuts"
QT_MOC_LITERAL(24, 383, 22), // "handleOrgButtonPressed"
QT_MOC_LITERAL(25, 406, 23), // "handleOrgButtonReleased"
QT_MOC_LITERAL(26, 430, 21), // "updateLutPreviewLabel"
QT_MOC_LITERAL(27, 452, 16), // "TrainCoordinate&"
QT_MOC_LITERAL(28, 469, 17), // "updateLutAndApply"
QT_MOC_LITERAL(29, 487, 20) // "resizeHasSettledDown"

    },
    "PictureView\0loadFileSignal\0\0filename\0"
    "setSizeSignal\0const QSize*\0showSignal\0"
    "pictureNumber\0forceReloadSignal\0"
    "applyLutTrainSignal\0lutChangedViaSelectionSignal\0"
    "updateDrawDataDisplaySignal\0"
    "redWarningSignal\0greenWarningSignal\0"
    "blueWarningSignal\0noLutSignal\0"
    "colourOnPicturePressedSignal\0"
    "colourOnPicturePressedToColourInkSignal\0"
    "loadFileResult\0result\0showResult\0"
    "QImage*\0image\0stopApplyingLuts\0"
    "handleOrgButtonPressed\0handleOrgButtonReleased\0"
    "updateLutPreviewLabel\0TrainCoordinate&\0"
    "updateLutAndApply\0resizeHasSettledDown"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_PictureView[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      21,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      13,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,  119,    2, 0x06 /* Public */,
       4,    1,  122,    2, 0x06 /* Public */,
       6,    1,  125,    2, 0x06 /* Public */,
       8,    0,  128,    2, 0x06 /* Public */,
       9,    0,  129,    2, 0x06 /* Public */,
      10,    0,  130,    2, 0x06 /* Public */,
      11,    1,  131,    2, 0x06 /* Public */,
      12,    1,  134,    2, 0x06 /* Public */,
      13,    1,  137,    2, 0x06 /* Public */,
      14,    1,  140,    2, 0x06 /* Public */,
      15,    0,  143,    2, 0x06 /* Public */,
      16,    3,  144,    2, 0x06 /* Public */,
      17,    3,  151,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      18,    1,  158,    2, 0x0a /* Public */,
      20,    1,  161,    2, 0x0a /* Public */,
      23,    0,  164,    2, 0x0a /* Public */,
      24,    0,  165,    2, 0x0a /* Public */,
      25,    0,  166,    2, 0x0a /* Public */,
      26,    1,  167,    2, 0x0a /* Public */,
      28,    0,  170,    2, 0x0a /* Public */,
      29,    0,  171,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void, 0x80000000 | 5,    2,
    QMetaType::Void, QMetaType::Int,    7,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::Int,    2,    2,    2,
    QMetaType::Void, QMetaType::Double, QMetaType::Double, QMetaType::Double,    2,    2,    2,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,   19,
    QMetaType::Void, 0x80000000 | 21,   22,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 27,    2,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void PictureView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        PictureView *_t = static_cast<PictureView *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->loadFileSignal((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 1: _t->setSizeSignal((*reinterpret_cast< const QSize*(*)>(_a[1]))); break;
        case 2: _t->showSignal((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->forceReloadSignal(); break;
        case 4: _t->applyLutTrainSignal(); break;
        case 5: _t->lutChangedViaSelectionSignal(); break;
        case 6: _t->updateDrawDataDisplaySignal((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 7: _t->redWarningSignal((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 8: _t->greenWarningSignal((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 9: _t->blueWarningSignal((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 10: _t->noLutSignal(); break;
        case 11: _t->colourOnPicturePressedSignal((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 12: _t->colourOnPicturePressedToColourInkSignal((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])),(*reinterpret_cast< double(*)>(_a[3]))); break;
        case 13: _t->loadFileResult((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 14: _t->showResult((*reinterpret_cast< QImage*(*)>(_a[1]))); break;
        case 15: _t->stopApplyingLuts(); break;
        case 16: _t->handleOrgButtonPressed(); break;
        case 17: _t->handleOrgButtonReleased(); break;
        case 18: _t->updateLutPreviewLabel((*reinterpret_cast< TrainCoordinate(*)>(_a[1]))); break;
        case 19: _t->updateLutAndApply(); break;
        case 20: _t->resizeHasSettledDown(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (PictureView::*_t)(const QString & );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureView::loadFileSignal)) {
                *result = 0;
            }
        }
        {
            typedef void (PictureView::*_t)(const QSize * );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureView::setSizeSignal)) {
                *result = 1;
            }
        }
        {
            typedef void (PictureView::*_t)(int );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureView::showSignal)) {
                *result = 2;
            }
        }
        {
            typedef void (PictureView::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureView::forceReloadSignal)) {
                *result = 3;
            }
        }
        {
            typedef void (PictureView::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureView::applyLutTrainSignal)) {
                *result = 4;
            }
        }
        {
            typedef void (PictureView::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureView::lutChangedViaSelectionSignal)) {
                *result = 5;
            }
        }
        {
            typedef void (PictureView::*_t)(QString );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureView::updateDrawDataDisplaySignal)) {
                *result = 6;
            }
        }
        {
            typedef void (PictureView::*_t)(bool );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureView::redWarningSignal)) {
                *result = 7;
            }
        }
        {
            typedef void (PictureView::*_t)(bool );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureView::greenWarningSignal)) {
                *result = 8;
            }
        }
        {
            typedef void (PictureView::*_t)(bool );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureView::blueWarningSignal)) {
                *result = 9;
            }
        }
        {
            typedef void (PictureView::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureView::noLutSignal)) {
                *result = 10;
            }
        }
        {
            typedef void (PictureView::*_t)(int , int , int );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureView::colourOnPicturePressedSignal)) {
                *result = 11;
            }
        }
        {
            typedef void (PictureView::*_t)(double , double , double );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PictureView::colourOnPicturePressedToColourInkSignal)) {
                *result = 12;
            }
        }
    }
}

const QMetaObject PictureView::staticMetaObject = {
    { &QGraphicsView::staticMetaObject, qt_meta_stringdata_PictureView.data,
      qt_meta_data_PictureView,  qt_static_metacall, Q_NULLPTR, Q_NULLPTR}
};


const QMetaObject *PictureView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PictureView::qt_metacast(const char *_clname)
{
    if (!_clname) return Q_NULLPTR;
    if (!strcmp(_clname, qt_meta_stringdata_PictureView.stringdata0))
        return static_cast<void*>(const_cast< PictureView*>(this));
    return QGraphicsView::qt_metacast(_clname);
}

int PictureView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QGraphicsView::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 21)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 21;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 21)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 21;
    }
    return _id;
}

// SIGNAL 0
void PictureView::loadFileSignal(const QString & _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void PictureView::setSizeSignal(const QSize * _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void PictureView::showSignal(int _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void PictureView::forceReloadSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 3, Q_NULLPTR);
}

// SIGNAL 4
void PictureView::applyLutTrainSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 4, Q_NULLPTR);
}

// SIGNAL 5
void PictureView::lutChangedViaSelectionSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 5, Q_NULLPTR);
}

// SIGNAL 6
void PictureView::updateDrawDataDisplaySignal(QString _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void PictureView::redWarningSignal(bool _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void PictureView::greenWarningSignal(bool _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// SIGNAL 9
void PictureView::blueWarningSignal(bool _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// SIGNAL 10
void PictureView::noLutSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 10, Q_NULLPTR);
}

// SIGNAL 11
void PictureView::colourOnPicturePressedSignal(int _t1, int _t2, int _t3)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
}

// SIGNAL 12
void PictureView::colourOnPicturePressedToColourInkSignal(double _t1, double _t2, double _t3)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 12, _a);
}
QT_END_MOC_NAMESPACE
