# ESP8266 远程功率监测 INA226

基于 ESP8266、INA226、电量显示 OLED 和 Blinker App 的远程功率监测与输出控制方案。

## 功能概览

- 监测输入总线电压、分流电流、瞬时功率、累计电量
- 自动低压保护：当电压 ≤ 19.8V 时关闭 D6/D7 输出
- 2 路 MOS 控制输出：D6、D7
- PWM 风扇温控：D5，根据控制器温度自动调速
- OLED 显示：电压、电流、功率、mAh、峰值功率、温度、电量图标
- 支持 Blinker APP 实时显示与远程控制
- 支持小爱音箱电源类控制
- 触摸按键 D8：短按/双击开关屏幕，长按重启
- 清除累积数据按钮：Button6 清除峰值功率和累计能量数据

## 硬件说明

- 主控：ESP8266
- 电流传感器：INA226
- 电压采样：INA226 总线电压
- 电流采样电阻：0.002Ω，校准最大电流约 40A
- 屏幕：128x64 OLED（U8g2 软件 I2C）
- 温度测量：基于 A0 的 NTC 热敏电阻
- 控制输出：D6、D7
- 风扇 PWM：D5
- 触摸按键：D8

### 推荐 PCB 配置

- 24V 铅酸系统（2 串 12V）或 6 串三元锂电池配置
- 4P MOS 防倒灌电路
- 板载 DC-DC 模块：36V 输入，5V 输出，建议使用 XL4015（最大 5A 输出）

## 软件依赖

- Blinker 库
- INA226 库
- U8g2 库
- Arduino ESP8266 栈（ESP8266/Arduino 2.5.0 及以上）

## 代码文件

- `wireless_meter/wireless_meter.ino`

## 主要引脚定义

- `D5`：风扇 PWM 输出（手动/自动模式）
- `D6`：MOS 输出 1
- `D7`：MOS 输出 2
- `A0`：NTC 温度采集
- `D8`：触摸按键

## 配置方式

编辑 `wireless_meter/wireless_meter.ino` 中的网络和 Blinker 授权信息：

```cpp
char auth[] = "bilingker密匙";
char ssid[] = "无线名称";
char pswd[] = "无线密码";
```

然后上传程序到 ESP8266。

## Blinker APP 组件建议

代码中使用了以下 Blinker 组件 ID：

- `btn-2fg`：手动关闭/自动模式输出 1
- `btn-3fg`：风扇手动/自动模式切换
- `btn-4fg`：OLED 屏幕开/关
- `btn-5fg`：手动关闭/自动模式输出 2
- `btn-clean`：清除峰值与累计数据
- `tem-1`：设备温度显示
- `BusVoltage`：总线电压
- `ShuntCurrent`：分流电流
- `BusPower`：瞬时功率
- `CapaPower`：累计电量
- `Da`：累计能量 (Wh)
- `BusPower1`：峰值功率
- `DATAtemp1`：温度 / 备选数据
- `DATAgl`：数据存储上传

> 以上组件名应与 APP 中“数据键名”一致。

## 小爱音箱控制示例

如果你需要使用小爱语音控制，请在小爱动作和触发器中添加相应配置。

动作配置示例：

```json
[
  {"cmd":{"btn-2fg":"on"},"text":"打开?name"},
  {"cmd":{"btn-2fg":"off"},"text":"关闭?name"}
]
```

触发器配置示例：

```json
[
  {"source":"switch","source_zh":"开关状态","state2":["on","off"],"state_zh":["打开","关闭"]}
]
```

## 使用说明

1. 启动后，设备通过 Blinker 连接 WiFi。
2. 程序会自动读取 INA226 的电压、电流和功率数据。
3. 当 `BusVoltage <= 19.8V` 时，自动关闭 D6 和 D7 输出进行低压保护。
4. 风扇根据温度 `tem11` 自动调整：
   - 40℃–42℃：低速
   - 42℃–43℃：中速
   - 43℃–45℃：高速
   - >45℃：全速
5. D8 触摸按键操作：
   - 单击/双击：切换屏幕显示
   - 长按：重启设备
6. APP 中点击 `btn-clean` 可以清除峰值功率、累计电量和累计能量数据。

## 版本说明

- 适配 24V 铅酸系统时，保留温湿度传感器 D7、一路 MOS 输出 D6、风扇 PWM D5、NTC 温度 A0
- 适配 6 串三元锂电系统时，使用 D5 PWM、D6/D7 控制两路输出

## 参考链接

- [ESP8266 远程功率监测 INA226 - 立创开源硬件平台](https://oshwhub.com/zhou1236/ESP8266yuan-cheng-gong-shuai-jia)
- [ESP 系列项目 - Gitee](https://gitee.com/zhouzhou12368/esp-series/tree/master/)
