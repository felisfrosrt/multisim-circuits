# multisim-circuits

使用 NI Multisim 14 完成的电子技术课程设计电路合集，包含 4 个可独立打开并仿真的电路项目。

## 项目一览

| # | 项目 | 类型 | 设计内容 | 目录 |
| --- | --- | --- | --- | --- |
| 1 | 多功能数字钟 | 数字电路 | 24 小时计时、数码管显示、手动校时、整点报时 | [`digital-clock/`](digital-clock/) |
| 2 | 十字路口交通信号灯控制电路 | 单片机 | 8051 + Timer0 定时、倒计时显示、市电稳压电源 | [`traffic-light/`](traffic-light/) |
| 3 | 循环彩灯控制器 | 数字电路 | 六路彩灯顺/逆时针循环、频率可调、暂停与复位 | [`color-light-controller/`](color-light-controller/) |
| 4 | 自动日历表 | 数字电路 | 大月 31 天 / 小月 30 天 / 二月 28 天自动调节、日/月计数器级联、1 Hz 时钟 | [`auto-calendar/`](auto-calendar/) |

## 目录结构

```text
multisim-circuits/
├── digital-clock/
│   └── DigitalClock.ms14            # 多功能数字钟电路
├── traffic-light/
│   ├── TrafficLight.ms14            # 交通信号灯电路
│   ├── main.c                       # 8051 程序源码
│   ├── TrafficLight.mcuprj          # MCU 工程文件
│   └── TrafficLight.mcuws           # MCU 工作区文件
├── color-light-controller/
│   └── ColorLight.ms14              # 循环彩灯控制器电路
├── auto-calendar/
│   └── AutoCalendar.ms14            # 自动日历表电路
├── LICENSE
└── README.md
```

## 快速开始

1. 安装 NI Multisim 14。
2. 克隆本仓库：

   ```bash
   git clone https://github.com/felisfrosrt/multisim-circuits.git
   ```

3. 用 Multisim 打开对应目录下的 `.ms14` 文件。
4. 点击工具栏的运行按钮开始仿真。

> 交通信号灯项目请整体拷贝 `traffic-light/` 目录，`TrafficLight.ms14` 需要和 `main.c`、`TrafficLight.mcuprj`、`TrafficLight.mcuws` 放在同一文件夹内才能正常仿真。

## 1. 多功能数字钟

**文件：** [`digital-clock/DigitalClock.ms14`](digital-clock/DigitalClock.ms14)

**功能：**

- 时、分、秒六位数码管十进制显示
- 24 小时制计时
- 整点报时输出（探头 X1）

**操作说明：**

| 操作 | 作用 |
| --- | --- |
| 按住 `H` 键 | 调整小时 |
| 按住 `M` 键 | 调整分钟 |

运行仿真后，时钟从 `00:00:00` 开始计数。短按可能被仿真漏检，建议按住或连按。

## 2. 十字路口交通信号灯控制电路

**电路文件：** [`traffic-light/TrafficLight.ms14`](traffic-light/TrafficLight.ms14)  
**程序源码：** [`traffic-light/main.c`](traffic-light/main.c)  
**MCU 工程：** `traffic-light/TrafficLight.mcuprj`、`traffic-light/TrafficLight.mcuws`

由 8051 单片机控制，Timer0 定时，信号周期 50 秒，双方向数码管倒计时显示。

**配时方案：**

| 方向 | 绿灯 | 黄灯 | 红灯 |
| --- | --- | --- | --- |
| 东西方向 | 27 s | 3 s | 20 s |
| 南北方向 | 17 s | 3 s | 30 s |

**一个周期内的工作流程：**

| 周期内时间 | 东西方向 | 南北方向 |
| --- | --- | --- |
| 0–26 s | 绿灯 | 红灯 |
| 27–29 s | 黄灯 | 红灯 1 Hz 闪烁 |
| 30–46 s | 红灯 | 绿灯 |
| 47–49 s | 红灯 1 Hz 闪烁 | 黄灯 |

**硬件说明：**

- 控制器：8051AH，12 MHz 晶振，Timer0 方式 1 产生 50 ms 定时
- 倒计时显示：P1 输出东西方向、P2 输出南北方向（BCD 码）
- 信号灯输出：P3.0–P3.2 控制东西方向绿/黄/红，P3.3–P3.5 控制南北方向绿/黄/红
- 电源：市电经变压器降压、整流、滤波后，由 LM7805 稳压输出 5 V

## 3. 循环彩灯控制器

**文件：** [`color-light-controller/ColorLight.ms14`](color-light-controller/ColorLight.ms14)

**灯位与颜色：**

| 灯位 | 1 | 2 | 3 | 4 | 5 | 6 |
| --- | --- | --- | --- | --- | --- | --- |
| 颜色 | 红 | 绿 | 黄 | 红 | 绿 | 黄 |

**功能：**

- 通电后自动点亮并循环
- 顺时针顺序 `1 → 2 → 3 → 4 → 5 → 6 → 1`，逆时针顺序相反
- 循环方向可选（顺时针 / 逆时针）
- 循环频率可调
- 具有复位、暂停、继续按钮
- 市电供电，电源电路自行设计

## 4. 自动日历表

**文件：** [`auto-calendar/AutoCalendar.ms14`](auto-calendar/AutoCalendar.ms14)

由电子电路实现自动日历，能够完成大月 31 天、小月 30 天、二月 28 天的自动调节。

**电路组成：**

| 模块 | 实现方式 | 说明 |
| --- | --- | --- |
| 日计数器 | 两片十进制计数器级联 | 置数（复位）后为 1，按当月天数计数 |
| 月计数器 | 两片十进制计数器级联 | 12 循环计数 |
| 时钟脉冲 | 1 Hz 脉冲发生器 | 作为计数器 CP |

电路使用集成芯片与分立元件实现。

## 许可证

本项目采用 [MIT License](LICENSE)。
