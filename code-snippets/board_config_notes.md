# Board 配置与 GPIO 说明



本文件用于记录本人在 ESP32-S3 AIoT 语音终端项目中对 Board 配置、GPIO 接线和硬件适配层的理解。



## 1. 当前使用的 Board 方案



本项目使用的是原项目中的：



```text

bread-compact-wifi

```



对应路径：



```text

main/boards/bread-compact-wifi/

```



该目录中的关键文件包括：



```text

config.h

compact_wifi_board.cc

```



## 2. Board 层的作用



`boards` 目录可以理解为板级适配层。



同一个开源项目可以支持不同硬件板卡，例如：



```text

ESP32-S3 面包板版本

ESP32-S3 + LCD 版本

ESP32-S3 + 摄像头版本

其他厂商开发板版本

```



不同硬件板卡的差异主要体现在：



```text

麦克风 GPIO 不同

功放 GPIO 不同

屏幕类型不同

按钮 GPIO 不同

LED GPIO 不同

是否有摄像头不同

是否有 4G 模块不同

```



因此项目通过不同的 Board 子目录来适配不同硬件。



本项目实际使用的是：



```text

main/boards/bread-compact-wifi/

```



其他 Board 目录当前没有使用。



## 3. config.h 的作用



`config.h` 用于定义当前 Board 的硬件 GPIO 配置。



它决定了：



```text

I2S 麦克风使用哪些引脚

I2S 功放使用哪些引脚

I2C SDA / SCL 使用哪些引脚

按钮使用哪些引脚

LED 使用哪些引脚

```



硬件接线时，应优先参考当前 Board 的 `config.h`，而不是随意接线。



## 4. I2C 配置



本项目中 SHT30 温湿度传感器接入当前 Board 已有的 I2C 总线。



相关配置为：



```cpp

#define DISPLAY_SDA_PIN GPIO_NUM_41

#define DISPLAY_SCL_PIN GPIO_NUM_42

```



实际接线：



```text

SHT30 SDA → GPIO41

SHT30 SCL → GPIO42

SHT30 VCC → 3V3

SHT30 GND → GND

```



## 5. SHT30 地址说明



调试初期按照常见 SHT30 地址 `0x44` 读取失败。



串口日志显示：



```text

SHT30 probe failed at 0x44: ESP_ERR_NOT_FOUND

```



后续使用 `i2c_master_probe()` 同时探测 `0x44` 和 `0x45`，最终确认当前模块实际地址为：



```text

0x45

```



因此代码中固定使用：



```cpp

constexpr uint8_t SHT30_ADDR = 0x45;

```



## 6. compact_wifi_board.cc 的作用



`compact_wifi_board.cc` 是本项目二次开发最核心的文件之一。



它负责当前 Board 的具体硬件初始化，包括：



```text

初始化 I2C 总线

初始化显示对象

初始化按钮

返回音频 Codec 对象

返回 LED 对象

注册 LED MCP 工具

新增 SHT30 读取函数

注册 SHT30 MCP 工具

```



本项目中的 LED 控制和 SHT30 温湿度读取扩展，主要都集中在该文件中完成。



## 7. 当前项目中重点关注的文件



本项目中需要重点理解的文件：



```text

main.cc

application.cc

main/boards/bread-compact-wifi/config.h

main/boards/bread-compact-wifi/compact_wifi_board.cc

main/boards/common/lamp_controller.h

mcp_server.cc / mcp_server.h

audio/codecs/no_audio_codec.*

```



可以暂时忽略或只做了解的部分：



```text

其他未使用的 Board 目录

摄像头相关文件

4G 模块相关文件

LCD / 触摸屏相关文件

高级音频 Codec 芯片相关文件

OTA 具体实现细节

assets 资源细节

```



## 8. 总结



本项目的硬件适配核心思路是：



```text

config.h 定义 GPIO

compact_wifi_board.cc 根据 GPIO 初始化硬件

Application 通过 Board 抽象接口获取硬件能力

MCP 工具将硬件能力暴露给 AI 调用

```



因此，本项目的二次开发不是随意改代码，而是在当前 Board 层中增加外设能力，并通过 MCP 工具机制暴露给 AI 使用。



