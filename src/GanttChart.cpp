//
// Created by admin on 26-1-8.
//

// You may need to build the project (run Qt uic code generator) to get "ui_GanttChart.h" resolved

#include "GanttChart.h"
#include "ui_GanttChart.h"
#include "EquipNetBars.h"

GanttChart::GanttChart(QWidget *parent) : QWidget(parent)
    , ui(new Ui::GanttChart)
{
    ui->setupUi(this);

    // 通用柱状图
    // commonBarsChart();

    // 通用柱状图-X轴为数值Y轴为文字
    // commonBarsChart_XAxisIsNumber_YAxisIsText();

    // 柱状堆积图
    // barsStackedChart();

    // 柱状分组图
    // barsGroupedChart();

    // 自定义柱状图
    // customBarsChart();

    // 封装柱状图
    customBarsChart_wrapper();
    // 开始
    connect(ui->btnStart, &QPushButton::clicked, this, &GanttChart::startTimer);
    // 结束
    connect(ui->btnEnd, &QPushButton::clicked, this, &GanttChart::stopTimer);
    // 状态改变
    connect(ui->cmbStatus, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, &GanttChart::stateChanged);
}

GanttChart::~GanttChart()
{
    delete ui;
}

void GanttChart::commonBarsChart()
{
    // 使用xAxis作为柱状图的key轴，yAxis作为value轴
    QCPAxis *keyAxis = ui->widget->xAxis;
    QCPAxis *valueAxis = ui->widget->yAxis;
    QCPBars *fossil = new QCPBars(keyAxis, valueAxis);

    // 设置柱状图的属性
    fossil->setAntialiased(false);                        // 为了更好的边框效果，关闭抗齿锯
    fossil->setName("Fossil fuels");                      // 设置柱状图的名字，可在图例中显示
    fossil->setPen(QPen(QColor(255, 0, 0).lighter(130))); // 设置柱状图的边框颜色
    fossil->setBrush(QColor(255, 0, 0));                  // 设置柱状图的画刷颜色

    // 为柱状图设置一个文字类型的key轴，ticks决定了轴的范围，而labels决定了轴的刻度文字的显示
    QVector<double> ticks;
    QVector<QString> labels;
    ticks << 1 << 2 << 3 << 4 << 5 << 6 << 7;
    labels << "USA" << "Japan" << "Germany" << "France" << "UK" << "Italy" << "Canada";
    QSharedPointer<QCPAxisTickerText> textTicker(new QCPAxisTickerText);
    textTicker->addTicks(ticks, labels);

    // 设置key轴属性
    keyAxis->setTicker(textTicker);                       // 设置为文字轴
    keyAxis->setTickLabelRotation(0);                     // 轴刻度文字旋转度数
    keyAxis->setSubTicks(false);                          // 不显示子刻度
    keyAxis->setTickLength(0, 4);                         // 轴内外刻度的长度分别是0,4,也就是轴内的刻度线不显示
    keyAxis->setRange(0, 8);                              // 设置范围
    keyAxis->setUpperEnding(QCPLineEnding::esSpikeArrow); // 轴的末端样式

    // 设置value轴属性
    valueAxis->setRange(0, 12.1); // 设置范围
    valueAxis->setPadding(35);    // 轴的内边距，可以到QCustomPlot之开始（一）看图解
    valueAxis->setLabel("Power Consumption in\nKilowatts per Capita (2007)"); // 设置轴标签
    valueAxis->setUpperEnding(QCPLineEnding::esSpikeArrow);                   // 轴的末端样式

    // 添加数据
    QVector<double> fossilData;
    fossilData << 0.86 * 10.5 << 0.83 * 5.5 << 0.84 * 5.5 << 0.52 * 5.8 << 0.89 * 5.2 << 0.90 * 4.2 << 0.67 * 11.2;
    fossil->setData(ticks, fossilData);
}

void GanttChart::commonBarsChart_XAxisIsNumber_YAxisIsText()
{
    // 使用xAxis作为柱状图的value轴，yAxis作为key轴
    QCPAxis *valueAxis = ui->widget->xAxis;
    QCPAxis *keyAxis = ui->widget->yAxis;
    QCPBars *fossil = new QCPBars(keyAxis, valueAxis);

    // 设置柱状图的属性
    fossil->setAntialiased(false);                        // 为了更好的边框效果，关闭抗齿锯
    fossil->setName("Fossil fuels");                      // 设置柱状图的名字，可在图例中显示
    fossil->setPen(QPen(QColor(255, 0, 0).lighter(130))); // 设置柱状图的边框颜色
    fossil->setBrush(QColor(255, 0, 0));                  // 设置柱状图的画刷颜色

    // 为柱状图设置一个文字类型的key轴，ticks决定了轴的范围，而labels决定了轴的刻度文字的显示
    QVector<double> ticks;
    QVector<QString> labels;
    ticks << 1 << 2 << 3 << 4 << 5 << 6 << 7;
    labels << "USA" << "Japan" << "Germany" << "France" << "UK" << "Italy" << "Canada";
    QSharedPointer<QCPAxisTickerText> textTicker(new QCPAxisTickerText);
    textTicker->addTicks(ticks, labels);
    keyAxis->setTicker(textTicker);                       // 设置为文字轴

    // 设置key轴属性
    keyAxis->setTickLabelRotation(0);                     // 轴刻度文字旋转度数
    keyAxis->setSubTicks(false);                          // 不显示子刻度
    keyAxis->setTickLength(0, 4);                         // 轴内外刻度的长度分别是0,4,也就是轴内的刻度线不显示
    keyAxis->setRange(0, 8);                              // 设置范围
    keyAxis->setUpperEnding(QCPLineEnding::esSpikeArrow); // 轴的末端样式

    // 设置value轴属性
    valueAxis->setRange(0, 12.1); // 设置范围
    valueAxis->setPadding(35);    // 轴的内边距，可以到QCustomPlot之开始（一）看图解
    valueAxis->setLabel("Power Consumption in\nKilowatts per Capita (2007)"); // 设置轴标签
    valueAxis->setUpperEnding(QCPLineEnding::esSpikeArrow);                   // 轴的末端样式

    // 添加数据
    QVector<double> fossilData;
    fossilData << 0.86 * 10.5 << 0.83 * 5.5 << 0.84 * 5.5 << 0.52 * 5.8 << 0.89 * 5.2 << 0.90 * 4.2 << 0.67 * 11.2;
    fossil->setData(ticks, fossilData);
}

void GanttChart::barsStackedChart()
{
    // 使用xAxis作为柱状图的value轴，yAxis作为key轴
    QCPAxis *valueAxis = ui->widget->xAxis;
    QCPAxis *keyAxis = ui->widget->yAxis;

    // 创建柱状图
    QCPBars *regen = new QCPBars(keyAxis, valueAxis);
    QCPBars *nuclear = new QCPBars(keyAxis, valueAxis);
    QCPBars *fossil = new QCPBars(keyAxis, valueAxis);

    // 设置柱状图的属性
    setBarsChartProperty(regen);
    setBarsChartProperty(nuclear);
    setBarsChartProperty(fossil);

    // 为柱状图设置一个文字类型的key轴，ticks决定了轴的范围，而labels决定了轴的刻度文字的显示
    QVector<double> ticks;
    QVector<QString> labels;
    ticks << 1 << 2 << 3 << 4 << 5 << 6 << 7;
    labels << "USA" << "Japan" << "Germany" << "France" << "UK" << "Italy" << "Canada";
    QSharedPointer<QCPAxisTickerText> textTicker(new QCPAxisTickerText);
    textTicker->addTicks(ticks, labels);

    // 设置key轴属性
    keyAxis->setTicker(textTicker);                       // 设置为文字轴
    keyAxis->setTickLabelRotation(0);                     // 轴刻度文字旋转度数
    keyAxis->setSubTicks(false);                          // 不显示子刻度
    keyAxis->setTickLength(0, 4);                         // 轴内外刻度的长度分别是0,4,也就是轴内的刻度线不显示
    keyAxis->setRange(0, 8);                              // 设置范围
    keyAxis->setUpperEnding(QCPLineEnding::esSpikeArrow); // 轴的末端样式

    // 设置value轴属性
    valueAxis->setRange(0, 15); // 设置范围
    valueAxis->setPadding(35);  // 轴的内边距，可以到QCustomPlot之开始（一）看图解
    valueAxis->setLabel("Power Consumption in\nKilowatts per Capita (2007)"); // 设置轴标签
    valueAxis->setUpperEnding(QCPLineEnding::esSpikeArrow);                   // 轴的末端样式

    // 添加数据
    QVector<double> fossilData, nuclearData, regenData;
    fossilData << 0.86 * 10.5 << 0.83 * 5.5 << 0.84 * 5.5 << 0.52 * 5.8 << 0.89 * 5.2 << 0.90 * 4.2 << 0.67 * 11.2;
    nuclearData << 0.08 * 10.5 << 0.12 * 5.5 << 0.12 * 5.5 << 0.40 * 5.8 << 0.09 * 5.2 << 0.01 * 4.2 << 0.07 * 11.2;
    regenData << 0.06 * 10.5 << 0.05 * 5.5 << 0.04 * 5.5 << 0.06 * 5.8 << 0.02 * 5.2 << 0.07 * 4.2 << 0.25 * 11.2;
    fossil->setData(ticks, fossilData);
    nuclear->setData(ticks, nuclearData);
    regen->setData(ticks, regenData);

    // 设置堆积在其它柱状图上时的间距(像素)
    nuclear->setStackingGap(2); // 设置间距
    regen->setStackingGap(10);  // 设置间距

    // 设置柱状图堆叠
    nuclear->moveAbove(fossil); // 将nuclear移到fossil之上
    regen->moveAbove(nuclear);  // 将regen移到nuclear之上
}

void GanttChart::barsGroupedChart()
{
    // 使用xAxis作为柱状图的value轴，yAxis作为key轴
    QCPAxis *valueAxis = ui->widget->xAxis;
    QCPAxis *keyAxis = ui->widget->yAxis;

    // 创建柱状图
    QCPBars *regen = new QCPBars(keyAxis, valueAxis);
    QCPBars *nuclear = new QCPBars(keyAxis, valueAxis);
    QCPBars *fossil = new QCPBars(keyAxis, valueAxis);

    // 设置柱状图的属性
    setBarsChartProperty(regen);
    setBarsChartProperty(nuclear);
    setBarsChartProperty(fossil);

    // 为柱状图设置一个文字类型的key轴，ticks决定了轴的范围，而labels决定了轴的刻度文字的显示
    QVector<double> ticks;
    QVector<QString> labels;
    ticks << 1 << 2 << 3 << 4 << 5 << 6 << 7;
    labels << "USA" << "Japan" << "Germany" << "France" << "UK" << "Italy" << "Canada";
    QSharedPointer<QCPAxisTickerText> textTicker(new QCPAxisTickerText);
    textTicker->addTicks(ticks, labels);

    // 设置key轴属性
    keyAxis->setTicker(textTicker);                       // 设置为文字轴
    keyAxis->setTickLabelRotation(0);                     // 轴刻度文字旋转度数
    keyAxis->setSubTicks(false);                          // 不显示子刻度
    keyAxis->setTickLength(0, 4);                         // 轴内外刻度的长度分别是0,4,也就是轴内的刻度线不显示
    keyAxis->setRange(0, 8);                              // 设置范围
    keyAxis->setUpperEnding(QCPLineEnding::esSpikeArrow); // 轴的末端样式

    // 设置value轴属性
    valueAxis->setRange(0, 15); // 设置范围
    valueAxis->setPadding(35);  // 轴的内边距，可以到QCustomPlot之开始（一）看图解
    valueAxis->setLabel("Power Consumption in\nKilowatts per Capita (2007)"); // 设置轴标签
    valueAxis->setUpperEnding(QCPLineEnding::esSpikeArrow);                   // 轴的末端样式

    // 添加数据
    QVector<double> fossilData, nuclearData, regenData;
    fossilData << 0.86 * 10.5 << 0.83 * 5.5 << 0.84 * 5.5 << 0.52 * 5.8 << 0.89 * 5.2 << 0.90 * 4.2 << 0.67 * 11.2;
    nuclearData << 0.08 * 10.5 << 0.12 * 5.5 << 0.12 * 5.5 << 0.40 * 5.8 << 0.09 * 5.2 << 0.1 * 4.2 << 0.07 * 11.2;
    regenData << 0.06 * 10.5 << 0.05 * 5.5 << 0.04 * 5.5 << 0.06 * 5.8 << 0.02 * 5.2 << 0.07 * 4.2 << 0.25 * 11.2;
    fossil->setData(ticks, fossilData);
    nuclear->setData(ticks, nuclearData);
    regen->setData(ticks, regenData);

    // 创建柱状图分组
    QCPBarsGroup *group = new QCPBarsGroup(ui->widget);

    // 设置柱状图分组的属性
    group->setSpacingType(QCPBarsGroup::stAbsolute); // 设置组内柱状图的间距，按像素
    group->setSpacing(2);                            // 设置较小的间距值，这样看起来更紧凑

    // 添加柱状图
    QList<QCPBars *> bars;
    bars << fossil << nuclear << regen;

    // 设置柱状图分组的属性
    foreach (QCPBars *bar, bars)
    {
        bar->setWidthType(
            QCPBars::wtPlotCoords); // 设置柱状图的宽度类型为以key坐标轴计算宽度的大小，其实默认就是这种方式
        bar->setWidth(bar->width() / bars.size()); // 设置柱状图的宽度大小
        group->append(bar);                        // 将柱状图加入柱状图分组中
    }
}

void GanttChart::customBarsChart()
{
    // 使用xAxis作为柱状图的value轴，yAxis作为key轴
    QCPAxis *valueAxis = ui->widget->xAxis;
    QCPAxis *keyAxis = ui->widget->yAxis;

    // 为柱状图设置一个文字类型的key轴，ticks决定了轴的范围，而labels决定了轴的刻度文字的显示
    QVector<double> ticks;
    QVector<QString> labels;
    ticks << 1 << 2 << 3 << 4 << 5;
    labels << QString::fromUtf8("网络1") << QString::fromUtf8("网络2") << QString::fromUtf8("网络3")
           << QString::fromUtf8("网络4") << QString::fromUtf8("网络5");
    QSharedPointer<QCPAxisTickerText> textTicker(new QCPAxisTickerText);
    textTicker->addTicks(ticks, labels); // 添加刻度

    // 设置key轴属性
    keyAxis->setTicker(textTicker);                       // 设置为文字轴
    keyAxis->setTickLabelRotation(0);                     // 轴刻度文字旋转度数
    keyAxis->setSubTicks(false);                          // 不显示子刻度
    keyAxis->setTickLength(0, 4);                         // 轴内外刻度的长度分别是0,4,也就是轴内的刻度线不显示
    keyAxis->setRange(0, 6);                              // 设置范围
    keyAxis->setUpperEnding(QCPLineEnding::esSpikeArrow); // 轴的末端样式

    // 设置value轴属性
    auto startTime = QDateTime::currentDateTime().toTime_t();
    auto endtime = QDateTime::currentDateTime().addSecs(3600).toTime_t();

    // 创建时间轴
    QVector<double> timeStamps;
    timeStamps.reserve(60);
    for (auto time = startTime; time < endtime; time += 60)
    {
        timeStamps.push_back(time);
    }

    valueAxis->setRange(startTime, endtime);        // 设置范围
    valueAxis->setPadding(20);                      // 轴的内边距，可以到QCustomPlot之开始（一）看图解
    valueAxis->setLabel(QString::fromUtf8("时间")); // 设置轴标签

    // 使用时间轴
    QSharedPointer<QCPAxisTickerDateTime> dateTimeTicker(new QCPAxisTickerDateTime);
    dateTimeTicker->setDateTimeFormat("yyyy-MM-dd\nhh:mm:ss"); // 设置时间显示格式
    valueAxis->setTicker(dateTimeTicker);                      // 设置刻度
    valueAxis->setUpperEnding(QCPLineEnding::esSpikeArrow);    // 轴的末端样式

    // 创建柱状图
    QCPBars *fossil = new QCPBars(keyAxis, valueAxis);
    setBarsChartProperty(fossil, QColor(0, 0, 255)); // 设置柱状图的属性

    QCPBars *nuclear = new QCPBars(keyAxis, valueAxis);
    QCPBars *regen = new QCPBars(keyAxis, valueAxis);
    setBarsChartProperty(nuclear, QColor(255, 0, 0));
    setBarsChartProperty(regen, QColor(0, 255, 0));

    // 添加数据
    QVector<double> fossilData, nuclearData, regenData;
    // fossilData << startTime << startTime << startTime << startTime << startTime;
    fossilData << startTime + 300 << startTime + 300 << startTime + 300 << startTime + 300 << startTime + 300 ;
    nuclearData << 900 << 900 << 900 << 900 << 900;
    regenData << 1200 << 1200 << 1200 << 1200 << 1200;

    fossil->setData(ticks, fossilData);
    nuclear->setData(ticks, nuclearData);
    regen->setData(ticks, regenData);

    // 设置堆积在其它柱状图上时的间距(像素)
    nuclear->setStackingGap(0); // 设置间距
    regen->setStackingGap(0);   // 设置间距

    // 设置柱状图堆叠
    nuclear->moveAbove(fossil); // 将nuclear移到fossil之上
    regen->moveAbove(nuclear);  // 将regen移到nuclear之上
}

void GanttChart::customBarsChart_wrapper()
{
    if (m_equipNetBars == nullptr)
    {
        // 创建柱状图
        m_equipNetBars = new EquipNetBars();

        // 初始化界面属性
        m_equipNetBars->initChartProperty(ui->widget);
        // 设置key、value轴
        m_equipNetBars->setAxis(ui->widget->yAxis, ui->widget->xAxis);
        // 初始化key轴
        m_equipNetBars->initKeyAxis(QVector<QString>() << QString::fromUtf8("网络1") << QString::fromUtf8("网络2")
                                                       << QString::fromUtf8("网络3") << QString::fromUtf8("网络4")
                                                       << QString::fromUtf8("网络5"));
        // 初始化value轴
        m_equipNetBars->initValueAxis(QDateTime::currentDateTime().toTime_t(),
                                      QDateTime::currentDateTime().addSecs(300).toTime_t());
        // 初始化柱状图数据
        m_equipNetBars->initBarData();
    }
}

void GanttChart::startTimer()
{
    if (m_timer == nullptr)
    {
        m_timer = new QTimer(this);
        connect(m_timer, &QTimer::timeout, this, &GanttChart::timerSlot);
    }

    // 添加柱状图数据
    if (m_equipNetBars)
    {
        m_equipNetBars->addBarData(0, 0, m_status);
    }

    // 启动定时器
    m_timer->start(500);
}

void GanttChart::timerSlot()
{
    if (m_equipNetBars)
    {
        // 更新当前时间
        m_equipNetBars->updateCurrentTime(QDateTime::currentDateTime().toTime_t());

        // 更新柱状图数据
        m_equipNetBars->updateBarData(0, ++m_continueTime);

        // 强制更新
        ui->widget->replot();
    }
}

void GanttChart::stopTimer()
{
    m_timer->stop();
}

void GanttChart::stateChanged(int state)
{
    // 状态改变
    m_status = state;
    m_continueTime = 0;

    // 添加柱状图数据
    if (m_equipNetBars)
    {
        m_equipNetBars->addBarData(0, 0, m_status);
    }
}

void GanttChart::setBarsChartProperty(QCPBars *bars)
{
    bars->setAntialiased(false);                        // 为了更好的边框效果，关闭抗齿锯
    bars->setName("Fossil fuels");                      // 设置柱状图的名字，可在图例中显示
    bars->setPen(QPen(QColor(255, 0, 0).lighter(130))); // 设置柱状图的边框颜色
    bars->setBrush(QColor(255, 0, 0));                  // 设置柱状图的画刷颜色
}

void GanttChart::setBarsChartProperty(QCPBars *bars, QColor color)
{
    bars->setAntialiased(false);                        // 为了更好的边框效果，关闭抗齿锯
    bars->setName("Fossil fuels");                      // 设置柱状图的名字，可在图例中显示
    bars->setPen(QPen(color.lighter(130)));             // 设置柱状图的边框颜色
    bars->setBrush(color);                              // 设置柱状图的画刷颜色
}
