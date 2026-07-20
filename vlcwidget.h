#ifndef VLCWIDGET_H
#define VLCWIDGET_H

#include <QWidget>

#include "vlckits.h"
#include "windows.h"
#include "cframelesswidget.h"
#include "sideplaylistclickguard.h"

#include <QPushButton>
#include <QEvent>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QSlider>
#include <QStringList>
#include <QLabel>
#include <QListWidget>
#include <QRandomGenerator>
#include <QPainter>
#include <QMessageBox>
#include <QElapsedTimer>
#include <QMoveEvent>
#include <QShowEvent>
#include <QHideEvent>


class VLCWidget : public CFramelessWidget
{
    Q_OBJECT

public:
    VLCWidget(QWidget *parent = nullptr);
    ~VLCWidget();

    void mouseDoubleClickEvent(QMouseEvent *event)override;
    void keyPressEvent(QKeyEvent *event)override;

    bool eventFilter(QObject *obj, QEvent *event) override;

    void playPrevious();
    void playNext();

    void resizeEvent(QResizeEvent *event) override;
    void moveEvent(QMoveEvent *event) override;
    void toggleFullscreen();

    void openFile();

//    void initLogo();

protected:
    void mousePressEvent(QMouseEvent *event) override {
        if(event->button() == Qt::LeftButton) {
            dragPosition = event->globalPos() - frameGeometry().topLeft();
            mousePressed = true;
        }
    }

    void mouseMoveEvent(QMouseEvent *event) override {
        if (this->isFullScreen()) {
            if (m_fullscreenEnterTime.elapsed() < 500) return;
            setCursor(Qt::ArrowCursor);
            m_titleBar->show();
            m_controlBar->show();
            restorePlaylistUi();
            m_hideTimer->start();
        } else if (mousePressed && (event->buttons() & Qt::LeftButton)) {
            move(event->globalPos() - dragPosition);
        }
    }

    void mouseReleaseEvent(QMouseEvent *event) override {
        Q_UNUSED(event);
        mousePressed = false;
    }

    void closeEvent(QCloseEvent *event) override;
    void showEvent(QShowEvent *event) override;
    void hideEvent(QHideEvent *event) override;


private slots:
    void showPlaylist(); // 显示播放列表
    void togglePlaylistVisibility(); // 切换播放列表可见性
    void onPlaylistItemDoubleClicked(QListWidgetItem *item); // 双击播放列表项

    void onMediaEndReached(); // 媒体播放结束处理

//    void deleteSelectedItems(); // 删除选中的播放列表项
    void deleteSelectedItems();

private:
    qint64 _durationSec = 0;

    QWidget *m_videoWidget;
    QLabel *m_pauseOverlay = nullptr;
    QTimer *m_videoClickTimer = nullptr;
    bool m_ignoreNextVideoRelease = false;
    QPoint m_videoPressGlobalPos;
    bool m_videoPressActive = false;
    bool m_videoDragged = false;
    VLCkits * p;

    UINT_PTR m_timerId;
    QWidget *volumePopup;
    QPushButton *volumeBtn;
    QSlider *vslider;

    QPushButton *bt1;
    QPushButton *bt7;
    QPushButton *m_minimizeBtn;
    QPushButton *m_maximizeBtn;
    QPushButton *m_closeBtn;

    QWidget *m_titleBar;    // 标题栏容器
    QWidget *m_controlBar;  // 底部控制栏容器

    QStringList m_mediaList;        // 存储文件路径列表
    int m_currentIndex = -1;        // 当前播放的索引

    void updateCurrentFileName();   // 更新显示当前文件名的函数

    bool mousePressed;
    QPoint dragPosition;

    // 播放列表相关
    QListWidget *m_playlistWidget; // 播放列表控件
    QPushButton *m_togglePlaylistBtn; // 切换播放列表按钮
    QWidget *m_sidePlaylistOverlay = nullptr; // 覆盖原生视频窗口的透明悬浮层
    QPushButton *m_sidePlaylistToggleBtn = nullptr; // 视频区右侧播放列表按钮
    SidePlaylistClickGuard m_sidePlaylistClickGuard;
    bool m_playlistVisible; // 播放列表是否可见
    void updatePlaylist(); // 更新播放列表显示
    void savePlaylist(); // 保存播放列表到文件
    void loadPlaylist(); // 从文件加载播放列表
    void updateSidePlaylistToggleButton();
    void restorePlaylistUi();

    VLCkits::LoopMode m_currentLoopMode = VLCkits::LoopAll; // 当前循环模式
    void setLoopMode(VLCkits::LoopMode mode); // 设置循环模式
    void updateLoopModeDisplay();//更新循环模式
    QPushButton *m_loopBtn;        // 循环模式按钮

    QPushButton *m_speedBtn;       // 倍速按钮
    float m_currentSpeed = 1.0f;   // 当前倍速值

    QTimer *m_hideTimer;           // 全屏自动隐藏定时器
    QElapsedTimer m_fullscreenEnterTime; // 进入全屏时刻，防抖用



};
#endif // VLCWIDGET_H
