#include "fistplay.h"
#include "fatfist.h"
#include "fatfisttool.h"
#include "qcursor.h"
#include "qdebug.h"
#include "qgraphicseffect.h"
#include "qgraphicsitem.h"
#include "qgraphicssceneevent.h"
#include "qrandom.h"
#include <QPropertyAnimation>

FistPlay::FistPlay(QObject *parent)
    : MACEngineCore::MACGamePlayScene{parent}
{
    init();
}

FistPlay::~FistPlay()
{
    delete m_region;
    delete m_strengthBar;
    delete m_strengthFrame;

    for (int i = 0; i < m_vectorOFTools.length(); ++i) {
        delete m_vectorOFTools.at(i);
    }

    for (int i = 0; i < m_levelSoundEffects.length(); ++i) {
        delete m_levelSoundEffects.at(i);
    }
}

void FistPlay::setRegion()
{

    QSize size(100,100);

    m_region = new QGraphicsRectItem(sceneRect().center().x()- sceneRect().width()/4 ,sceneRect().center().y()- sceneRect().height()/4,sceneRect().width()/2,sceneRect().height()/2);
    m_region->setPen(QPen(Qt::transparent,4));
    addItem(m_region);

    m_strengthFrame = new QGraphicsRectItem(sceneRect().center().x() - m_strength/2,sceneRect().bottom() - 50,m_strength,25);
    m_strengthFrame->setPen(QPen(Qt::black,5));
    addItem(m_strengthFrame);

    m_strengthBar = new QGraphicsRectItem(sceneRect().center().x() - m_strength/2,sceneRect().bottom() - 50,m_strength,25);
    m_strengthBar->setPen(QPen(Qt::transparent,5));
    m_strengthBar->setBrush(QBrush(Qt::red));
    addItem(m_strengthBar);

    m_vectorOFTools.append(new FatFistTool(QPixmap(":/Images/Images/fist.png").scaled(size,Qt::KeepAspectRatio),QPointF(sceneRect().bottomLeft().x()+size.width()*TOOLS::FIST,sceneRect().bottomLeft().y() - size.height()),"qrc:/Sounds/Sounds/fistPunch.mp3",TOOLS::FIST));
    m_vectorOFTools.append(new FatFistTool(QPixmap(":/Images/Images/boxingglove.png").scaled(size,Qt::KeepAspectRatio),QPointF(sceneRect().bottomLeft().x()+size.width()*TOOLS::GLOVE,sceneRect().bottomLeft().y() - size.height()),"qrc:/Sounds/Sounds/punch.mp3",TOOLS::GLOVE));


    connect(m_vectorOFTools.at(TOOLS::GLOVE),SIGNAL(toolClicked(int)),this,SLOT(toolSelected(int)));
    connect(m_vectorOFTools.at(TOOLS::FIST),SIGNAL(toolClicked(int)),this,SLOT(toolSelected(int)));

    m_vectorOFTools.at(TOOLS::GLOVE)->setEnabled(false);
    m_vectorOFTools.at(TOOLS::GLOVE)->setColor(Qt::black);
    m_vectorOFTools.at(TOOLS::GLOVE)->getColorizeEffect()->setEnabled(true);

    addItem(m_vectorOFTools.at(TOOLS::GLOVE));
    addItem(m_vectorOFTools.at(TOOLS::FIST));
}

void FistPlay::selectTool(TOOLS tool)
{
    m_selectedTool = tool;   
    m_region->setCursor(QCursor(m_vectorOFTools.at(m_selectedTool)->getImage().scaled(100,100)));

}

void FistPlay::init()
{
    m_selectedTool = TOOLS::FIST;
    m_strength = 100;
    m_level = 0;

    //m_soundEffects.append(new MACEngineCore::SoundPlayer("qrc:/Sounds/Sounds/merryChristmas.mp3",10));
    m_soundEffects.append(new MACEngineCore::SoundPlayer("qrc:/Sounds/Sounds/oh-yeaaaah.mp3",10));

    m_levelSoundEffects.append(new MACEngineCore::SoundPlayer("qrc:/Sounds/Sounds/fart.mp3",15));
    m_levelSoundEffects.append(new MACEngineCore::SoundPlayer("qrc:/Sounds/Sounds/wetFart.mp3",15));
}

void FistPlay::kick()
{

   if(m_strength == 0)
    {
        for (int i = 0; i < m_soundEffects.length(); ++i) {
           m_soundEffects.at(i)->stop();
        }

        if(m_level == 0){
            m_levelSoundEffects.at(m_level)->play();
            setBackgroundImage(QPixmap(":/Images/Images/BackgroundLevelUp.jpg").scaled(sceneRect().width(),sceneRect().height()));
            putBacgroundImage();

            m_strength = 100;
            m_strengthBar->setRect(sceneRect().center().x() - 50,sceneRect().bottom() - 50,m_strength,25);
        }

        else if(m_level == 1){
            m_levelSoundEffects.at(m_level)->play();
            setBackgroundImage(QPixmap(":/Images/Images/BackgroundFinal.png").scaled(sceneRect().width(),sceneRect().height()));
            putBacgroundImage();
            m_strength = 0;
            m_strengthBar->setRect(sceneRect().center().x() - 50,sceneRect().bottom() - 50,m_strength,25);
        }
        m_level++;
    }
}

void FistPlay::mousePressEvent(QGraphicsSceneMouseEvent *mouseEvent)
{
    if(m_region->contains(mouseEvent->scenePos()))
    {
        m_region->setCursor(QCursor(m_vectorOFTools.at(m_selectedTool)->getImage().scaled(50,50)));
        m_vectorOFTools.at(m_selectedTool)->playSound();
        effect = m_vectorOFTools.at(m_selectedTool)->getRandomEffect();

        connect(effect->getScaleAnimation(),SIGNAL(finished()),this,SLOT(endEffect()));

        if(m_selectedTool== TOOLS::FIST && m_strength > 80)
        {
            m_strength-=2;
            m_strengthBar->setRect(sceneRect().center().x() - 50,sceneRect().bottom() - 50,m_strength,25);
        }
        else  if(m_selectedTool== TOOLS::GLOVE && m_strength > 0)
        {
            m_strength-=5;
            m_strengthBar->setRect(sceneRect().center().x() - 50,sceneRect().bottom() - 50,m_strength,25);
        }

        kick();

        if(m_strength <= 80)
        {
            m_vectorOFTools.at(TOOLS::GLOVE)->setEnabled(true);
            m_vectorOFTools.at(TOOLS::GLOVE)->getColorizeEffect()->setEnabled(false);

        }

        m_soundEffects.at(QRandomGenerator::global()->bounded(m_soundEffects.length()))->play();
        effect->setingScaleAnimation(0.3,1,300);
        effect->setPos(mouseEvent->scenePos().x()- effect->boundingRect().width()/2,mouseEvent->scenePos().y() - effect->boundingRect().height()/2);
        addItem(effect);

        effect->startScaleAnimation();

    }

}

void FistPlay::mouseReleaseEvent(QGraphicsSceneMouseEvent *mouseEvent)
{
    Q_UNUSED(mouseEvent);

    m_region->setCursor(QCursor(m_vectorOFTools.at(m_selectedTool)->getImage().scaled(100,100)));

}

void FistPlay::toolSelected(int id)
{
    selectTool((TOOLS)id);
}

void FistPlay::endEffect()
{
    if(effect)
    {
        removeItem(effect);
    }
}
