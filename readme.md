# 1.0.0
版本：V1.0.0
时间：2026-01-09
环境：
1. CMake 3.20
2. Qt5.12.12 MSVC2017
3. CLion2025.1
4. MSVC 2019
功能：
1. 实现基本柱状图标绘 `void commonBarsChart();`
2. 实现横向基本柱状图标绘 `void commonBarsChart_XAxisIsNumber_YAxisIsText();`
3. 实现基本堆叠柱状图标绘 `void barsStackedChart();`
4. 实现分组柱状图标绘 `void barsGroupedChart();`
5. 实现自定义堆叠柱状图标绘 `void customBarsChart();`
6. 实现封装堆叠柱状图标绘 `void customBarsChart_wrapper();`
   1. 初始化柱状图
      1. 创建柱状图对象
      2. 初始化界面属性接口
      3. 设置坐标轴
      4. 初始化Key轴
      5. 初始化Value轴
      6. 初始化柱状图数据
   2. 创建定时器
      1. 开始对象进行绘制
      2. 更新相关属性
      3. 实现对柱状图的属性
   3. 界面交互保护
      1. 拖动限制
      2. 缩放限制
      3. 标签优化
7. 界面显示优化
8. 最终界面样式![界面样式](attachment\screenshot\V1.0.0-软件界面.png)