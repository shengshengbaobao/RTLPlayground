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

### 登录页

<img src="doc/screenshots/login.png" width="760" />

### 仪表盘

<img src="doc/screenshots/dashboard.png" width="860" />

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
- 起手模板：[`doc/themes/example.css`](doc/themes/example.css)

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
