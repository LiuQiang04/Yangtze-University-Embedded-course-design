/****************************************************************************
** Meta object code from reading C++ file 'myled.h'
**
** Created: Sat Feb 18 16:22:00 2023
**      by: The Qt Meta Object Compiler version 62 (Qt 4.7.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "myled.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'myled.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 62
#error "This file was generated using the moc from 4.7.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_myled[] = {

 // content:
       5,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: signature, parameters, type, tag, flags
       7,    6,    6,    6, 0x08,
      29,    6,    6,    6, 0x08,
      51,    6,    6,    6, 0x08,
      72,    6,    6,    6, 0x08,
      94,    6,    6,    6, 0x08,
     115,    6,    6,    6, 0x08,
     137,    6,    6,    6, 0x08,
     158,    6,    6,    6, 0x08,
     180,    6,    6,    6, 0x08,

       0        // eod
};

static const char qt_meta_stringdata_myled[] = {
    "myled\0\0on_my_close_clicked()\0"
    "on_led4_off_clicked()\0on_led4_on_clicked()\0"
    "on_led3_off_clicked()\0on_led3_on_clicked()\0"
    "on_led2_off_clicked()\0on_led2_on_clicked()\0"
    "on_led1_off_clicked()\0on_led1_on_clicked()\0"
};

const QMetaObject myled::staticMetaObject = {
    { &QMainWindow::staticMetaObject, qt_meta_stringdata_myled,
      qt_meta_data_myled, 0 }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &myled::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *myled::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *myled::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_myled))
        return static_cast<void*>(const_cast< myled*>(this));
    return QMainWindow::qt_metacast(_clname);
}

int myled::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: on_my_close_clicked(); break;
        case 1: on_led4_off_clicked(); break;
        case 2: on_led4_on_clicked(); break;
        case 3: on_led3_off_clicked(); break;
        case 4: on_led3_on_clicked(); break;
        case 5: on_led2_off_clicked(); break;
        case 6: on_led2_on_clicked(); break;
        case 7: on_led1_off_clicked(); break;
        case 8: on_led1_on_clicked(); break;
        default: ;
        }
        _id -= 9;
    }
    return _id;
}
QT_END_MOC_NAMESPACE
