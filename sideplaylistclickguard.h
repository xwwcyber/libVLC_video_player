#ifndef SIDEPLAYLISTCLICKGUARD_H
#define SIDEPLAYLISTCLICKGUARD_H

#include <QEvent>
#include <Qt>

class SidePlaylistClickGuard
{
public:
    static int hotZoneWidth()
    {
        return 40;
    }

    static int hotZoneHeight()
    {
        return 60;
    }

    struct Decision
    {
        Decision(bool shouldConsume = false, bool shouldTogglePlaylist = false)
            : consume(shouldConsume), togglePlaylist(shouldTogglePlaylist)
        {
        }

        bool consume;
        bool togglePlaylist;
    };

    Decision route(QEvent::Type type, Qt::MouseButton button, bool insideHotZone)
    {
        if (type == QEvent::MouseMove) {
            return Decision(m_pressed, false);
        }

        if (button != Qt::LeftButton) {
            return Decision();
        }

        if (type == QEvent::MouseButtonPress) {
            m_pressed = insideHotZone;
            return Decision(insideHotZone, false);
        }

        if (type == QEvent::MouseButtonDblClick && insideHotZone) {
            m_pressed = false;
            return Decision(true, false);
        }

        if (type == QEvent::MouseButtonRelease) {
            if (m_pressed) {
                m_pressed = false;
                return Decision(true, insideHotZone);
            }

            if (insideHotZone) {
                return Decision(true, false);
            }
        }

        return Decision();
    }

    void reset()
    {
        m_pressed = false;
    }

private:
    bool m_pressed = false;
};

#endif // SIDEPLAYLISTCLICKGUARD_H
