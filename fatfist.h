#ifndef FATFIST_H
#define FATFIST_H

#include <QObject>
#include <macgameview.h>

enum FatFistLevel {
    FAT_FIST_PLAY_LEVEL = 200
};


class FistPlay;

class FatFist : public MACEngineCore::MACGameView
{
    Q_OBJECT

protected:
    FistPlay* m_fistPlay;

public:
    FatFist();
    virtual ~FatFist();
    void start();

protected:
    void init();

protected slots:
    void gameMenuClicked(int id) override;
};

#endif // FATFIST_H
