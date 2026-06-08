# LED MCP 工具扩展说明



本文件用于记录本人在 ESP32-S3 AIoT 语音终端项目中对 LED 控制功能的二次开发理解与验证过程。



## 1. 功能目标



在基础语音 Demo 跑通后，基于项目已有的 MCP 工具机制，接入 RGB LED 模块的单色通道，实现语音控制 LED 开关。



该功能用于验证：



```text

自然语言输入

→ AI 理解用户意图

→ 调用 MCP 工具

→ ESP32-S3 执行 GPIO 控制

→ LED 状态变化

```



## 2. 硬件接线



本次使用 RGB LED 模块的单色通道作为普通 LED 进行测试。



接线方式：



```text

RGB LED GND → ESP32-S3 GND

RGB LED R   → LAMP_GPIO

```



其中 `LAMP_GPIO` 来自当前 Board 的配置文件：



```text

main/boards/bread-compact-wifi/config.h

```



实际接线时应以当前项目选中的 Board 配置为准。



## 3. 相关代码位置



LED 控制相关代码主要涉及：



```text

main/boards/common/lamp_controller.h

main/boards/bread-compact-wifi/config.h

main/boards/bread-compact-wifi/compact_wifi_board.cc

```



其中：



* `config.h`：定义 LED 使用的 GPIO

* `lamp_controller.h`：封装 LED 控制能力

* `compact_wifi_board.cc`：在当前 Board 初始化时注册 LED MCP 工具



## 4. MCP 工具注册



在 `compact_wifi_board.cc` 的 `InitializeTools()` 中创建 `LampController`：



```cpp

void InitializeTools() {

    static LampController lamp(LAMP_GPIO);

}

```



该对象创建后，会注册 LED 相关 MCP 工具。



串口日志中可以看到类似输出：



```text

MCP: Add tool: self.lamp.get_state

MCP: Add tool: self.lamp.turn_on

MCP: Add tool: self.lamp.turn_off

```



说明 LED 工具已经成功注册。



## 5. 功能验证



语音测试：



```text

打开灯

关闭灯

```



实际现象：



```text

打开灯 → LED 点亮

关闭灯 → LED 熄灭

```



验证结果说明：



```text

AI 可以通过 MCP 工具调用 ESP32-S3 本地硬件能力，实现自然语言控制外设。

```



## 6. 项目意义



LED 控制功能虽然较简单，但它完成了“AI 工具调用 → GPIO 输出 → 硬件状态变化”的闭环，是后续扩展传感器、继电器、执行器等外设能力的基础。



在本项目中，LED 控制属于设备控制类工具；后续接入的 SHT30 温湿度读取属于环境感知类工具。二者结合后，可以体现设备既能执行控制，也能读取真实环境数据。



