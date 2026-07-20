#include "../sideplaylistclickguard.h"

#include <QEvent>
#include <Qt>

#include <iostream>

namespace {

bool expectDecision(const SidePlaylistClickGuard::Decision &decision,
                    bool consume,
                    bool togglePlaylist,
                    const char *message)
{
    if (decision.consume == consume && decision.togglePlaylist == togglePlaylist) {
        return true;
    }

    std::cerr << message << std::endl;
    return false;
}

} // namespace

int main()
{
    if (SidePlaylistClickGuard::hotZoneWidth() != 40
            || SidePlaylistClickGuard::hotZoneHeight() != 60) {
        std::cerr << "side playlist hot zone must be 40 x 60" << std::endl;
        return 1;
    }

    SidePlaylistClickGuard guard;

    if (!expectDecision(guard.route(QEvent::MouseButtonPress, Qt::LeftButton, true),
                        true, false, "hot-zone press must be consumed")) {
        return 1;
    }
    if (!expectDecision(guard.route(QEvent::MouseButtonRelease, Qt::LeftButton, true),
                        true, true, "hot-zone release must toggle the playlist")) {
        return 1;
    }

    if (!expectDecision(guard.route(QEvent::MouseButtonPress, Qt::LeftButton, true),
                        true, false, "second hot-zone press must be consumed")) {
        return 1;
    }
    if (!expectDecision(guard.route(QEvent::MouseMove, Qt::NoButton, false),
                        true, false, "dragging out of the hot zone must stay consumed")) {
        return 1;
    }
    if (!expectDecision(guard.route(QEvent::MouseButtonRelease, Qt::LeftButton, false),
                        true, false, "release outside must not toggle or reach video")) {
        return 1;
    }

    if (!expectDecision(guard.route(QEvent::MouseButtonPress, Qt::LeftButton, false),
                        false, false, "video press outside the hot zone must pass through")) {
        return 1;
    }
    if (!expectDecision(guard.route(QEvent::MouseButtonRelease, Qt::LeftButton, true),
                        true, false, "release entering the hot zone must suppress video click")) {
        return 1;
    }

    return 0;
}
