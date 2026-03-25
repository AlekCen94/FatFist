QT += core gui multimedia multimediawidgets xml

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        fatfist.cpp \
        fatfisttool.cpp \
        fistplay.cpp \
        main.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../MACCore/release/ -lMACCore
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../MACCore/debug/ -lMACCore

INCLUDEPATH += $$PWD/../MACCore
DEPENDPATH += $$PWD/../MACCore

HEADERS += \
    fatfist.h \
    fatfisttool.h \
    fistplay.h

RESOURCES += \
    Resources.qrc


win32: RC_FILE = FatFist.rc
