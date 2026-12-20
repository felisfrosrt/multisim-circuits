# multisim-circuits

NI Multisim 电子技术课程设计电路合集，用 Multisim 14 打开 .ms14 文件即可仿真。

## 1. 多功能数字钟

文件夹：digital-clock/，文件：DigitalClock.ms14

时、分、秒十进制显示（六位数码管）；24 小时制计时；手动校时按住 H 键调时、按住 M 键调分（短按可能被仿真漏检，建议按住或连按）；整点报时探头 X1。运行仿真，时钟从 00:00:00 开始计数。

## 2. 十字路口交通信号灯控制电路

文件夹：traffic-light/

8051 单片机控制，Timer0 定时。东西方向绿 27 秒、黄 3 秒、红 20 秒；南北方向绿 17 秒、黄 3 秒、红 30 秒，周期 50 秒。黄灯期间对方红灯 1 Hz 闪烁，双方向数码管倒计时显示。市电供电：变压器降压、整流、滤波、LM7805 稳压 5 V。

文件：TrafficLight.ms14（电路）、main.c（8051 程序源码）、TrafficLight.mcuprj / TrafficLight.mcuws（MCU 工程文件）。

## 3. 循环彩灯控制器

文件夹：color-light-controller/，文件：ColorLight.ms14

1、4 为红灯，2、5 为绿灯，3、6 为黄灯。顺时针 1→2→3→4→5→6→1 循环，逆时针相反。通电自动点亮并循环，顺/逆时针可选，循环频率可调，具有复位、暂停、继续按钮。市电供电，自行设计电源电路。

## 许可证

MIT License
