#include "fatfist.h"
#include "MACDefaults.h"
#include "fistplay.h"
#include "macmenuitem.h"
#include "macmenuscene.h"
#include "mactextwindow.h"
#include "qpropertyanimation.h"
#include "qscreen.h"

FatFist::FatFist() {
    init();
}

FatFist::~FatFist()
{

}

void FatFist::start()
{
    m_menuScene->playBackgroundMusic();
    m_menuScene->startMoveAnimation();
}

void FatFist::init()
{
    QPixmap logo(":/Images/Images/FatFistLogo.png");
    QPixmap menuItem(":/Images/Images/boxing.png");
    QPixmap cursor(":/Images/Images/boxingglove.png");
    QPixmap globalCursor(":/Images/Images/boxingglove.png");


    setCursor(QCursor(globalCursor.scaled(100,100)));
    MACEngineCore::MACMenuItem::setTextColor(Qt::white);

    MACEngineCore::MACMenuItem::setHoverColor(Qt::black);
    MACEngineCore::MACMenuItem::setIconPath(":/Images/Images/boxingglove.png");

    //m_fullScreen = false;

    m_menuScene->setBackgroundMusic("qrc:/Sounds/Sounds/BackgroundMusic.mp3");
    m_menuScene->setLoopBackgroundMusic(true);
    m_menuScene->setBackgroundImage(QPixmap(":/Images/Images/BackgrondBase.jpg").scaled(screen()->size().width(),screen()->size().height(),Qt::KeepAspectRatioByExpanding));
    m_menuScene->putBacgroundImage();


    QGraphicsPixmapItem* companyLogo = new QGraphicsPixmapItem(QPixmap(":/Images/CompanyLogo.png").scaled(screen()->size().width()/10,screen()->size().height()/10,Qt::KeepAspectRatioByExpanding));
    companyLogo->setPos(m_menuScene->sceneRect().left() + companyLogo->boundingRect().width()*2,m_menuScene->sceneRect().top() + companyLogo->boundingRect().height()*2);

    m_menuScene->setLogoImage(logo.scaled(600,400,Qt::KeepAspectRatio));
    m_menuScene->addItem(companyLogo);

    m_aboutDialog = new MACEngineCore::MACTextWindow(QPixmap(":/Images/Images/boxing.png").scaled(screen()->size().width(),screen()->size().height()/3,Qt::KeepAspectRatio),"Copyright. This game has been made by Hash Code company\nCretor of this game is Aleksandar Cenić");
    m_aboutDialog->setTextColor(Qt::white);

    m_aboutDialog->setZValue(10);


    m_menuScene->addItem(m_aboutDialog);
    m_aboutDialog->setPos(sceneRect().center().x() - m_aboutDialog->boundingRect().width()/2,sceneRect().center().y() - m_aboutDialog->boundingRect().height()/2 - 2000);


    m_fistPlay = (FistPlay*)addLevel(new FistPlay(),m_menuScene,FatFistLevel::FAT_FIST_PLAY_LEVEL);

    m_fistPlay->setSceneRect(0,0,screen()->size().width(),screen()->size().height());
    m_fistPlay->setRegion();
    m_fistPlay->setBackgroundImage(QPixmap(":/Images/Images/BackgrondBase.jpg").scaled(screen()->size().width(),screen()->size().height(),Qt::KeepAspectRatioByExpanding));
    m_fistPlay->putBacgroundImage();
    m_fistPlay->setBackgroundMusic("qrc:/Sounds/Sounds/BackgroundMusic2.mp3");
    m_fistPlay->setLoopBackgroundMusic(true);

    addMenuPlayItem(m_menuScene,"Fist\nplay",menuItem.scaled(screen()->size().width()/10,screen()->size().height()/10,Qt::KeepAspectRatio),FatFistLevel::FAT_FIST_PLAY_LEVEL);
    addMenuItem(m_menuScene,"About",menuItem.scaled(screen()->size().width()/10,screen()->size().height()/10,Qt::KeepAspectRatio),MACEngineCore::MACSpecialMenuItemsIds::ABOUT_DIALOG);
    addMenuItem(m_menuScene,"Quit",menuItem.scaled(screen()->size().width()/10,screen()->size().height()/10,Qt::KeepAspectRatio),MACEngineCore::MACSpecialMenuItemsIds::QUIT);



}

void FatFist::gameMenuClicked(int id)
{
    MACEngineCore::MACGameView::gameMenuClicked(id);

    if(id == MACEngineCore::MACSpecialMenuItemsIds::ABOUT_DIALOG)
    {
        m_aboutDialog->setingMoveAnimation(m_aboutDialog->pos(),QPointF(m_aboutDialog->pos().x(),m_aboutDialog->pos().y() + 2000),500);
        m_aboutDialog->getMoveAnimation()->start();
    }
    else {

        m_menuScene->stopBackgroundMusic();
        //m_levels.value(id)->start();
        m_fistPlay->playBackgroundMusic();
    }
}
