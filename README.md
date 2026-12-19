<div align="center">

# 🌙 RTLPlayground · 7018-2.5G 定制版

**基于 [VIKINGYFY/RTLPlayground](https://github.com/VIKINGYFY/RTLPlayground) 的个人定制固件**

为 *光年微 7018-2.5G*（`F7008-2.5GPOE V1.2`，RTL8373N + RTL8224N，8×2.5G + 1×SFP+）打造

[上游项目](https://github.com/VIKINGYFY/RTLPlayground) · [设备文档](https://github.com/RTLPlayground/firmware/blob/main/doc/devices/F7008-2.5GPOE-V1.2.md) · [硬件改动 PR #524](https://github.com/RTLPlayground/firmware/pull/524)

</div>

---

## ✨ 这个版本多了什么

| | 特性 | 说明 |
|---|---|---|
| 🎨 | **童话风界面** | 燕麦底色、圆角卡片、糖果按钮、手绘感分隔线，全站中文化 |
| 🌗 | **主题上传** | 在网页里直接上传 CSS 换皮肤，**不用重新编译、不用刷机** |
| 📖 | **故事小屋** | 右下角浮窗，每次刷新换一个小故事 |
| 🔧 | **SFP 修复** | 光模块检测脚与指示灯修复**已合入上游**（PR #524） |
| ⚡ | **性能改进** | 跟随上游：减少送往 CPU 的 LLDP 报文、收敛 CPU 端口 VLAN 成员 |

## 📸 界面

固件内置两套主题：**燕麦童话**（浅色）与**星夜南瓜**（深色）。全部颜色、图标、装饰都由 CSS 变量和 emoji 实现，不引用任何外部字体或图片，因此不额外占用 Flash，断网也能正常显示。

### 🌾 燕麦童话（浅色）

<img src="doc/screenshots/login.png" width="760" />

<img src="doc/screenshots/dashboard.png" width="860" />

### 🎃 星夜南瓜（深色）

<img src="doc/screenshots/login-night.png" width="760" />

<img src="doc/screenshots/dashboard-night.png" width="860" />

在「系统 → 显示 → 主题」里切换即可，**跟随系统**会跟着操作系统的深浅色自动变。

| | 燕麦童话 `oat` | 星夜南瓜 `night` |
|---|---|---|
| 页面底色 | `#f6f0e4` | `#1a1625` |
| 卡片 | `#fffbf3` | `#231d33` |
| 主色 | `#e9a97f` 蜜桃南瓜橘 | `#e88a4a` 万圣南瓜橙 |
| 主色2 | `#9dbcaa` 雾松灰绿 | `#8b7cb8` 幽灵雾紫 |
| 辅色 | `#b4a7cf` 薰衣草 | `#f2c98a` 星光暖金 |
| 正文 / 次级 | `#4a4540` / `#7d766e` | `#f0e8d9` / `#a89fc2` |

字族统一走 `ui-rounded → HarmonyOS Sans SC → MiSans → PingFang SC → 系统圆体`，图标是 emoji 而不是图片，所以不额外占用 Flash。

> 手机端（≤820px）会自动关掉大半径的柔光装饰层，避免渐变溢出视口；桌面端保留完整光晕。

---

## 🚀 编译

需要 **SDCC 4.6.0**，`make` 会自动下载源码并打补丁（首次约 25 MB，国内网络偏慢）。

```bash
git clone https://github.com/shengshengbaobao/RTLPlayground.git
cd RTLPlayground
make CI=1 MACHINE=GUANGNIANWEI_7018_2_5G -j4
```

产物在 `output/GUANGNIANWEI_7018_2_5G/rtlplayground-*.bin`。

> 依赖：`gcc` `make` `jq` `pkg-config` `zlib1g-dev`。Ubuntu 上 `sudo apt install -y build-essential jq pkg-config zlib1g-dev` 一次装齐。

## 💾 刷机

1. 浏览器打开交换机后台，登录（默认密码 `1234`）
2. 「系统 → 固件」选择 `rtlplayground-*.bin` 上传
3. 出现 `OK: checksum verified, rebooting` 后**等待约 40 秒**，期间切勿断电

命令行方式：

```bash
curl -c ck -d 'pwd=1234' http://<交换机IP>/login
curl -b ck -F 'file=@rtlplayground-*.bin' http://<交换机IP>/upload
```

> ⚠️ **刷机过程中绝对不要断电。** RTL8373 的启动 ROM 只从 SPI Flash 取镜像，变砖只能拆机用编程器（CH341A + SOIC-8 夹子）救。
>
> ✅ 网页刷机**不会**冲掉配置和主题：固件写在 `0x80000` 起的暂存区，配置在 `0x70000`，主题在 `0x100000`。

## 🎨 主题上传

主题就是一段纯 CSS，通过后台右上角 **🎨** 按钮上传，上传完刷新即生效。

**限制与注意事项**

- 文件 ≤ **4608 字节**，超过会被固件直接拒绝（HTTP 400）
- 必须是 `multipart/form-data` 表单上传；直接 POST 裸文件会 400
- 主题样式**追加**在内置样式之后，覆盖内置规则需要 `!important`
- 不要引用外部图片/字体，设备访问不到外网
- 主题存在 SPI Flash 的 `0x100000` 起、48 KB 空间里，**和固件、配置互不影响**，刷机不会冲掉

**参考文件**

| 文件 | 用途 |
|---|---|
| [`doc/themes/7018-2.5G-themes.css`](doc/themes/7018-2.5G-themes.css) | 本机在用的完整双主题，拿来改最省事 |
| [`doc/themes/example.css`](doc/themes/example.css) | 最小骨架，带分区注释 |

拿 `7018-2.5G-themes.css` 起手的话，改这几处就能换风格：

```css
/* 1. 换配色：只改变量，其它地方自动跟着变 */
:root[data-theme="night"]{
  --bg:#1a1625;  --panel:#231d33;  --ac:#e88a4a;  --fg:#f0e8d9;
}

/* 2. 换导航图标：每条 #nv-xxx > span:last-child::before 对应一个菜单项 */
html[data-theme="night"] #nv-dash>span:last-child::before{content:"🏰 "}

/* 3. 换卡片徽章：.card:nth-of-type(10n+N)::before 是第 N 张卡的角标 */
html[data-theme="night"] .card:nth-of-type(10n+1)::before{content:"🎃"}
```


命令行上传：

```bash
curl -c ck -d 'pwd=1234' http://<交换机IP>/login
curl -b ck -F 'file=@my.css' 'http://<交换机IP>/theme?crc=<CRC16-ARC>'
```

CRC 为文件内容的 CRC-16/ARC（多项式 `0xA001`，初值 `0`）。用网页按钮上传时会自动算，无需手动处理。

## 🧩 常用命令

| 操作 | 命令 |
|---|---|
| 查看端口状态 | `GET /ports.json`、`GET /traffic.json` |
| 查看 VLAN | `GET /vlanlist.json` |
| 查看配置 | `GET /config` |
| 写入配置 | `POST /config`（multipart，需重启生效） |
| 固定 SFP 速率 | 配置里加一行 `sfp 9 2g5`，重启后保持 2.5G |
| 重启 | `GET /reset` |

> 本机默认网段是 `192.168.10.x`，若交换机被 DHCP 接管，去主路由的租约表里按 MAC `06:05:18:83:82:38` 找它的新地址。

## 🙏 致谢

- [RTLPlayground](https://github.com/RTLPlayground/firmware) — 上游项目与维护者
- [VIKINGYFY](https://github.com/VIKINGYFY/RTLPlayground) — 功能与性能改进分支
- 所有为 RTL8372/8373 平台贡献代码的人

## 📄 许可

遵循上游项目许可。

## 🔗 上游必读

RTLPlayground 是面向部分瑞昱 RTL8372、RTL8373 系列交换机的开源固件，提供中文网页管理界面，支持端口状态、VLAN、链路聚合、组播、ACL 和 SFP 信息等功能。具体支持情况请查看[设备列表](doc/supported_devices.md)及对应的设备说明。
## 刷机注意事项
- **核对 PCB 板号和硬件版本。** 相同外壳型号可能使用不同 PCB，请按实际板号选择固件。
- [编译目标表](doc/machine_targets.md)列出了型号与 PCB 的对应关系。公版或品牌未确认的型号归入 `OEM`。部分板号已去掉厂商前缀，旧版固件升级时可能提示板号不匹配，请先核实实物版本和接线差异。
- **推荐使用编程器直接刷写。** 先完整备份原厂 SPI Flash，再将对应 PCB 的固件镜像从 Flash 起始地址刷入。注意保留固件写入范围以外的 MAC 地址、校准数据等原有内容。
- 刷机过程中保持供电稳定。刷写错误或断电可能导致设备无法启动，恢复时可能需要编程器。
- 默认配置通过 DHCP 获取管理地址，等待分配期间可在同网段访问 `192.168.10.10`。默认密码为 `1234`，刷机后请及时修改。
- 网页管理使用 HTTP，建议仅在可信网络中访问，避免直接暴露到公网。
## SPI Flash 容量
- 固件镜像为 512 KiB。部分 4 Mbit（512 KiB）Flash 设备可以运行固件，但容量不足以使用固件网页升级。
- 网页升级需要至少 8 Mbit（1 MiB）Flash。更换芯片时推荐 16 Mbit（2 MiB）或更大容量，并核对设备资料、芯片电压、封装和读写模式。原厂芯片容量更大时，应结合设备的数据布局选择容量并保留原有数据。
项目资料中有以下 SPI Flash 型号的使用或兼容记录。
| 容量 | 型号 |
| --- | --- |
| 16 Mbit（2 MiB） | Winbond W25Q16JV、复旦微 FM25Q16A |
| 32 Mbit（4 MiB） | Winbond W25Q32JV、兆易创新 GD25Q32E |
不同设备使用的 SPI Flash 封装大小可能不同，常见的 SOP-8 有窄体和宽体等规格。选购时请核对原机芯片的封装尺寸、引脚、完整料号、供电电压和设备支持的读取模式。具体机型的芯片记录可查看[硬件改装说明](doc/mods.md)。
