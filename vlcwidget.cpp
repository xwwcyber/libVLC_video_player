#include "vlcwidget.h"
#include "vlckits.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QDebug>
#include <QMenu>
#include <QMenuBar>
#include <QGraphicsDropShadowEffect>
#include <QApplication>


void CALLBACK TimeProc(HWND hwnd,UINT msg, UINT_PTR id, DWORD time);

VLCWidget::VLCWidget(QWidget *parent)
    : CFramelessWidget(parent)
{

    Qt::WindowFlags flags = windowFlags();


    setWindowFlags(flags);
    WINBOOL WINAPI EnableWindow(HWND hWnd,WINBOOL bEnable);
    p = new VLCkits(this);
    resize(1000,800);
    setWindowTitle("天空是蔚蓝色");


    QWidget *line = new QWidget(this);
    line->setFixedHeight(1); // 设置分隔线的高度
    line->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    line->setStyleSheet("background-color: grey;"); // 设置分隔线的颜色

    //------------------------标题栏初始化----------------------------------
    QHBoxLayout *hlayout2 = new QHBoxLayout;
    hlayout2->setContentsMargins(0, 0, 0, 0);  // 去除内边距
    hlayout2->setSpacing(0);

    QPushButton *btr = new QPushButton(this);
    QPushButton *btf = new QPushButton(this);
    QPushButton *btc = new QPushButton(this);


    QPushButton *titlog = new QPushButton(this);
    titlog->setIcon(QIcon(":/playctrlBar/back.jpg"));
    titlog->setFixedSize(50, 50); // 增加按钮大小到 50x50
    titlog->setIconSize(QSize(45, 45)); // 增加图标大小为 45x45
    titlog->setStyleSheet("QPushButton {"
                          "background-color: transparent;"
                          "border: none;"
                          "margin: 0; padding: 0;"  // 添加：去除内边距和外边距
                          "}");

    // 创建一个文字标签
    QLabel *logoText = new QLabel("千纸鹤", this);
    logoText->setStyleSheet("QLabel { color: white; font-size: 14px; font-weight: bold; }");

    hlayout2->addWidget(titlog);
    hlayout2->addSpacing(5);
    hlayout2->addWidget(logoText);
    hlayout2->addStretch();
    hlayout2->addWidget(btr);
    hlayout2->addSpacing(20);
    hlayout2->addWidget(btf);
    hlayout2->addSpacing(20);
    hlayout2->addWidget(btc);
//    hlayout2->setContentsMargins(0, 0, 0, 0);


    btr->setIcon(QIcon(":/playctrlBar/min.svg"));
    btf->setIcon(QIcon(":/playctrlBar/normal.svg"));
    btc->setIcon(QIcon(":/playctrlBar/close.svg"));
    btr->setStyleSheet("QPushButton {"
                       "background-color: transparent;" // 设置背景颜色为透明
                       "border: none;"                  // 去除边框
                       "}");
    titlog->setStyleSheet("QPushButton {"
                          "background-color: transparent;" // 设置背景颜色为透明
                          "border: none;"                  // 去除边框
                          "}");
    this->setStyleSheet("QWidget {"
                        "background-color: black;"
                        "}");


    QVBoxLayout *vlayout = new QVBoxLayout(this);
    vlayout->setContentsMargins(0, 0, 0, 10); // 移除边距


    m_videoWidget = new QWidget(this);
    m_videoWidget->setStyleSheet("background-color: #202020;"); // 黑色背景
    m_videoWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_videoWidget->setMouseTracking(true);
    m_videoWidget->installEventFilter(this);
    setMouseTracking(true);

    m_pauseOverlay = new QLabel(m_videoWidget);
    m_pauseOverlay->setFixedSize(80, 80);
    m_pauseOverlay->setAlignment(Qt::AlignCenter);
    m_pauseOverlay->setPixmap(QIcon(":/playctrlBar/pause.svg").pixmap(42, 42));
    m_pauseOverlay->setStyleSheet(
                "QLabel { background-color: rgba(0, 0, 0, 150); border-radius: 40px; }");
    m_pauseOverlay->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_pauseOverlay->hide();

    // 全屏自动隐藏定时器
    m_hideTimer = new QTimer(this);
    m_hideTimer->setSingleShot(true);
    m_hideTimer->setInterval(5000);
    connect(m_hideTimer, &QTimer::timeout, this, [this]() {
        if (this->isFullScreen()) {
            m_titleBar->hide();
            m_controlBar->hide();
            m_playlistWidget->hide();
            m_sidePlaylistOverlay->hide();
            setCursor(Qt::BlankCursor);
        }
    });

    bt1 = new QPushButton("打开文件", this);
    bt1->setStyleSheet("QPushButton {"
                       "background-color: transparent;" // 设置背景颜色为透明
                       "border: none;"                  // 去除边框
                       "color: white;"                  // 白色字体
                       "font: bold;"
                       "}");

    QPushButton *bt2 = new QPushButton(this);//播放/暂停视频
    QPushButton *bt4 = new QPushButton(this);//停止
    QPushButton *bt5 = new QPushButton(this);//切换到上一个视频
    QPushButton *bt6 = new QPushButton(this);//切换到下一个视频
    bt7 = new QPushButton(this);//全屏按钮

    bt1->setIcon(QIcon(":/playctrlBar/openfile_hover.svg"));
    bt2->setIcon(QIcon(":/playctrlBar/pause.svg"));
    bt4->setIcon(QIcon(":/playctrlBar/stop.svg"));
    bt5->setIcon(QIcon(":/playctrlBar/pre.svg"));
    bt6->setIcon(QIcon(":/playctrlBar/next.svg"));
    bt7->setIcon(QIcon(":/playctrlBar/fullscreen.svg"));

    m_videoClickTimer = new QTimer(this);
    m_videoClickTimer->setSingleShot(true);
    m_videoClickTimer->setInterval(QApplication::doubleClickInterval());
    connect(m_videoClickTimer, &QTimer::timeout, this, [this, bt2]() {
        if (p && p->mediaPlayer()) {
            bt2->click();
        }
    });

    //时间标签
    QLabel *timelab = new QLabel("00:00/00:00");
    timelab->setStyleSheet("QLabel {"
                           "color: white;"    // 设置标签的字体颜色为白色
                           "font: bold;"
                           "}");

    //音量按钮
    volumeBtn = new QPushButton(this);
    volumeBtn->setFixedSize(30, 30);
    volumeBtn->setIcon(QIcon(":/playctrlBar/audio_open.svg"));
    volumeBtn->setIconSize(QSize(24, 24));
    volumeBtn->setFlat(true); // 去除边框

    // 音量滑块（垂直方向）
    vslider = new QSlider(Qt::Vertical, this);
    vslider->setRange(0, 100);//设置范围
    vslider->setValue(30); // 默认音量
    vslider->setFixedHeight(180);
    vslider->setFixedWidth(45);   // 显式设置滑块宽度（使其更宽）
    vslider->setStyleSheet(
                "QSlider::groove:vertical {"
                "    background: #252a31;"
                "    width: 6px;"
                "    margin: 8px 0;"
                "    border-radius: 3px;"
                "}"
                "QSlider::sub-page:vertical {"
                "    background: #3b424c;"
                "    width: 6px;"
                "    border-radius: 3px;"
                "}"
                "QSlider::add-page:vertical {"
                "    background: #1598e8;"
                "    width: 6px;"
                "    border-radius: 3px;"
                "}"
                "QSlider::handle:vertical {"
                "    background: #f5f7fa;"
                "    border: 2px solid #1598e8;"
                "    height: 14px;"
                "    width: 14px;"
                "    margin: -5px -4px;"
                "    border-radius: 7px;"
                "}"
                "QSlider::handle:vertical:hover {"
                "    background: white;"
                "    border-color: #65c4ff;"
                "}");

    // 音量弹出窗口
    volumePopup = new QWidget(this);
    volumePopup->setFixedSize(vslider->width() -2, vslider->height() -2); // 只比滑块大一点点
    volumePopup->setStyleSheet("background-color: rgba(50, 50, 50, 200); border-radius: 6px;");
    volumePopup->setWindowFlags(Qt::Popup | Qt::FramelessWindowHint);
    volumePopup->setAttribute(Qt::WA_TranslucentBackground);

    QVBoxLayout *volumeLayout = new QVBoxLayout(volumePopup);
    // volumeLayout->setContentsMargins(5, 10, 5, 10);
    volumeLayout->setContentsMargins(0, 0, 0, 0); // 无内边距
    volumeLayout->setSpacing(0); // 无间距

    volumeLayout->addWidget(vslider);
    volumePopup->hide();


    QSlider *pslider = new QSlider(Qt::Horizontal,this);
    pslider->setValue(0);
    pslider->setRange(0, 1000);
    pslider->setEnabled(false);
    pslider->setObjectName("progressSlider");
    // 设置进度条样式
    pslider->setStyleSheet(
                "QSlider::groove:horizontal {"
                "    background: transparent;"
                "    height: 6px;"
                "    border-radius: 3px;"
                "}"
                "QSlider::sub-page:horizontal {"
                "    background: #808080;"
                "    border-radius: 3px;"
                "}"
                "QSlider::add-page:horizontal {"
                "    background: rgba(255, 255, 255, 0.3);"
                "    border-radius: 3px;"
                "}"
                "QSlider::handle:horizontal {"
                "    background: white;"
                "    width: 16px;"
                "    height: 16px;"
                "    margin: -5px 0;"
                "    border-radius: 8px;"
                "}"
                );

    // 初始化播放列表相关
    m_playlistVisible = false;
    m_playlistWidget = new QListWidget(this);
    m_playlistWidget->setFixedWidth(200); // 设置播放列表宽度
    m_playlistWidget->setIconSize(QSize(18, 18));
    m_playlistWidget->setStyleSheet(
                "QListWidget { background-color: rgba(0, 0, 0, 180); color: white; }"
                "QListWidget::item { padding: 5px 4px; }"
                "QListWidget::item:selected { background-color: rgba(90, 90, 90, 220); }");
    m_playlistWidget->hide(); // 初始隐藏

    // 切换播放列表显示的按钮
    m_togglePlaylistBtn = new QPushButton(this);
    m_togglePlaylistBtn->setIcon(QIcon(":/playctrlBar/effect.svg"));
    m_togglePlaylistBtn->setStyleSheet("QPushButton { background-color: transparent; color: white; border: none; }");

    m_sidePlaylistOverlay = new QWidget(this, Qt::Tool | Qt::FramelessWindowHint);
    m_sidePlaylistOverlay->setAttribute(Qt::WA_TranslucentBackground);
    m_sidePlaylistOverlay->setAttribute(Qt::WA_ShowWithoutActivating);
    m_sidePlaylistOverlay->setAttribute(Qt::WA_TransparentForMouseEvents, false);
    m_sidePlaylistOverlay->setFixedSize(SidePlaylistClickGuard::hotZoneWidth(),
                                        SidePlaylistClickGuard::hotZoneHeight());
    m_sidePlaylistOverlay->setStyleSheet("QWidget { background: transparent; }");

    m_sidePlaylistToggleBtn = new QPushButton("<", m_sidePlaylistOverlay);
    m_sidePlaylistToggleBtn->setFixedSize(SidePlaylistClickGuard::hotZoneWidth(),
                                          SidePlaylistClickGuard::hotZoneHeight());
    m_sidePlaylistToggleBtn->setFlat(true);
    m_sidePlaylistToggleBtn->setCursor(Qt::PointingHandCursor);
    m_sidePlaylistToggleBtn->setStyleSheet(
                "QPushButton {"
                " background: transparent;"
                " color: white;"
                " border: 0px;"
                " padding-right: 10px;"
                " text-align: right;"
                " font-size: 18px;"
                "}");
    m_sidePlaylistToggleBtn->setGeometry(m_sidePlaylistOverlay->rect());

    QHBoxLayout *mainhlayout = new QHBoxLayout;
    mainhlayout->addWidget(m_videoWidget,1);
    mainhlayout->addWidget(m_playlistWidget);

    // 循环模式按钮
    m_loopBtn = new QPushButton("列表循环", this);
    m_loopBtn->setFixedWidth(60);
    m_loopBtn->setStyleSheet("QPushButton { background-color: transparent; color: white; border: none; font: bold; }");

    // 倍速按钮
    m_speedBtn = new QPushButton("1.0x", this);
    m_speedBtn->setFixedWidth(50);
    m_speedBtn->setStyleSheet("QPushButton { background-color: transparent; color: white; border: none; font: bold; }");

    // 让视频区域也能触发右键菜单
    m_videoWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_videoWidget, &QWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
        QPoint globalPos = m_videoWidget->mapToGlobal(pos);
        QPoint widgetPos = this->mapFromGlobal(globalPos);
        emit customContextMenuRequested(widgetPos);
    });

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    QHBoxLayout *hlayout1 = new QHBoxLayout;

    hlayout1->addSpacing(10);
    hlayout1->addWidget(timelab);//时间标签
    hlayout1->addStretch();
    hlayout1->addWidget(bt4);//停止
    hlayout1->addWidget(bt5);//上一个
    hlayout1->addWidget(bt2);//播放/暂停
    hlayout1->addWidget(bt6);//下一个
    hlayout1->addWidget(volumeBtn);//音量进度
    hlayout1->addStretch();
    hlayout1->addWidget(m_speedBtn);//倍速按钮
    hlayout1->addSpacing(10);
    hlayout1->addWidget(m_loopBtn);//播放模式
    hlayout1->addSpacing(10);
    hlayout1->addWidget(m_togglePlaylistBtn);//播放列表
    hlayout1->addSpacing(10);
    hlayout1->addWidget(bt7);//全屏按钮
    hlayout1->addSpacing(10);

    //整体布局
    m_titleBar = new QWidget(this);
    QVBoxLayout *titleLayout = new QVBoxLayout(m_titleBar);
    titleLayout->setContentsMargins(0, 0, 0, 0);
    titleLayout->setSpacing(0);
    titleLayout->addLayout(hlayout2);
    titleLayout->addWidget(line);

    m_controlBar = new QWidget(this);
    QVBoxLayout *controlLayout = new QVBoxLayout(m_controlBar);
    controlLayout->setContentsMargins(0, 0, 0, 0);
    controlLayout->setSpacing(0);
    controlLayout->addWidget(pslider);
    controlLayout->addLayout(hlayout1);

    vlayout->addWidget(m_titleBar);
    vlayout->setSpacing(0);
    vlayout->addLayout(mainhlayout,1);
    vlayout->addWidget(m_controlBar);

//==============================================================================================
    connect(bt1,&QPushButton::clicked,[=]{
        QStringList paths = QFileDialog::getOpenFileNames(this,
                                                          "",
                                                          "E:/QtTest/videos",
                                                          "(*.mp4)");

        if(!paths.isEmpty())
        {
            for(QString &path :paths)
            {
                path = QDir::toNativeSeparators(path);
            }
        }else{
            return;
        }

        // 保存文件列表并开始播放第一个
        m_mediaList = paths;
        m_currentIndex = 0;
        p->setVideoWidget(m_videoWidget);

        p->open(m_videoWidget, m_mediaList[m_currentIndex]);
        //设置音量默认值
        p->setVolume(p->getcurrvl(vslider->value()));


        pslider->setEnabled(true);
        SetTimer(NULL, 1, 300, TimeProc);
        //        vslider->setEnabled(true);

        bt1->hide();
        updatePlaylist();

    });

    // 标题栏控制窗口
    connect(btf, &QPushButton::clicked, this, [this]() {
        if (isMaximized())
            showNormal();
        else
            showMaximized();
    });
//    connect(btc, &QPushButton::clicked, this, &QWidget::close);
    connect(btr, &QPushButton::clicked, this, &QWidget::showMinimized);


    //功能按钮
    connect(bt2, &QPushButton::clicked, this, [this]() {
        if (!p || !p->mediaPlayer()) {
            return;
        }

        if (p->isPlaying()) {
            m_pauseOverlay->show();
            m_pauseOverlay->raise();
        } else {
            m_pauseOverlay->hide();
        }
    });
    connect(bt2, &QPushButton::clicked, p, &VLCkits::play);
    connect(bt4, &QPushButton::clicked, this, [this]() {
        m_pauseOverlay->hide();
    });
    connect(bt4, &QPushButton::clicked, p, &VLCkits::stop);
    connect(bt4, &QPushButton::clicked, this, [this]() {
        updatePlaylist();
    });
    connect(bt5, &QPushButton::clicked, this, &VLCWidget::playPrevious);  // 上一个
    connect(bt6, &QPushButton::clicked, this, &VLCWidget::playNext);      // 下一个
    connect(bt7, &QPushButton::clicked, this, &VLCWidget::toggleFullscreen);//全屏

    // 倍速按钮点击弹出菜单
    connect(m_speedBtn, &QPushButton::clicked, this, [this]() {
        QMenu menu;
        menu.setStyleSheet("QMenu { background-color: #333; color: white; border: 1px solid #666; }"
                           "QMenu::item { padding: 5px 25px; }"
                           "QMenu::item:selected { background-color: #666; }");

        float speeds[] = {0.5f, 1.0f, 1.5f, 2.0f};
        for (float spd : speeds) {
            QAction *action = menu.addAction(QString("%1x").arg(spd, 0, 'f', 1));
            action->setCheckable(true);
            action->setChecked(qFuzzyCompare(m_currentSpeed, spd));
            connect(action, &QAction::triggered, this, [this, spd]() {
                m_currentSpeed = spd;
                p->setRate(spd);
                m_speedBtn->setText(QString("%1x").arg(spd, 0, 'f', 1));
            });
        }

        QPoint pos = m_speedBtn->mapToGlobal(QPoint(0, -menu.sizeHint().height()));
        menu.exec(pos);
    });

    // 循环模式按钮点击弹出菜单
    connect(m_loopBtn, &QPushButton::clicked, this, [this]() {
        QMenu menu;
        menu.setStyleSheet("QMenu { background-color: #333; color: white; border: 1px solid #666; }"
                           "QMenu::item { padding: 5px 25px; }"
                           "QMenu::item:selected { background-color: #666; }");

        struct { VLCkits::LoopMode mode; const char *text; } modes[] = {
            {VLCkits::NoLoop,  "不循环"},
            {VLCkits::LoopOne, "单曲循环"},
            {VLCkits::LoopAll, "列表循环"},
            {VLCkits::Random,  "随机播放"},
        };
        for (auto &m : modes) {
            QAction *action = menu.addAction(m.text);
            action->setCheckable(true);
            action->setChecked(m_currentLoopMode == m.mode);
            connect(action, &QAction::triggered, this, [this, mode = m.mode]() {
                setLoopMode(mode);
            });
        }

        QPoint pos = m_loopBtn->mapToGlobal(QPoint(0, -menu.sizeHint().height()));
        menu.exec(pos);
    });

    //音量
    connect(vslider, &QSlider::valueChanged, p, &VLCkits::setVolume);
    connect(volumeBtn, &QPushButton::clicked, this, [this]() {
        const QPoint pos = volumeBtn->mapToGlobal(
                    QPoint((volumeBtn->width() - volumePopup->width()) / 2,
                           -volumePopup->height() - 4));
        volumePopup->move(pos);
        volumePopup->show();
        vslider->setFocus();
    });

    // 连接 VLCkits 的信号
    connect(p, &VLCkits::sigTimeSliderPos, pslider, &QSlider::setValue);
    connect(p, &VLCkits::sigTimeSliderPos, this, [this](int) {
        if (p->isPlaying()) {
            m_pauseOverlay->hide();
        }
    });
    connect(p, &VLCkits::sigTimeText, timelab, &QLabel::setText);
    connect(p, &VLCkits::sigVolumeSliderPos, vslider, &QSlider::setValue);

    // 连接媒体结束信号
    connect(p, &VLCkits::mediaEndReached, this, &VLCWidget::onMediaEndReached);

    //进度条
    connect(pslider, &QSlider::sliderPressed, [=]() {
        p->setUserSeeking(true);
        p->pauseTimer(); // 增加一个暂停定时器的接口
    });
    connect(pslider, &QSlider::sliderReleased, [=]() {
        p->setUserSeeking(false);
        p->setPosition(pslider->value());
        p->resumeTimer(); // 恢复定时器
    });

    // 连接播放列表按钮的信号
    connect(m_togglePlaylistBtn, &QPushButton::clicked, this, &VLCWidget::togglePlaylistVisibility);
    connect(m_sidePlaylistToggleBtn, &QPushButton::clicked, this, &VLCWidget::togglePlaylistVisibility);
    // 连接播放列表的双击信号
    connect(m_playlistWidget, &QListWidget::itemDoubleClicked, this, &VLCWidget::onPlaylistItemDoubleClicked);

    // 添加点击功能（例如显示关于对话框）
    connect(titlog, &QPushButton::clicked, this, [](){
        QMessageBox aboutBox;
        aboutBox.setWindowTitle("关于播放器");
        aboutBox.setText("<p style='font-size: 12pt; line-height: 150%;'>"
                         "<b>千纸鹤播放器</b><br>"
                         "版本: v1.0<br>"
                         "© 2025-08-13 <br><br>"
                         "<span style='color:#999; font-size: 9pt;'>开发技术: Qt VLC框架</span>"
                         "</p>");

        // 设置对话框样式
        aboutBox.setStyleSheet(
            "QMessageBox {"
            "   background-color: #202020;"  // 深灰背景
            "}"
            "QLabel {"
            "   color: #fff;"    // 白色文本
            "   margin: 15px;"   // 增加内容边距
            "}"
            "QPushButton {"
            "   background-color: #333;"
            "   color: white;"
            "   border: 1px solid #555;"
            "   border-radius: 4px;"
            "   padding: 5px 15px;"
            "   min-width: 80px;"
            "}"
            "QPushButton:hover {"
            "   background-color: #444;"
            "}"
        );

        aboutBox.exec();
    });

//==============================================================================================

//右键菜单栏-------------------------------------------------------------------------------------
    this->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(this, &QWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
        QMenu menu;
        menu.addAction("打开文件", this, &VLCWidget::openFile);
        menu.addAction("显示播放列表", this, &VLCWidget::showPlaylist);
        menu.addAction("清空播放列表", this, [this]() {
            m_mediaList.clear();
            m_currentIndex = -1;
            updatePlaylist();
            bt1->show();
            p->stop();
        });
        menu.addAction("上一个", this, &VLCWidget::playPrevious);
        menu.addAction("下一个", this, &VLCWidget::playNext);
        menu.addAction("全屏", this, &VLCWidget::toggleFullscreen);
        menu.addAction("关闭", this, &QWidget::close);

        // 添加循环模式菜单
        QMenu *loopMenu = menu.addMenu("循环模式");
        QAction *noLoopAction = loopMenu->addAction("不循环");
        QAction *loopOneAction = loopMenu->addAction("单曲循环");
        QAction *loopAllAction = loopMenu->addAction("列表循环");
        QAction *randomAction = loopMenu->addAction("随机播放");
        // 设置当前选中状态
        noLoopAction->setCheckable(true);
        loopOneAction->setCheckable(true);
        loopAllAction->setCheckable(true);
        randomAction->setCheckable(true);
        noLoopAction->setChecked(m_currentLoopMode == VLCkits::NoLoop);
        loopOneAction->setChecked(m_currentLoopMode == VLCkits::LoopOne);
        loopAllAction->setChecked(m_currentLoopMode == VLCkits::LoopAll);
        randomAction->setChecked(m_currentLoopMode == VLCkits::Random);

        // 连接循环模式设置
        connect(noLoopAction, &QAction::triggered, this, [this]() {
            setLoopMode(VLCkits::NoLoop);
        });
        connect(loopOneAction, &QAction::triggered, this, [this]() {
            setLoopMode(VLCkits::LoopOne);
        });
        connect(loopAllAction, &QAction::triggered, this, [this]() {
            setLoopMode(VLCkits::LoopAll);
        });
        connect(randomAction, &QAction::triggered, this, [this]() {
            setLoopMode(VLCkits::Random);
        });

        // 添加播放速度子菜单
        QMenu *speedMenu = menu.addMenu("播放速度");
        float speeds[] = {0.5f, 1.0f, 1.5f, 2.0f};
        for (float spd : speeds) {
            QAction *spdAction = speedMenu->addAction(QString("%1x").arg(spd, 0, 'f', 1));
            spdAction->setCheckable(true);
            spdAction->setChecked(qFuzzyCompare(m_currentSpeed, spd));
            connect(spdAction, &QAction::triggered, this, [this, spd]() {
                m_currentSpeed = spd;
                p->setRate(spd);
                m_speedBtn->setText(QString("%1x").arg(spd, 0, 'f', 1));
            });
        }


//        QAction *deleteAction = menu.addAction("删除");

//        // 如果没有选中项，禁用删除选项
//        if (m_playlistWidget->selectedItems().isEmpty()) {
//            deleteAction->setEnabled(false);
//        }

//        if (menu.exec(m_playlistWidget->mapToGlobal(pos)) == deleteAction) {
//            deleteSelectedItems();
//        }



        QString styleSheet = "QMenu {"
                             "background-color: #333;"
                             "color: white;"
                             "border: 1px solid #666;"
                             "}"
                             "QMenu::item {"
                             "padding: 5px 25px;"
                             "}"
                             "QMenu::item:selected {"
                             "background-color: #666;"
                             "}";
        menu.setStyleSheet(styleSheet);

        menu.exec(mapToGlobal(pos));
    });


    // 为播放列表添加上下文菜单
    m_playlistWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_playlistWidget, &QListWidget::customContextMenuRequested,
            this, [this](const QPoint &pos) {
        QMenu menu;
        menu.setStyleSheet(
            "QMenu {"
            "   background-color: #333;"
            "   color: white;"
            "   border: 1px solid #555;"
            "   border-radius: 3px;"
            "}"
            "QMenu::item {"
            "   padding: 6px 20px;"
            "}"
            "QMenu::item:selected {"
            "   background-color: #555;"
            "}"
        );

        QAction *deleteAction = menu.addAction("删除");
        menu.addAction("添加", this, &VLCWidget::openFile);

        // 如果没有选中项，禁用删除选项
        if (m_playlistWidget->selectedItems().isEmpty()) {
            deleteAction->setEnabled(false);
        }

        if (menu.exec(m_playlistWidget->mapToGlobal(pos)) == deleteAction) {
            deleteSelectedItems();
        }
    });


//----------------------------------------------------------------------------------------------

    pslider->installEventFilter(this);//进度条点击跳转
    vslider->installEventFilter(this);//音量条点击定位

    loadPlaylist();//加载播放列表

//----------------------------------------------------------------------------------------------

    connect(btc, &QPushButton::clicked, this, [this]() {
        // 创建自定义对话框
        QDialog dialog(this);
        dialog.setWindowFlags(dialog.windowFlags() | Qt::FramelessWindowHint); // 无边框
        dialog.setAttribute(Qt::WA_TranslucentBackground); // 透明背景
        dialog.setFixedSize(300, 150);

        // 主容器（用于实现圆角和阴影）
        QWidget *container = new QWidget(&dialog);
        container->setStyleSheet(
            "QWidget {"
            "   background-color: #333;"
            "   border: 1px solid #555;"
            "   border-radius: 10px;"
            "}"
        );

//        // 添加阴影效果
//        QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
//        shadow->setBlurRadius(15);
//        shadow->setColor(QColor(0, 0, 0, 150));
//        shadow->setOffset(0, 0);
//        container->setGraphicsEffect(shadow);

        QVBoxLayout *dialogLayout = new QVBoxLayout(&dialog);
        dialogLayout->addWidget(container);
        dialogLayout->setContentsMargins(15, 15, 15, 15); // 添加边距实现阴影效果

        // 容器内部布局
        QVBoxLayout *layout = new QVBoxLayout(container);
        layout->setContentsMargins(20, 20, 20, 20);
        layout->setSpacing(15);

        // 添加内容
        QHBoxLayout *messageLayout = new QHBoxLayout();
        QLabel *iconLabel = new QLabel();

        // 使用标准警告图标
        QPixmap warningIcon = style()->standardPixmap(QStyle::SP_MessageBoxWarning);
        iconLabel->setPixmap(warningIcon.scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation));

        messageLayout->addWidget(iconLabel);

        QLabel *textLabel = new QLabel("确定要退出程序吗？");
        textLabel->setStyleSheet("QLabel { color: white; font-size: 14px; font-weight: bold; }");
        messageLayout->addWidget(textLabel, 1); // 文本标签占据剩余空间
        messageLayout->setSpacing(15);

        layout->addLayout(messageLayout);

        // 添加按钮
        QHBoxLayout *buttonLayout = new QHBoxLayout();
        QPushButton *cancelButton = new QPushButton("取消");
        QPushButton *confirmButton = new QPushButton("确认");

        cancelButton->setFixedSize(80, 30);
        confirmButton->setFixedSize(80, 30);

        cancelButton->setStyleSheet(
            "QPushButton {"
            "   background-color: #444;"
            "   color: white;"
            "   border: 1px solid #555;"
            "   border-radius: 4px;"
            "}"
            "QPushButton:hover {"
            "   background-color: #555;"
            "}"
        );

        confirmButton->setStyleSheet(
            "QPushButton {"
            "   background-color: #d9534f;" // 红色按钮
            "   color: white;"
            "   border: 1px solid #d43f3a;"
            "   border-radius: 4px;"
            "}"
            "QPushButton:hover {"
            "   background-color: #c9302c;"
            "}"
        );

        buttonLayout->addStretch();
        buttonLayout->addWidget(cancelButton);
        buttonLayout->addSpacing(10);
        buttonLayout->addWidget(confirmButton);
        buttonLayout->addStretch();

        layout->addLayout(buttonLayout);

        // 连接按钮信号
        connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
        connect(confirmButton, &QPushButton::clicked, &dialog, &QDialog::accept);

        // 设置回车键触发确认按钮
        confirmButton->setDefault(true);

        // 显示对话框并等待用户选择
        if (dialog.exec() == QDialog::Accepted) {
            // 用户点击确认，关闭程序
            this->close();
        }
    });


}

VLCWidget::~VLCWidget()
{

}

void VLCWidget::moveEvent(QMoveEvent *event)
{
    CFramelessWidget::moveEvent(event);
    updateSidePlaylistToggleButton();
}

void VLCWidget::showEvent(QShowEvent *event)
{
    CFramelessWidget::showEvent(event);

    QTimer::singleShot(0, this, [this]() {
        if (!isFullScreen()) {
            restorePlaylistUi();
        }
    });
}

void VLCWidget::hideEvent(QHideEvent *event)
{
    if (m_sidePlaylistOverlay) {
        m_sidePlaylistClickGuard.reset();
        m_sidePlaylistOverlay->hide();
    }
    CFramelessWidget::hideEvent(event);
}

//鼠标双击进入全屏
void VLCWidget::mouseDoubleClickEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    if(this->isFullScreen()) {
        m_hideTimer->stop();
        setCursor(Qt::ArrowCursor);
        this->showNormal();
        m_titleBar->show();
        m_controlBar->show();
        restorePlaylistUi();
    } else{
        this->showFullScreen();
        m_titleBar->hide();
        m_controlBar->hide();
        m_playlistWidget->hide();
        m_sidePlaylistOverlay->hide();
        m_fullscreenEnterTime.start();
        m_hideTimer->start();
    }
}

//esc退出全屏
void VLCWidget::keyPressEvent(QKeyEvent *event)
{
    if(event->key() == Qt::Key_Escape) {
        m_hideTimer->stop();
        setCursor(Qt::ArrowCursor);
        this->showNormal();
        m_titleBar->show();
        m_controlBar->show();
        restorePlaylistUi();
    }
}

BOOL CALLBACK EnumVLC(HWND hwnd, LPARAM lParam)
{
    Q_UNUSED(lParam);
    TCHAR  szTitle[1024];

    int nLen = GetWindowText(hwnd, szTitle, 1024);
    if(nLen > 0)
    {
        EnableWindow(hwnd, FALSE);
        KillTimer(NULL, 1);
    }
    return TRUE;
}

void CALLBACK TimeProc(HWND hwnd,UINT msg, UINT_PTR id, DWORD time)
{
    Q_UNUSED(hwnd);
    Q_UNUSED(msg);
    Q_UNUSED(id);
    Q_UNUSED(time);
    HWND vlcHwnd = FindWindowEx(NULL,NULL,NULL, L"天空是蔚蓝色");

    if(vlcHwnd)
    {
        EnumChildWindows(vlcHwnd,EnumVLC ,NULL);
    }
}

//鼠标悬停音量按钮
bool VLCWidget::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == m_videoWidget) {
        const bool isVideoMouseEvent = event->type() == QEvent::MouseButtonPress
                || event->type() == QEvent::MouseMove
                || event->type() == QEvent::MouseButtonDblClick
                || event->type() == QEvent::MouseButtonRelease;

        if (isVideoMouseEvent && m_sidePlaylistOverlay
                && m_sidePlaylistOverlay->isVisible()) {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            const bool insideHotZone = m_sidePlaylistOverlay->frameGeometry()
                    .contains(mouseEvent->globalPos());
            const SidePlaylistClickGuard::Decision decision =
                    m_sidePlaylistClickGuard.route(event->type(), mouseEvent->button(),
                                                   insideHotZone);

            if (decision.consume) {
                m_videoClickTimer->stop();
                m_ignoreNextVideoRelease = false;
                m_videoPressActive = false;
                m_videoDragged = false;

                if (decision.togglePlaylist) {
                    m_sidePlaylistToggleBtn->click();
                }
                return true;
            }
        }

        if (event->type() == QEvent::MouseButtonPress) {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::LeftButton) {
                m_videoPressGlobalPos = mouseEvent->globalPos();
                m_videoPressActive = true;
                m_videoDragged = false;
            }
        } else if (event->type() == QEvent::MouseMove) {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            if (m_videoPressActive && (mouseEvent->buttons() & Qt::LeftButton)
                    && (mouseEvent->globalPos() - m_videoPressGlobalPos).manhattanLength()
                       >= QApplication::startDragDistance()) {
                m_videoDragged = true;
            }
        } else if (event->type() == QEvent::MouseButtonDblClick) {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::LeftButton) {
                m_videoClickTimer->stop();
                m_ignoreNextVideoRelease = true;
                m_videoPressActive = false;
                m_videoDragged = false;
            }
        } else if (event->type() == QEvent::MouseButtonRelease) {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::LeftButton) {
                const bool isClick = m_videoPressActive && !m_videoDragged
                        && (mouseEvent->globalPos() - m_videoPressGlobalPos).manhattanLength()
                           < QApplication::startDragDistance();
                m_videoPressActive = false;
                m_videoDragged = false;

                if (m_ignoreNextVideoRelease) {
                    m_ignoreNextVideoRelease = false;
                } else if (isClick && p && p->mediaPlayer()) {
                    m_videoClickTimer->start();
                }
            }
        }
    }

    // 点击音量条时直接跳转到对应音量
    if (obj == vslider && event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            const int value = QStyle::sliderValueFromPosition(
                        vslider->minimum(), vslider->maximum(),
                        vslider->height() - mouseEvent->y(), vslider->height());
            vslider->setValue(value);
            return false; // 让 QSlider 继续处理按下事件，支持拖动手柄
        }
    }

    // 进度条点击跳转
    if (obj->objectName() == "progressSlider" && event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        QSlider *slider = qobject_cast<QSlider*>(obj);
        if (slider && slider->isEnabled() && mouseEvent->button() == Qt::LeftButton) {
            int value = QStyle::sliderValueFromPosition(
                slider->minimum(), slider->maximum(),
                mouseEvent->x(), slider->width());
            slider->setValue(value);
            p->setPosition(value);
            return false;
        }
    }

    return QWidget::eventFilter(obj, event);
}


void VLCWidget::updateCurrentFileName()
{
    if (m_currentIndex >= 0 && m_currentIndex < m_mediaList.size()) {
        QFileInfo info(m_mediaList[m_currentIndex]);
    }
}

//打开文件按钮位于中心
void VLCWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    // 确保 m_videoWidget 和 bt1 存在
    if (m_videoWidget && bt1) {
        // 计算 m_videoWidget 在父窗口中的全局位置和大小
        QRect videoRect = m_videoWidget->geometry();

        int btnX = videoRect.x() + (videoRect.width() - bt1->width()) / 2;
        int btnY = videoRect.y() + (videoRect.height() - bt1->height()) / 2;

        bt1->move(btnX, btnY);
    }

    if (m_videoWidget && m_pauseOverlay) {
        const int overlayX = (m_videoWidget->width() - m_pauseOverlay->width()) / 2;
        const int overlayY = (m_videoWidget->height() - m_pauseOverlay->height()) / 2;
        m_pauseOverlay->move(overlayX, overlayY);
    }

    updateSidePlaylistToggleButton();
}

void VLCWidget::toggleFullscreen()
{
    if (this->isFullScreen()) {
        m_hideTimer->stop();
        setCursor(Qt::ArrowCursor);
        this->showNormal();
        m_titleBar->show();
        m_controlBar->show();
        restorePlaylistUi();
    } else {
        this->showFullScreen();
        m_titleBar->hide();
        m_controlBar->hide();
        m_playlistWidget->hide();
        m_sidePlaylistOverlay->hide();
        m_fullscreenEnterTime.start();
        m_hideTimer->start();
    }
}

//-----------------------------------------------------------------------------
// 切换播放列表可见性
void VLCWidget::togglePlaylistVisibility()
{
    m_playlistVisible = !m_playlistVisible;
    m_playlistWidget->setVisible(m_playlistVisible);
    QTimer::singleShot(0, this, [this]() {
        updateSidePlaylistToggleButton();
    });
}

void VLCWidget::updateSidePlaylistToggleButton()
{
    if (!m_sidePlaylistOverlay || !m_sidePlaylistToggleBtn || !m_videoWidget) {
        return;
    }

    m_sidePlaylistToggleBtn->setText(m_playlistVisible ? ">" : "<");
    m_sidePlaylistToggleBtn->setToolTip(m_playlistVisible ? "收起播放列表" : "打开播放列表");

    const int x = m_videoWidget->width() - m_sidePlaylistOverlay->width();
    const int y = (m_videoWidget->height() - m_sidePlaylistToggleBtn->height()) / 2;
    m_sidePlaylistOverlay->move(m_videoWidget->mapToGlobal(QPoint(x, y)));
    m_sidePlaylistOverlay->raise();
}

void VLCWidget::restorePlaylistUi()
{
    if (m_playlistVisible) {
        m_playlistWidget->show();
    }
    updateSidePlaylistToggleButton();
    if (isVisible() && !isMinimized()) {
        m_sidePlaylistOverlay->show();
        m_sidePlaylistOverlay->raise();
    }
}

// 双击播放列表项处理
void VLCWidget::onPlaylistItemDoubleClicked(QListWidgetItem *item)
{
    int row = m_playlistWidget->row(item);
    if (row >= 0 && row < m_mediaList.size()) {
        m_currentIndex = row;
        p->open(m_videoWidget, m_mediaList[m_currentIndex]);
        updateCurrentFileName();
        bt1->hide();
        updatePlaylist();
    }
}

// 更新播放列表显示
void VLCWidget::updatePlaylist()
{
    QStringList selectedPaths;
    for (QListWidgetItem *selectedItem : m_playlistWidget->selectedItems()) {
        const QString path = selectedItem->data(Qt::UserRole).toString();
        if (!path.isEmpty()) {
            selectedPaths.append(path);
        }
    }

    m_playlistWidget->clear();

    bool hasActiveMedia = false;
    if (p && p->mediaPlayer()) {
        const libvlc_state_t state = libvlc_media_player_get_state(p->mediaPlayer());
        hasActiveMedia = state != libvlc_Stopped
                && state != libvlc_Ended
                && state != libvlc_Error;
    }

    QListWidgetItem *currentPlaybackItem = nullptr;

    for (int i = 0; i < m_mediaList.size(); ++i) {
        QFileInfo fileInfo(m_mediaList[i]);
        QString displayText = QString("%1. %2").arg(i + 1).arg(fileInfo.fileName());

        QListWidgetItem *item = new QListWidgetItem(displayText);
        item->setData(Qt::UserRole, m_mediaList[i]);
        item->setToolTip(m_mediaList[i]);

        if (hasActiveMedia && i == m_currentIndex) {
            QFont currentFont = item->font();
            currentFont.setBold(true);
            item->setFont(currentFont);
            item->setIcon(QIcon(":/playctrlBar/play.svg"));
            item->setBackground(QColor(35, 92, 132, 220));
            item->setForeground(Qt::white);
            currentPlaybackItem = item;
        }

        m_playlistWidget->addItem(item);

        if (selectedPaths.contains(m_mediaList[i])) {
            item->setSelected(true);
        }
    }

    if (currentPlaybackItem) {
        m_playlistWidget->scrollToItem(currentPlaybackItem,
                                       QAbstractItemView::PositionAtCenter);
    }

    // 保存播放列表到文件
    savePlaylist();
}

//void VLCWidget::updatePlaylist()
//{
//    m_playlistWidget->clear();

//    // 获取当前选中的索引（在清除之前）
//    QList<int> selectedIndexes;
//    for (QListWidgetItem *item : m_playlistWidget->selectedItems()) {
//        selectedIndexes.append(m_playlistWidget->row(item));
//    }

//    for (int i = 0; i < m_mediaList.size(); ++i) {
//        QFileInfo fileInfo(m_mediaList[i]);
//        QString displayText = QString("%1. %2").arg(i + 1).arg(fileInfo.fileName());

//        QListWidgetItem *item = new QListWidgetItem(displayText);

//        // 设置当前播放项的高亮（使用深灰色）
//        if (i == m_currentIndex) {
//            item->setBackground(QColor(70, 70, 70, 200));
//        }

//        // 设置选中项的高亮（使用蓝色）
//        if (selectedIndexes.contains(i)) {
//            item->setBackground(QColor(65, 105, 225, 200)); // 皇家蓝色
//        }

//        m_playlistWidget->addItem(item);
//    }

//    // 重新应用选择状态
//    for (int index : selectedIndexes) {
//        if (index < m_playlistWidget->count()) {
//            m_playlistWidget->item(index)->setSelected(true);
//        }
//    }

//    // 保存播放列表到文件
//    savePlaylist();
//}




// 保存播放列表到文件
void VLCWidget::savePlaylist()
{
    QFile file("playlist.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        for (const QString &path : m_mediaList) {
            out << path << "\n";
        }
        file.close();
    }else{
        QFile::remove("playlst.txt");
    }
}

// 从文件加载播放列表
void VLCWidget::loadPlaylist()
{
    QFile file("playlist.txt");
    if (file.exists() && file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        m_mediaList.clear();
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString path = in.readLine();
            if (!path.isEmpty() && QFile::exists(path)) {
                m_mediaList.append(path);
            }
        }
        file.close();

        if (!m_mediaList.isEmpty()) {
            m_currentIndex = 0;
            updatePlaylist();
        }
    }
}

void VLCWidget::openFile()
{
    QStringList paths = QFileDialog::getOpenFileNames(this,
                                                      "",
                                                      "E:/QtTest/videos",
                                                      "(*.mp4)");
    if(!paths.isEmpty())
    {
        if(m_mediaList.isEmpty())
        {
            m_currentIndex = 0;
        }

        for(QString &path :paths)
        {
            path = QDir::toNativeSeparators(path);
            // 添加到播放列表（如果不存在）
            if (!m_mediaList.contains(path)) {
                m_mediaList.append(path);
            }
        }
                updatePlaylist();

        // 如果当前没有在播放，开始播放第一个文件
        if (!p->isPlaying() && !m_mediaList.isEmpty()) {
//            m_currentIndex = 0;
            p->setVideoWidget(m_videoWidget);
            p->open(m_videoWidget, m_mediaList[m_currentIndex]);
            p->setVolume(p->getcurrvl(vslider->value()));
            SetTimer(NULL, 1, 300, TimeProc);
            bt1->hide();
        }

        // 更新播放列表显示
        updatePlaylist();
    }
}

void VLCWidget::playPrevious()
{
    if (m_mediaList.isEmpty()){
        openFile();
        return;
    }

    switch (m_currentLoopMode) {
    case VLCkits::LoopOne:
        // 单曲循环：重新播放当前
        break;
    case VLCkits::Random: {
        int newIndex;
        do {
            newIndex = QRandomGenerator::global()->bounded(m_mediaList.size());
        } while (newIndex == m_currentIndex && m_mediaList.size() > 1);
        m_currentIndex = newIndex;
        break;
    }
    case VLCkits::NoLoop:
        if (m_currentIndex <= 0) return;
        m_currentIndex--;
        break;
    case VLCkits::LoopAll:
    default:
        m_currentIndex = (m_currentIndex - 1 + m_mediaList.size()) % m_mediaList.size();
        break;
    }

    p->open(m_videoWidget, m_mediaList[m_currentIndex]);
    updateCurrentFileName();
    updatePlaylist();
}

void VLCWidget::playNext()
{
    if (m_mediaList.isEmpty()){
        openFile();
        return;
    }

    switch (m_currentLoopMode) {
    case VLCkits::LoopOne:
        // 单曲循环：重新播放当前
        break;
    case VLCkits::Random: {
        int newIndex;
        do {
            newIndex = QRandomGenerator::global()->bounded(m_mediaList.size());
        } while (newIndex == m_currentIndex && m_mediaList.size() > 1);
        m_currentIndex = newIndex;
        break;
    }
    case VLCkits::NoLoop:
        if (m_currentIndex >= m_mediaList.size() - 1) return;
        m_currentIndex++;
        break;
    case VLCkits::LoopAll:
    default:
        m_currentIndex = (m_currentIndex + 1) % m_mediaList.size();
        break;
    }

    p->open(m_videoWidget, m_mediaList[m_currentIndex]);
    updateCurrentFileName();
    updatePlaylist();
}

void VLCWidget::showPlaylist()
{
    if (!m_playlistVisible) {
        togglePlaylistVisibility();
    }
}

void VLCWidget::closeEvent(QCloseEvent *event)
{
    m_sidePlaylistClickGuard.reset();
    m_sidePlaylistOverlay->hide();

    // 清空播放列表
    m_mediaList.clear();
    m_currentIndex = -1;

    // 保存空播放列表
    savePlaylist();

    // 停止播放
    if (p) {
        p->stop();
    }

    // 接受关闭事件
    event->accept();
}

void VLCWidget::onMediaEndReached()
{
    if (m_mediaList.isEmpty()) {
        return;
    }

    switch (m_currentLoopMode) {
    case VLCkits::LoopOne:
        // 单曲循环：重新播放当前视频
        p->open(m_videoWidget, m_mediaList[m_currentIndex]);
        updatePlaylist();
        break;

    case VLCkits::LoopAll:
        // 列表循环：播放下一个视频
        playNext();
        break;

    case VLCkits::NoLoop:
        // 不循环：停止播放
        p->stop();
        updatePlaylist();
        break;
    case VLCkits::Random:
        // 随机播放：随机选择一个视频
        if (m_mediaList.size() > 1) {
            int newIndex;
            do {
                newIndex = QRandomGenerator::global()->bounded(m_mediaList.size());
            } while (newIndex == m_currentIndex && m_mediaList.size() > 1);

            m_currentIndex = newIndex;
        }
        p->open(m_videoWidget, m_mediaList[m_currentIndex]);
        updatePlaylist();
        break;
    }
}

// 实现设置循环模式函数
void VLCWidget::setLoopMode(VLCkits::LoopMode mode)
{
    m_currentLoopMode = mode;
    p->setLoopMode(mode);

    updateLoopModeDisplay();
    // 更新状态栏显示当前循环模式
    // 这里可以添加状态栏更新代码
}

void VLCWidget::updateLoopModeDisplay()
{
    switch (m_currentLoopMode) {
    case VLCkits::NoLoop:
        m_loopBtn->setText("不循环");
        break;
    case VLCkits::LoopOne:
        m_loopBtn->setText("单曲循环");
        break;
    case VLCkits::LoopAll:
        m_loopBtn->setText("列表循环");
        break;
    case VLCkits::Random:
        m_loopBtn->setText("随机播放");
        break;
    }
}

// 删除选中视频文件
void VLCWidget::deleteSelectedItems()
{
    // 获取所有选中项
    QList<QListWidgetItem*> selectedItems = m_playlistWidget->selectedItems();
    if (selectedItems.isEmpty()) return;

    // 从后往前删除（避免索引变化导致问题）
    QList<int> indexes;
    for (QListWidgetItem *item : selectedItems) {
        indexes.append(m_playlistWidget->row(item));
    }

    // 排序索引（从大到小）
    std::sort(indexes.begin(), indexes.end(), std::greater<int>());

    // 记录删除前是否正在播放
    bool wasPlaying = (m_currentIndex >= 0) && p->isPlaying();
    int oldCurrentIndex = m_currentIndex;

    // 删除项
    for (int index : indexes) {
        // 如果删除的是当前播放项，停止播放
        if (index == m_currentIndex) {
            p->stop();
            m_currentIndex = -1;
        }

        // 从列表中移除
        m_mediaList.removeAt(index);

        // 调整当前播放索引
        if (m_currentIndex > index) {
            m_currentIndex--;
        }
    }

    // 更新播放列表显示
    updatePlaylist();

    // 如果播放列表为空，显示打开文件按钮
    if (m_mediaList.isEmpty()) {
        bt1->show();
        return; // 列表已空，直接返回
    }

    // 处理播放逻辑
    if (m_currentIndex == -1) {
        // 当前播放项被删除，需要选择新项播放
        if (oldCurrentIndex < m_mediaList.size()) {
            // 如果原位置后面还有文件，播放原位置的文件（即下一个文件）
            m_currentIndex = oldCurrentIndex;
        } else {
            // 如果删除的是最后一个，播放第一个
            m_currentIndex = 0;
        }
        p->open(m_videoWidget, m_mediaList[m_currentIndex]);
        updatePlaylist();

        // 恢复播放状态
        if (wasPlaying) {
            p->play();
        }
    }
    else if (wasPlaying) {
        // 确保播放没有被意外停止
        p->play();
    }
}
