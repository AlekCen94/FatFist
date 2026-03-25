#ifndef FISTPLAY_H
#define FISTPLAY_H

#include <QObject>
#include <macgameplayscene.h>

class FatFistTool;


enum TOOLS {
    FIST = 0,
    GLOVE,
    FEDER,
    ROLE
};

class FistPlay : public MACEngineCore::MACGamePlayScene
{
    Q_OBJECT

protected:
    QGraphicsRectItem* m_region;
    QGraphicsRectItem* m_strengthBar;
    QGraphicsRectItem* m_strengthFrame;
    QVector<FatFistTool*> m_vectorOFTools;
    MACEngineCore::MACGameObject*effect;
    TOOLS m_selectedTool;
    QVector<MACEngineCore::SoundPlayer*>m_soundEffects;
     QVector<MACEngineCore::SoundPlayer*>m_levelSoundEffects;
    int m_strength;
    int m_level;

public:
    explicit FistPlay(QObject *parent = nullptr); ///< Default constructor.
    virtual ~FistPlay(); ///< Destructor.

    void setRegion();
    void selectTool(TOOLS tool);

protected:
    void init();
    void kick();


protected slots:
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *mouseEvent) override;
    virtual void mouseReleaseEvent(QGraphicsSceneMouseEvent *mouseEvent) override;


protected slots:
    void toolSelected(int id);
    void endEffect();
};

#endif // FISTPLAY_H
