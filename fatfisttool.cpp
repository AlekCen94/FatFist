#include "fatfisttool.h"
#include "qrandom.h"

FatFistTool::FatFistTool() {
    init();
}

FatFistTool::~FatFistTool()
{
    delete m_sound;
}

///@brief Constructor with params.
/// @param const QPixmap& image > image of menu item.
/// @param const QString& soundPath > Sound path.
///
FatFistTool::FatFistTool(const QPixmap &image, const QString &soundPath, const int &toolId):
    MACEngineCore::MACGameObject(image)
{
    m_sound = new MACEngineCore::SoundPlayer(soundPath,10);
    m_toolId = toolId;
    init();
}

///@brief Constructor with params.
/// @param const QPixmap& image > image of menu item.
/// @param const QPointF& pos > Point of position of object.
/// @param const QString& soundPath > Sound path.
///
FatFistTool::FatFistTool(const QPixmap &image, const QPointF &pos, const QString &soundPath, const int& toolId):
    MACEngineCore::MACGameObject(image,pos)
{
    m_sound = new MACEngineCore::SoundPlayer(soundPath,10);
    m_toolId = toolId;
    init();
}

///@brief Method for playing sound.
///
void FatFistTool::playSound()
{
    m_sound->play();
}

///@brief Method shoud return random effect
///
MACEngineCore::MACGameObject *FatFistTool::getRandomEffect()
{
    return m_effects.at(QRandomGenerator::global()->bounded(m_effects.length()));
}

///@brief Method for iniialization.
///
void FatFistTool::init()
{
    QSize size(200,200);
    m_effects.append(new MACEngineCore::MACGameObject(QPixmap(":/Images/Images/FatFistBam.png").scaled(size)));
    m_effects.append(new MACEngineCore::MACGameObject(QPixmap(":/Images/Images/FatFistBoom.png").scaled(size)));
    m_effects.append(new MACEngineCore::MACGameObject(QPixmap(":/Images/Images/FatFistBoom2.png").scaled(size)));
    m_effects.append(new MACEngineCore::MACGameObject(QPixmap(":/Images/Images/FatFistBoom3.png").scaled(size)));
}

void FatFistTool::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    Q_UNUSED(event);
    emit toolClicked(m_toolId);
}
