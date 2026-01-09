//
// Created by admin on 26-1-8.
//

#ifndef EQUIPNETBARS_H
#define EQUIPNETBARS_H

#include <QObject>
#include <QVector>
#include "qcustomplot.h"

class EquipNetBars : public QObject
{
    Q_OBJECT

public:
    EquipNetBars();
    ~EquipNetBars();

    // 初始化界面属性
    void initChartProperty(QCustomPlot *customPlot);
    // 设置key、value轴
    void setAxis(QCPAxis *keyAxis, QCPAxis *valueAxis);
    // 初始化key轴
    void initKeyAxis(const QVector<QString> &keyAxisText);
    // 初始化value轴
    void initValueAxis(quint64 startTime, quint64 endTime);

    // 更新value轴
    void updateValueAxis(quint64 startTime, quint64 endTime);

    // 初始化柱状图数据
    bool initBarData();
    // 添加柱状图数据
    bool addBarData(int index, quint64 continueTime, int type);

    // 更新当前时间
    void updateCurrentTime(quint64 currentTime);
    // 更新柱状图数据
    void updateBarData(int index, quint64 continueTime);

private:
    // 缩放最小范围限制-存在问题
    void onWheelMinRangeLimit();
    // 移动最小范围限制-存在问题
    void onMoveMinRangeLimit();
    // 左侧范围限制保护
    void setLeftRangeLimit(const QCPRange &xRange);
    // 右侧范围限制保护
    void setRightRangeLimit(const QCPRange &xRange);

    // 设置柱状图属性
    void setBarsChartProperty(QCPBars *bars, QColor color);

    // 设置柱状图文字
    void setBarsChartText(QCPBars *bars, int index, const QVector<double> &barData, int type);
    // 更新柱状图文字
    void updateBarsChartText(QCPBars *bars, int index, quint64 continueTime);

private:
    // 根据类型设置颜色
    static const QColor &getColor(int type);
    // 将秒数转化为天时分秒
    static QString getTimeText(quint64 seconds);

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private:
    // 自定义绘图
    QCustomPlot *m_pCustomPlot = nullptr;

    // 坐标轴
    QCPAxis *m_pKeyAxis = nullptr;       // key轴
    QCPAxis *m_pValueAxis = nullptr;     // value轴

    // key轴文本
    QVector<QString> m_keyAxisText;
    QVector<double> m_keyAxisTicks;

    // value轴范围-总计
    quint64 m_startTime = 0;
    quint64 m_endTime = 0;

    // Value轴筛选范围
    qint64 m_filterStartTime = 0;
    qint64 m_filterEndTime = 0;

    // 当前柱状图
    QVector<QCPBars *> m_currentBarData;
    // 历史柱状图数据
    QHash<int, QVector<QCPBars *>> m_hashBarData;

    // 当前时间-用户计算标签位置
    quint64 m_currentTime = 0;
    // 当前柱状图持续时间-用户计算标签位置
    QVector<quint64> m_currentBarContinueTime;
    // 当前柱状图标签
    QVector<QCPItemText *> m_currentBarText;
    // 历史柱状图标签
    QHash<int, QVector<QCPItemText *>> m_hashBarText;
};

#endif // EQUIPNETBARS_H
