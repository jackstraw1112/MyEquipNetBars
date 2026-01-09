//
// Created by admin on 26-1-8.
//

#include "EquipNetBars.h"

EquipNetBars::EquipNetBars()
{

}

EquipNetBars::~EquipNetBars()
{
}

void EquipNetBars::initChartProperty(QCustomPlot *customPlot)
{
    // 缓存数据
    m_pCustomPlot = customPlot;

    // 设置背景
    customPlot->setBackground(QBrush(QColor(11, 35, 55)));

    // 隐藏网格线
    // customPlot->xAxis->grid()->setVisible(false);
    customPlot->yAxis->grid()->setVisible(false);

    // 设置X轴颜色
    customPlot->xAxis->setBasePen(QPen(QColor(255, 255, 255)));
    customPlot->yAxis->setBasePen(QPen(QColor(255, 255, 255)));

    // 设置X轴刻度颜色
    customPlot->xAxis->setTickLabelColor(QColor(255, 255, 255));
    customPlot->yAxis->setTickLabelColor(QColor(255, 255, 255));

    // 启用基本的交互功能
    customPlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    // 设置Y轴放大缩小
    customPlot->axisRect()->setRangeZoom(Qt::Horizontal);
    // 设置Y轴左右拖动
    customPlot->axisRect()->setRangeDrag(Qt::Horizontal);

    // 翻转X轴
    // customPlot->xAxis->setRangeReversed(true);
    // customPlot->yAxis->setRangeReversed(true);

    // 限制轴交互范围-存在问题，改为事件过滤器
    // connect(customPlot, &QCustomPlot::mouseWheel, this, &EquipNetBars::onWheelMinRangeLimit);   // 缩放限制
    // connect(customPlot, &QCustomPlot::mouseMove, this, &EquipNetBars::onMoveMinRangeLimit);     // 移动限制

    // 安装事件过滤器
    customPlot->installEventFilter(this);
}

void EquipNetBars::setAxis(QCPAxis *keyAxis, QCPAxis *valueAxis)
{
    m_pKeyAxis = keyAxis;
    m_pValueAxis = valueAxis;
}

void EquipNetBars::initKeyAxis(const QVector<QString> &keyAxisText)
{
    // 生成刻度
    QVector<double> ticks;
    for (int i = 0; i < keyAxisText.size(); i++)
    {
        ticks.push_back(double(i + 1));
    }

    // 缓存key轴刻度信息
    m_keyAxisText = keyAxisText;
    m_keyAxisTicks = ticks;

    // 为柱状图设置一个文字类型的key轴，ticks决定了轴的范围，而labels决定了轴的刻度文字的显示
    QSharedPointer<QCPAxisTickerText> textTicker(new QCPAxisTickerText);
    textTicker->addTicks(ticks, keyAxisText);                   // 添加刻度
    m_pKeyAxis->setTicker(textTicker);                          // 设置为文字轴

    // 设置轴属性
    m_pKeyAxis->setTickLabelRotation(0); 	                    // 轴刻度文字旋转度数
    m_pKeyAxis->setSubTicks(false);      	                    // 不显示子刻度
    // m_pKeyAxis->setTickLength(0, 4);                         // 轴内外刻度的长度分别是0,4,也就是轴内的刻度线不显示
    m_pKeyAxis->setRange(0, m_keyAxisText.size() + 1);       	// 设置范围
    m_pKeyAxis->setUpperEnding(QCPLineEnding::esSpikeArrow); 	// 轴的末端样式

    // 设置刻度标签字体大小
    QFont tickFont = m_pKeyAxis->tickLabelFont();               // 获取刻度标签字体
    tickFont.setPointSize(6);                                   // 设置刻度标签字体大小
    m_pKeyAxis->setTickLabelFont(tickFont);
}

void EquipNetBars::initValueAxis(quint64 startTime, quint64 endTime)
{
    // 缓存时间轴刻度
    m_startTime = startTime;
    m_endTime = endTime;

    m_filterStartTime = startTime;
    m_filterEndTime = endTime;

    // 设置范围
    m_pValueAxis->setRange(m_startTime, m_endTime);

    // 设置刻度
#if 0
    // 方法1
    QSharedPointer<QCPAxisTickerDateTime> dateTimeTicker(new QCPAxisTickerDateTime);
    dateTimeTicker->setDateTimeFormat("yyyy-MM-dd\nhh:mm:ss"); // 设置时间显示格式
    m_pValueAxis->setTicker(dateTimeTicker);                   // 设置刻度
#elif 0
    // 创建时间轴
    QVector<double> timeStamps;
    timeStamps.reserve(60);
    for (auto time = startTime; time < endTime; time += 60)
    {
        timeStamps.push_back(time);
    }

#else
    // 设置时间显示格式
    QSharedPointer<QCPAxisTickerDateTime> dateTimeTicker(new QCPAxisTickerDateTime);
    dateTimeTicker->setDateTimeFormat("yyyy-MM-dd\nhh:mm:ss");

    // 设置刻度间隔
    dateTimeTicker->setTickStepStrategy(QCPAxisTickerDateTime::tssReadability);
    // 设置大约10个刻度
    dateTimeTicker->setTickCount(10);
    // 设置刻度
    m_pValueAxis->setTicker(dateTimeTicker);
#endif

    // 设置属性
    m_pValueAxis->setPadding(20);                              // 轴的内边距
    m_pValueAxis->setLabel(QString::fromUtf8("仿真时间"));      // 设置轴标签
    m_pValueAxis->setLabelColor(QColor(255, 255, 255));        // 设置标签字体颜色（与轴刻度颜色一致）
    m_pValueAxis->setUpperEnding(QCPLineEnding::esSpikeArrow);  // 轴的末端样式

    // 设置标签字体大小
    QFont labelFont = m_pValueAxis->labelFont();                // 获取标签字体
    labelFont.setPointSize(14);                                 // 设置标签字体大小为14
    labelFont.setBold(true);                                    // 可选：设置粗体
    m_pValueAxis->setLabelFont(labelFont);

    // 设置刻度标签字体大小
    QFont tickFont = m_pValueAxis->tickLabelFont();             // 获取刻度标签字体
    tickFont.setPointSize(6);                                   // 设置刻度标签字体大小
    m_pValueAxis->setTickLabelFont(tickFont);
}

void EquipNetBars::updateValueAxis(quint64 startTime, quint64 endTime)
{
    // 缓存时间轴刻度
    m_filterStartTime = startTime;
    m_filterEndTime = endTime;

    // 设置范围
    m_pValueAxis->setRange(startTime, endTime);
}

bool EquipNetBars::initBarData()
{
    if (m_pKeyAxis == nullptr || m_pValueAxis == nullptr)
    {
        return false;
    }

    for (int index = 0; index < m_keyAxisText.size(); ++index)
    {
        // 创建柱状图
        QCPBars *bars = new QCPBars(m_pKeyAxis, m_pValueAxis);

        // 设置柱状图的属性
        setBarsChartProperty(bars, QColor(255, 255, 255, 0));
        // 设置柱状图的边框颜色
        bars->setPen(QPen(QColor(255, 255, 255, 0).lighter(130)));

        // 缓存数据
        m_currentBarData.push_back(bars);

        // 添加数据
        QVector<double> barData;
        for (int i = 0; i < m_keyAxisText.size(); ++i)
        {
            barData.push_back(m_startTime);
        }
        // 设置数据
        bars->setData(m_keyAxisTicks, barData);

        // 设置标签显示
        setBarsChartText(bars, index, barData, 0);

        // 设置初始时间-测试
        m_currentTime = m_startTime;
        // 设置持续时间
        m_currentBarContinueTime.push_back(0);
    }

    return true;
}

bool EquipNetBars::addBarData(int index, quint64 continueTime, int type)
{
    if (m_pKeyAxis == nullptr || m_pValueAxis == nullptr)
    {
        return false;
    }

    // 创建柱状图
    QCPBars *bars = new QCPBars(m_pKeyAxis, m_pValueAxis);

    // 设置柱状图的属性
    setBarsChartProperty(bars, getColor(type));

    // 索引保护
    QCPBars *lastBar = m_currentBarData[index];
    if (index <= m_currentBarData.size())
    {
        // 判断是否存在该序号
        if (lastBar)
        {
            // 将数据存入历史缓存中
            auto &barData = m_hashBarData[index];
            barData.push_back(lastBar);
        }

        // 缓存数据
        m_currentBarData[index] = bars;
    }
    else
    {
        // 删除柱状图
        delete bars;
        // 添加失败
        return false;
    }

    // 添加数据
    QVector<double> barData;
    barData.reserve(m_keyAxisText.size());
    for (int i = 0; i < m_keyAxisText.size(); ++i)
    {
        if (index == i)
        {
            barData.push_back(continueTime);
        }
        else
        {
            barData.push_back(0);
        }
    }

    // 设置数据
    bars->setData(m_keyAxisTicks, barData);
    // 设置堆积在其它柱状图上时的间距(像素)
    bars->setStackingGap(0);
    // 设置柱状图堆叠
    bars->moveAbove(lastBar);

    // 设置标签显示
    setBarsChartText(bars, index, barData, type);

    // 清空时间缓存
    m_currentBarContinueTime[index] = 0;

    return true;
}

void EquipNetBars::updateCurrentTime(quint64 currentTime)
{
    // 设置仿真时间
    // m_currentTime = currentTime;

    // 测试
    ++m_currentTime;
}

void EquipNetBars::updateBarData(int index, quint64 continueTime)
{
    // 添加数据
    QVector<double> barData;
    barData.reserve(m_keyAxisText.size());
    for (int i = 0; i < m_keyAxisText.size(); ++i)
    {
        if (index == i)
        {
            barData.push_back(continueTime);
        }
        else
        {
            barData.push_back(0);
        }
    }

    // 设置数据
    auto &bars = m_currentBarData[index];
    if (bars)
    {
        bars->setData(m_keyAxisTicks, barData);
    }

    // 更新时间缓存
    ++m_currentBarContinueTime[index];

    // 更新柱状图数据
    updateBarsChartText(bars, index, continueTime);
}

void EquipNetBars::onWheelMinRangeLimit()
{
    if (m_pCustomPlot)
    {
        // 设置X轴范围限制，防止过度缩放
        m_pCustomPlot->xAxis->setRangeLower(m_startTime); // 设置下限

        // 获取当前X轴范围
        double rangeSize = m_pCustomPlot->xAxis->range().size();
        double minRangeSize = m_startTime; // 根据实际需求设定

        // 缩放X轴范围
        if (rangeSize < minRangeSize)
        {
            double center = m_pCustomPlot->xAxis->range().center();
            m_pCustomPlot->xAxis->setRange(m_startTime, rangeSize, Qt::AlignCenter);
        }
    }
}

void EquipNetBars::onMoveMinRangeLimit()
{
    // 获取当前轴范围
    QCPRange xRange = m_pCustomPlot->xAxis->range();

    // 检查并限制X轴范围
    if (xRange.lower < m_startTime)
    {
        m_pCustomPlot->xAxis->setRangeLower(m_startTime);
    }
    if (xRange.upper > m_endTime)
    {
        m_pCustomPlot->xAxis->setRangeUpper(m_endTime);
    }

    m_pCustomPlot->replot();
}

void EquipNetBars::setLeftRangeLimit(const QCPRange &xRange)
{
    // 范围检查
    double end = m_filterStartTime + xRange.upper - xRange.lower;
    if (end > m_filterEndTime)
    {
        end = m_filterEndTime;
    }

    // 设置范围
    m_pCustomPlot->xAxis->setRange(m_filterStartTime, end);
    m_pCustomPlot->replot();
}

void EquipNetBars::setRightRangeLimit(const QCPRange &xRange)
{
    // 范围检查
    double start = m_filterEndTime - xRange.upper + xRange.lower;
    if (start < m_filterStartTime)
    {
        start = m_filterStartTime;
    }

    // 设置范围
    m_pCustomPlot->xAxis->setRange(start, m_filterEndTime);
    m_pCustomPlot->replot();
}

void EquipNetBars::setBarsChartProperty(QCPBars *bars, QColor color)
{
    bars->setAntialiased(false);                            // 为了更好的边框效果，关闭抗齿锯
    bars->setName("Fossil fuels");                          // 设置柱状图的名字，可在图例中显示
    bars->setPen(QPen(QColor(255, 255, 255).lighter(130))); // 设置柱状图的边框颜色
    bars->setBrush(color);                                  // 设置柱状图的画刷颜色
}

void EquipNetBars::setBarsChartText(QCPBars *bars, int index, const QVector<double> &barData, int type)
{
    auto plot = m_pCustomPlot;

    // 设置柱状图文本
    QPen textPen(getColor(type));
    QFont labelFont = plot->font();
    labelFont.setPointSize(12);

    // 设置柱状图文本
    auto size = bars->data()->size();
    for (int i = 0; i < size; ++i)
    {
        if (i != index)
        {
            continue;
        }

        // double x = bars->data()->at(i)->key;
        // double y = barData[i];
        // double base = 0;
        //
        // // 计算标签位置（柱状图中间）
        // double labelY = base + y / 2;

        // 创建文本标签
        QCPItemText *textLabel = new QCPItemText(plot);
        textLabel->setPositionAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        // textLabel->position->setCoords(x, labelY);
        // textLabel->setText(QString::fromUtf8("%1秒").arg(getTimeText(((quint64)barData[index]))));
        textLabel->setFont(labelFont);
        textLabel->setColor(QColor(0, 0, 0));
        textLabel->setPen(textPen);

        // 可选：添加背景框
        textLabel->setPadding(QMargins(2, 0, 2, 0));
        textLabel->setBrush(QBrush(QColor(0, 0, 0, 0)));

        // 缓存标签-历史
        if (m_currentBarText.size() >  index)
        {
            // 缓存标签
            auto &currentBarText = m_currentBarText[index];
            auto &vecHistoryBarText = m_hashBarText[index];
            vecHistoryBarText.push_back(currentBarText);
        }

        // 缓存标签-当前
        if (m_currentBarText.size() == index)
        {
            m_currentBarText.push_back(textLabel);  // 初次添加
        }
        else
        {
            m_currentBarText[index] = textLabel;    // 后续更新
        }
    }
}

void EquipNetBars::updateBarsChartText(QCPBars *bars, int index, quint64 continueTime)
{
    auto &barText = m_currentBarText[index];
    if (barText)
    {
        double y = bars->data()->at(index)->key;
        double x = m_currentTime - m_currentBarContinueTime[index] / 2;
        barText->position->setCoords(x, y);

        // 更新显示
        barText->setText(QString::fromUtf8("%1").arg(getTimeText((continueTime))));
    }
}

const QColor &EquipNetBars::getColor(int type)
{
    static QColor red(255, 0, 0);
    static QColor green(0, 255, 0);
    static QColor whilte(255, 255, 255);

    if (type == 0)
    {
        return red;
    }
    else if (type == 1)
    {
        return green;
    }
    else
    {
        return whilte;
        ;
    }
}

QString EquipNetBars::getTimeText(quint64 seconds)
{
    quint64 days = seconds / 86400;             // 86400秒 = 1天
    quint64 hours = (seconds % 86400) / 3600;   // 3600秒 = 1小时
    quint64 minutes = (seconds % 3600) / 60;    // 60秒 = 1分钟
    quint64 secs = seconds % 60;                // 剩余的秒数

    // 格式化字符串
    if (days > 0)
    {
        return QString("%1天 %2:%3:%4")
            .arg(days, 2, 10, QChar('0'))
            .arg(hours, 2, 10, QChar('0'))
            .arg(minutes, 2, 10, QChar('0'))
            .arg(secs, 2, 10, QChar('0'));
    }
    else if (hours > 0)
    {
        return QString("%1时%2分%3秒")
            .arg(hours, 2, 10, QChar('0'))
            .arg(minutes, 2, 10, QChar('0'))
            .arg(secs, 2, 10, QChar('0'));
    }
    else if (minutes > 0)
    {
        return QString("%1分%2秒")
            .arg(minutes, 2, 10, QChar('0'))
            .arg(secs, 2, 10, QChar('0'));
    }
    else
    {
        return QString("%1秒").arg(secs, 2, 10, QChar('0'));
    }
}

bool EquipNetBars::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == m_pCustomPlot)
    {
        static bool isMousePressed = false; // 鼠标按下状态
        static QPoint dragStartPos;         // 鼠标按下位置
        if (event->type() == QEvent::MouseButtonPress)
        {
            isMousePressed = true;

            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            dragStartPos = mouseEvent->pos();
        }
        else if (event->type() == QEvent::MouseButtonRelease)
        {
            isMousePressed = false;
        }
        // 缩放
        else if (event->type() == QEvent::Wheel)
        {
            QWheelEvent *wheelEvent = static_cast<QWheelEvent*>(event);

            // 检查当前范围是否超出限制
            QCPRange xRange = m_pCustomPlot->xAxis->range();

            // 判断滚轮方向
            int deltaY = wheelEvent->angleDelta().y();
            if (deltaY > 0)     // 滚轮向上(放大)
            {
                // 如果超出限制，阻止事件
                if (xRange.lower < m_filterStartTime)
                {
                    setLeftRangeLimit(xRange);  // 限制左侧范围
                    return true;                // 阻止事件
                }
                else if (xRange.upper > m_filterEndTime)
                {
                    setRightRangeLimit(xRange); // 限制右侧范围
                    return true;                // 阻止事件
                }
            }
            else    // 滚轮向下（缩写）
            {
                // 如果超出限制，阻止事件
                if (xRange.lower <= m_filterStartTime)
                {
                    setLeftRangeLimit(xRange);  // 限制左侧范围
                    return true;                // 阻止事件
                }
                else if (xRange.upper >= m_filterEndTime)
                {
                    setRightRangeLimit(xRange); // 限制右侧范围
                    return true;                // 阻止事件
                }
            }
        }
        else if (isMousePressed && event->type() == QEvent::MouseMove)
        {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);

            // 检查当前范围是否超出限制
            QCPRange xRange = m_pCustomPlot->xAxis->range();

            // 判断当前范围
            if (xRange.lower == m_filterStartTime && xRange.upper == m_filterEndTime)
            {
                return true;    //  阻止事件
            }
            else
            {
                // 判断拖动方向
                auto nowPos = mouseEvent->pos();
                bool isLeftDrag = (nowPos.x() > dragStartPos.x());
                qInfo() << "isLeftDrag:" << isLeftDrag << "nowPos.x():" << nowPos.x() << "dragStartPos.x():" << dragStartPos.x();

                // 如果超出限制，阻止事件
                if (xRange.lower <= m_filterStartTime && isLeftDrag)
                {
                    setLeftRangeLimit(xRange);  // 限制左侧范围
                    return true;                // 阻止事件
                }
                else if (xRange.upper >= m_filterEndTime && !isLeftDrag)
                {
                    setRightRangeLimit(xRange); // 限制右侧范围
                    return true;                // 阻止事件
                }
            }
        }
    }

    return QObject::eventFilter(obj, event);
}