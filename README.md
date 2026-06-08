# ESP32-S3 AIoT 语音终端二次开发记录



本仓库用于记录本人基于开源项目 `xiaozhi-esp32` 的 ESP32-S3 AIoT 语音终端复现、硬件接线、编译烧录、问题排查与二次开发过程。



本仓库不包含完整原项目源码，仅整理本人在复现和二次开发过程中的文档、关键代码片段、调试记录和 Demo 验证结果。完整源码请参考原开源项目。



## 项目目标



基于 ESP32-S3 搭建一个具备语音交互、设备控制和环境感知能力的 AIoT 终端，完成从开源项目复现到二次开发验证的完整流程。



本项目重点不是从零实现完整语音系统，而是围绕实际硬件完成以下能力验证：



* ESP-IDF 环境搭建与项目编译烧录

* ESP32-S3 硬件接线与模块调试

* I2S 麦克风输入与 I2S 功放输出验证

* WiFi 配网与设备激活

* MCP 工具机制理解与扩展

* LED 语音控制功能验证

* SHT30 温湿度传感器读取与 AI 工具调用

* 串口日志排查与调试记录整理



## 硬件组成



* ESP32-S3 开发板

* ICS43434 I2S 数字麦克风

* HT517 I2S 功放模块

* 喇叭

* RGB LED 模块

* SHT30 温湿度传感器

* 面包板、杜邦线、Type-C 数据线



## 已实现功能



### 1. 基础语音 Demo



完成 ESP32-S3 端语音交互基础 Demo，包括：



* 语音唤醒

* 麦克风输入

* AI 回复

* 喇叭播放

* WiFi 自动连接

* 设备激活与服务器连接



### 2. LED 语音控制



基于项目已有 MCP 工具机制，接入 RGB LED 单色通道，实现语音控制 LED 开关。



验证结果：



* 语音指令“打开灯”后，LED 点亮

* 语音指令“关闭灯”后，LED 熄灭

* 设备不依赖串口监视器，可上电后独立运行



### 3. SHT30 温湿度读取



新增 SHT30 温湿度读取逻辑，通过 I2C 读取环境温湿度数据。



本模块实际 I2C 地址为 `0x45`，初始按常见地址 `0x44` 探测失败，后通过 `i2c_master_probe()` 定位到实际地址为 `0x45`。



验证结果：



```text

SHT30 temperature: 26.51 C, humidity: 46.91 %

SHT30 test OK: 26.51 C, 46.91 %

```



### 4. SHT30 MCP 工具封装



将 SHT30 读取能力封装为 MCP 工具：



```text

self.sht30.get_env

```



实现语音查询真实环境温湿度：



```text

用户：读取当前温湿度

AI 调用：self.sht30.get_env

ESP32：读取 SHT30 温湿度

AI 回复：当前温度和湿度

```



## 项目结构



```text

esp32-s3-xiaozhi-mcp-extension/

├── README.md

├── docs/

│   └── 项目复现与二次开发完整记录.md

├── code-snippets/

│   ├── sht30_mcp_tool.cpp

│   ├── led_mcp_tool_notes.md

│   └── board_config_notes.md

├── images/

│   ├── hardware_overview.jpg

│   ├── sht30_success_log.png

│   ├── mcp_tool_call_log.png

│   └── wiring_photo.jpg

└── demo/

    └── demo_video_link.md

```



## 关键代码说明



本项目二次开发主要集中在：



```text

main/boards/bread-compact-wifi/config.h

main/boards/bread-compact-wifi/compact_wifi_board.cc

```



其中：



* `config.h`：用于确认 GPIO 接线配置

* `compact_wifi_board.cc`：用于初始化当前 Board 的硬件能力，并注册 LED / SHT30 MCP 工具

* `mcp_server`：用于注册 AI 可调用的本地工具

* `audio`：负责 I2S 麦克风输入和 I2S 功放输出

* `display`：负责显示抽象，当前未接 OLED 时使用 `NoDisplay` 占位



## 调试问题记录



完整调试过程见：



```text

docs/项目复现与二次开发完整记录.md

```



主要问题包括：



* ESP-IDF 环境激活异常

* 新 CMD 窗口中需要重新执行 `export.bat`

* 在 ESP-IDF 框架目录执行 `idf.py` 导致 `Current directory is not buildable`

* 手机热点与 ESP32 AP 配网冲突

* 喇叭无声，最终定位为接线接反

* OLED 未接导致显示初始化失败，后使用 `NoDisplay` 占位

* SHT30 默认地址 `0x44` 读取失败，最终确认实际地址为 `0x45`

* MCP 工具注册后，AI 成功调用 `self.sht30.get_env`



## Demo 视频



Demo 视频链接见：



```text

demo/demo_video_link.md

```



建议 Demo 内容包括：



* 语音唤醒

* LED 语音开关

* 语音查询 SHT30 温湿度

* 串口显示 MCP 工具调用日志

* AI 语音返回真实温湿度



## 项目收获



通过本项目，完成了从开源项目复现到二次开发验证的完整流程，重点提升了以下能力：



* ESP-IDF 环境搭建、编译、烧录、串口监视

* ESP32-S3 硬件模块接线与调试

* I2S 音频链路理解

* I2C 传感器读取与地址排查

* MCP 工具机制理解与扩展

* 串口日志分析与问题定位

* 调试过程文档化与 Demo 输出



