#ifndef VLCKITS_H
#define VLCKITS_H

#include <QObject>

#include <QObject>
#include <vlc/vlc.h>
#include <QFileDialog>
#include <QTimer>
#include <QDebug>
#include <QThread>
#include <QPushButton>
#include <vector>
#include <QRandomGenerator>

class VLCkits : public QObject
{
    Q_OBJECT
public:
    explicit VLCkits(QObject *parent = nullptr);
    ~VLCkits();

    enum LoopMode {
           NoLoop,      // 不循环
           LoopOne,     // 单曲循环
           LoopAll,     // 列表循环
           Random       // 随机播放
       };

    void setLoopMode(LoopMode mode); // 设置循环模式
       LoopMode loopMode() const;       // 获取当前循环模式


    //基本功能
    void open(QWidget *m_videoWidget,QString path);//打开
    void play();//播放
    void pause();//暂停
    void stop();//停止
    void setVolume(int value);//设置音量
    void setPosition(int value);//设置进度
    void setRate(float rate);//设置倍速
    float getRate() const;//获取当前倍速

    //可以让外界访问私有数据成员
    libvlc_media_player_t * mediaPlayer() const { return _pmediaPlayer; }
    libvlc_time_t totaltime() const { return _totalSec; }

    void setUserSeeking(bool b) { _isUserSeeking = b; }
    bool getisUserSeeking() const { return _isUserSeeking; }

    int getcurrvl(int value)
    {
        currvl = value;
        return currvl;
    }

    //当需要修改UI界面的显示时，通过信号来触发，以下三个函数调用时就触发信号
    void setTimeSliderPos(int value);
    void setTimeText(const QString & str);
    void setVolumePos(int value);
    void setVideoWidget(QWidget* widget);

     bool isPlaying() const; // 检查是否正在播放

public slots:
    void pauseTimer()
    {
        if(_pTimer)
        {
        _pTimer->stop();
        }
    }
    void resumeTimer()
    {
        if(_pTimer && !_pTimer->isActive())
        {
        _pTimer->start();
        }
    }

private slots:
    void onTimerUpdate(); // 新增：定时更新播放进度

signals:
    //自定义信号
    void sigTimeSliderPos(int value);
    void sigTimeText(const QString & str);
    void sigVolumeSliderPos(int value);

    void mediaEndReached(); // 媒体播放结束信号


private:
    LoopMode m_loopMode = LoopAll; // 默认列表循环

    libvlc_time_t _totalSec = 0;//一个文件的总时间

    libvlc_instance_t * _pinstance = nullptr;
    libvlc_media_player_t * _pmediaPlayer = nullptr;
    libvlc_media_t * _pmedia = nullptr;
    libvlc_event_manager_t *_peventManager = nullptr;

    QTimer *_pTimer;
    bool _isUserSeeking = false;  // 标记是否正在手动拖动进度条

    int currvl = 30;

};

#endif // VLCKITS_H
