#ifndef FATFISTTOOL_H
#define FATFISTTOOL_H

#include "soundplayer.h"
#include <QObject>
#include <macgameobject.h>

class FatFistTool : public MACEngineCore::MACGameObject
{
    Q_OBJECT

protected:
    MACEngineCore::SoundPlayer* m_sound; ///< Pointer to the sound object.
    QVector<MACEngineCore::MACGameObject*> m_effects; ///< Vector of effects.
    int m_toolId; ///< Tool id.
public:
    FatFistTool(); ///< Default Constructor.
    virtual ~FatFistTool(); ///< Destructor.


    ///@brief Constructor with params.
    /// @param const QPixmap& image > image of menu item.
    /// @param const QString& soundPath > Sound path.
    /// @param const int& toolId > tool id.
    ///
    FatFistTool(const QPixmap& image,const QString& soundPath,const int& toolId);

    ///@brief Constructor with params.
    /// @param const QPixmap& image > image of menu item.
    /// @param const QPointF& pos > Point of position of object.
    /// @param const QString& soundPath > Sound path.
    /// @param const int& toolId > tool id.
    ///
    FatFistTool(const QPixmap& image,const QPointF& pos,const QString& soundPath,const int& toolId);

    ///@brief Method for playing sound.
    ///
    void playSound();

    ///@brief Method shoud return random effect
    ///
    MACEngineCore::MACGameObject*getRandomEffect();

signals:
    void toolClicked(int id);

protected:
    ///@brief Method for iniialization.
    ///
    void init();




protected slots:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override; ///< Mouse press event.
};

#endif // FATFISTTOOL_H
