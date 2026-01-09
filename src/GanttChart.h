//
// Created by admin on 26-1-8.
//

#ifndef GANTTCHART_H
#define GANTTCHART_H

#include <QWidget>
#include "qcustomplot.h"
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui
{
class GanttChart;
}
QT_END_NAMESPACE

class EquipNetBars;

class GanttChart : public QWidget
{
    Q_OBJECT

  public:
    explicit GanttChart(QWidget *parent = nullptr);
    ~GanttChart() override;

    // 通用柱状图
    void commonBarsChart();
    // 通用柱状图-X轴为数值Y轴为文字
    void commonBarsChart_XAxisIsNumber_YAxisIsText();
    // 柱状堆积图
    void barsStackedChart();
    // 柱状分组图
    void barsGroupedChart();

    // 自定义柱状图
    void customBarsChart();
    // 封装柱状图
    void customBarsChart_wrapper();
    // 启动定时器
    void startTimer();
    // 定时器槽函数
    void timerSlot();
    // 停止定时器
    void stopTimer();
    // 状态改变
    void stateChanged(int state);

    // 设置柱状图属性
    void setBarsChartProperty(QCPBars *bars);
    void setBarsChartProperty(QCPBars *bars, QColor color);

  private:
    Ui::GanttChart *ui;

    // 封装柱状图
    EquipNetBars *m_equipNetBars = nullptr;

    // 定时器
    QTimer *m_timer = nullptr;
    // 通联状态
    int m_status = 0;
    // 通联时间
    quint64 m_continueTime = 0;
};

#endif // GANTTCHART_H
