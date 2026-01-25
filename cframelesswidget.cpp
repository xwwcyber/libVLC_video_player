#include "cframelesswidget.h"
#include <qt_windows.h>
#include <windows.h>
#include <windowsx.h>

CFramelessWidget::CFramelessWidget(QWidget *parent) : QWidget(parent)
{
    this->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowMinMaxButtonsHint);//移除窗口默认边框和标题栏，实现 "无边框" 效果 | 保留最小化 / 最大化按钮功能（尽管边框被移除，但通过后续事件处理仍可支持这些操作）。
    setAttribute(Qt::WA_Hover);//启用鼠标悬停事件检测，确保窗口能感知鼠标在边框上的悬停状态。
}

CFramelessWidget::~CFramelessWidget()
{
}

bool CFramelessWidget::nativeEvent(const QByteArray &eventType, void *message, long *result)
{
    MSG * param = static_cast<MSG*>(message);

    switch (param->message)
    {
    case WM_NCHITTEST:
    {
        if(isMaximized())
        {
            return QWidget::nativeEvent(eventType,message, result);
        }

        QPoint globalPos(GET_X_LPARAM(param->lParam), GET_Y_LPARAM(param->lParam));
        QPoint localPos = mapFromGlobal(globalPos);
        int nX = localPos.x();
        int nY = localPos.y();

        // 👇 第一步：先检查鼠标是否在“应该交互的控件”上（如进度条、按钮）
        QWidget *child = childAt(nX, nY);
        if (child) {
            // 如果是以下控件，直接放行，不要拖动窗口
            if (child->objectName() == "progressSlider"
                || child->objectName() == "menuBar")
            {
                // 让 Qt 默认处理这些控件的鼠标事件
                return QWidget::nativeEvent(eventType, message, result);
            }
        }


//        // 假设标题栏高度为 42（可以根据实际情况调整）
//        const int titleBarHeight = 42;
//        bool isInTitleBar = (nY >= m_nBorderWidth && nY <= titleBarHeight);

//        if (isInTitleBar) { // 标题栏区域（根据实际标题栏高度调整）
//            // 如果鼠标在标题栏区域内，允许拖动
//            *result = HTCAPTION; // 标识为标题栏，支持拖动
//            return true;
//        }

        // 判断鼠标是否在窗口内部（非边框区域）
        if(nX > m_nBorderWidth && nX < this->width() - m_nBorderWidth &&
           nY > m_nBorderWidth && nY < this->height()  - m_nBorderWidth)
        {
            // 下方有子控件（childAt(...)不为空），则交给父类默认处理（避免影响子控件交互）。
            if(childAt(nX, nY) != nullptr)
                return QWidget::nativeEvent(eventType, message, result);
        }

        // 根据nX/nY的位置，判断鼠标是否在窗口的边框（左、右、上、下）或角落（左上、右上、左下、右下），并给result赋值对应的 Windows 常量：
        // 先判断角落（优先级高于边缘）
        if((nX > 0) && (nX < m_nBorderWidth) && (nY > 0) && (nY < m_nBorderWidth)){
            *result = HTTOPLEFT;
        }else if((nX > this->width() - m_nBorderWidth) && (nX < this->width()) && (nY > 0) && (nY < m_nBorderWidth)){
            *result = HTTOPRIGHT;
        }else if((nX > 0) && (nX < m_nBorderWidth) && (nY > this->height() - m_nBorderWidth) && (nY < this->height())){
            *result = HTBOTTOMLEFT;
        }else if((nX > this->width() - m_nBorderWidth) && (nX < this->width()) && (nY > this->height() - m_nBorderWidth) && (nY < this->height())){
            *result = HTBOTTOMRIGHT;
        }
        else if((nX > 0) && (nX < m_nBorderWidth)){
            *result = HTLEFT;
        }else if((nX > this->width() - m_nBorderWidth) && (nX < this->width())){
            *result = HTRIGHT;
        }else if((nY > 0) && (nY < m_nBorderWidth)){
            *result = HTTOP;
        }else if((nY > this->height() - m_nBorderWidth) && (nY < this->height())){
            *result = HTBOTTOM;
        }
        else
        {
            *result = HTCLIENT;//不在边框区域时，标记为客户区
        }
        return true;
    }//end of case;
    }//end of switch;

    return QWidget::nativeEvent(eventType, message, result);
}
