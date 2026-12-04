# 光年微 7018-2.5G（F7008-2.5）刷机与主题操作手册

适用于：光年微（Guangnianwei）7018-2.5G / 主板丝印 F7008-2.5GPOE-V1.2
芯片：RTL8373N + RTL8224N ×4 + 网络变压器 RT4802SNE ×4，Flash W25Q64JVSSIQ（8 MB）
接口：8 × 2.5G RJ45 + 1 × SFP+，12V 1A，无风扇

固件基线：RTLPlayground（上游，原 `logicog/RTLPlayground`，2026-12 起改名 `RTLPlayground/firmware`）

> 本手册对应的固件是我的分支，**比上游多了「网页主题可上传」功能**，其余与上游一致。

---

## 一、先搞清楚三个「版本号」

开机后进网页「仪表盘」，右上「系统」卡片里有四行容易混：

| 显示名 | 例子 | 含义 |
|---|---|---|
| 主机名 | `7018-2-5G` | 可改，随便 |
| 硬件 | `Guangnianwei 7018-2.5G` | **机器型号**，来自上游 `machine/machines.json` 的 `friendly_name` |
| PCB | `F7008_2_5GPOE_V1_2` | **板号**，来自 `machines.json` 的 `pcb` 字段，就是把丝印 `F7008-2.5GPOE-V1.2` 的 `-` 和 `.` 换成 `_` |
| 固件 | `20261204-r19-f241547` | 编译时的时间戳 + 版本 + git 短哈希 |

三个名字是同一块板子的三个层次，不是三个不同型号：
**7018 = 整机型号，F7008 = PCB 版本，f241547 = 固件对应的代码版本。**

---

## 二、编译

### 2.1 需要什么

- Ubuntu 22.04 / 24.04（Linux 即可）
- `sdcc 4.6.0`（**不能用系统自带的**，Ubuntu 24.04 只有 4.2，编不过）
- `pkg-config`、`zlib1g-dev`、`jq`、`git`、`make`

```bash
sudo apt-get update
sudo apt-get install -y build-essential git jq pkg-config zlib1g-dev \
                        bison flex libboost-program-options-dev
```

`sdcc 4.6.0` 需要自己编（仓库里 `sdcc/` 目录有脚本，会自动下载 + 打 4 个补丁，约 25 MB，网慢要十几分钟）：

```bash
./sdcc/build.sh        # 产物在 toolchain/sdcc-<cksum>/，Makefile 会自动找到
```

### 2.2 编译

```bash
git clone https://github.com/shengshengbaobao/RTLPlayground.git
cd RTLPlayground
make CI=1 MACHINE=GUANGNIANWEI_7018_2_5G -j4
```

产物在 `output/GUANGNIANWEI_7018_2_5G/rtlplayground-*-GUANGNIANWEI_7018_2_5G.bin`，
**固定 524288 字节（512 KB）**。大小不对就是没编成功。

想改版本号：`make ... GIT_VERSION=v1.0` 。

---

## 三、刷机

### 3.1 网页刷（推荐）

1. 浏览器打开交换机后台（默认 `192.168.10.247`，密码 `1234`）
2. 「固件」页 → 选择 `.bin` → 上传
3. 页面提示 `OK: checksum verified, rebooting`
4. **等 30–60 秒**，别断电，别拔线

### 3.2 命令行刷

```bash
curl -c /tmp/ck -d 'pwd=1234' http://192.168.10.247/login
curl -b /tmp/ck -F "file=@rtlplayground-xxx.bin" http://192.168.10.247/upload
# 返回：OK: checksum verified, rebooting
```

### 3.3 刷机会不会丢配置？

**不会。** 镜像布局：

| 地址 | 内容 |
|---|---|
| `0x00000`–`0x6FFFF` | 固件主体 |
| `0x6F000` | 出厂默认配置（DHCP） |
| `0x70000`–`0x70FFF` | 你的配置（4 KB） |
| `0x80000`–`0xFFFFF` | 上传暂存区 |
| `0x100000`–`0x10FFFF` | **主题分区（本固件新增）** |

网页/`curl` 刷机只写 `0x00000`–`0x7FFFF` 里属于固件的那部分，**配置区和主题区都不动**。

> ⚠️ **编程器整片写入会连配置一起覆盖**：`0x6F000` 和 `0x70000` 都会变成出厂默认（`ip dhcp`），
> 机器起来后 IP 变成 DHCP 分配，不再是 `192.168.10.247`，会「以为砖了」。
> 救回来后在路由器 DHCP 列表里找 `7018-2-5G` 那台就是它。

---

## 四、主题（本固件独有）

### 4.1 它是什么

上游把样式表编译进固件，想换皮肤就得重编一次。本固件额外留了 48 KB 的 **flash 主题分区**，
可以从网页上传一个 CSS 文件覆盖外观，**不用重编、不用刷机**。

### 4.2 怎么用

网页右上角 🎨 按钮 → 选一个 `.css` 文件 → 它自动算 CRC 并上传。

成功：`OK: theme stored`
失败：`NO: theme checksum mismatch`（CRC 算错）/ `400 Request too large`（超过 4608 字节）

### 4.3 命令行上传

接口**只接受 multipart**，且必须自带 CRC（CRC-16/ARC，初值 0，就是 zip 用的那个）：

```python
def crc16(b):
    c = 0
    for x in b:
        c ^= x
        for _ in range(8):
            c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
    return c
```

```bash
CRC=$(python3 -c "import sys;b=open('my.css','rb').read();c=0
for x in b:
    c^=x
    for _ in range(8): c=(c>>1)^0xA001 if c&1 else c>>1
print(c)")
curl -b /tmp/ck -F "file=@my.css" "http://192.168.10.247/theme?crc=$CRC"
```

查询当前主题：`curl http://192.168.10.247/theme.json` → `{"present":1,"size":4404,"crc":60184}`

### 4.4 清除主题

上传一个小于 32 字节的文件（30 字节注释即可）：

```bash
printf '/* cleared */            \n' > /tmp/empty.css   # 要 >=32 字节
```

长度 < 32 → 视为「没有主题」，恢复内置外观。

### 4.5 硬限制（重要）

| 项 | 值 |
|---|---|
| 最大体积 | **4608 字节**（`THEME_SAFE_LEN`），超过直接 400 拒绝 |
| 最小体积 | 32 字节（小于等于等于清除）|
| 格式 | 纯文本 CSS，**不要引用外部资源**（没有网络、没有字体）|
| 生效方式 | 追加在内置样式之后，覆盖要写 `!important` |
| 危险 | **没有**。主题区在 0x100000，碰不到固件和配置 |

> 为什么卡 4608：早前有人传 5312 字节，httpd 在解析中途卡死，交换机 ping 都不通，只能断电。
> 根因没查清，所以直接加了前置闸门——**宁可不给传，也不给你砖**。

### 4.6 模板

仓库里 `doc/themes/example.css`（2455 字节）是可直接用的模板，六个区：

1. 配色变量（改这里最快）
2. 背景氛围光
3. 端口磁贴
4. 标题渐变
5. 控件与表格圆角
6. 右下角 emoji 装饰

改颜色只需要动第 1 区。可用变量：

```
--bg --panel --panel2 --bd --fg --fg2 --ac --acfg
--ok --bad --warn --cy --sel --shadow
--s10m --s100m --s500m --s1000m --s2g5 --s5g --s10g
--c1 --c2 --c3 --c4 --c5
```

---

## 五、配置（重启后不丢）

网页点「保存到 Flash」会把当前设置写进 `0x70000`。但有些设置**网页上没有、只能手写配置文件**。

### 5.1 典型例子：SFP 光口速率固定

光口默认每次开机都重新自动协商，某些模块（如华为 MA5671A 猫棒）只会协商到 1G。
想固定成 2.5G，需要在配置里加一行：

```
sfp 9 2g5
```

### 5.2 怎么写入

```bash
curl -b /tmp/ck http://192.168.10.247/config > /tmp/cfg
echo 'sfp 9 2g5' >> /tmp/cfg
curl -b /tmp/ck -F "file=@/tmp/cfg;filename=config.txt" http://192.168.10.247/config
curl -b /tmp/ck http://192.168.10.247/config | tail -1    # 回读确认
```

**写完必须重启才生效**（配置是开机时逐行当命令重放的）。

### 5.3 常用配置行

```
ip 192.168.10.247
gw 192.168.10.1
netmask 255.255.255.0
vlan 10 1 9
vlan 20 2 3 4 5 6 7 8
pvid 1 10
pvid 9 10
pvid 2..8 20
vlan 20 mgmt
sfp 9 2g5
eee on 8
stp on
```

> ⚠️ 手动加的行会被网页「保存到 Flash」**覆盖掉**（网页只提交它认识的那些设置）。
> 每次在网页保存过设置，都回去看一眼 `/config` 最后一行还在不在。

---

## 六、救砖

### 6.1 先判断是不是真砖

| 现象 | 判断 |
|---|---|
| 网页打不开，但网口灯还亮、交换机仍能转发（家里网没断）| **不是砖**，只是 IP 变了 |
| 网页打不开，端口灯全灭 | 可能真砖 |
| 上电后 30 秒内 8 个网口灯依次闪一下 | 说明固件在跑，只是网络配置问题 |

**先做的事**：登录路由器看 DHCP 客户端列表，找主机名 `7018-2-5G`，拿到它的 IP 直接访问。

### 6.2 真砖了怎么救

RTL8373 的启动 ROM 只从 SPI flash 前 2 字节预取镜像，**没有串口下载模式、没有 USB 恢复**。
唯一救法是用编程器重写 flash：

1. 拆机，找到丝印 `W25Q64JVSSIQ` 的 8 脚 SOIC 芯片
2. SOIC-8 测试夹（**宽体 208 mil**）夹上去，接 CH341A
3. `flashrom -p ch341a_spi -r backup.bin` 先把坏镜像读出来备份
4. `flashrom -p ch341a_spi -w good.bin` 写入一个已知能用的 512 KB 镜像
5. 装回，上电

> 用风枪焊下来再焊回去风险大，**优先用夹子在线刷**。

### 6.3 救回来之后

编程器整片写入会把配置区重置成 `ip dhcp`，所以：

1. 去路由器 DHCP 列表找它
2. 打开网页，重新设置 IP / VLAN / 光口速率
3. 点「保存到 Flash」
4. 如果手写过 `sfp 9 2g5` 之类的行，重新写一遍

---

## 七、已知限制

| 限制 | 说明 |
|---|---|
| 36 秒内只能处理一个 TCP 请求 | 浏览器挂着旧连接时，新的请求会排队。等 30 秒或强制刷新即可 |
| 主题 ≤ 4608 字节 | 见 4.5 |
| 面板 `9(10G)` 灯 | 由 SFP 模块自己驱动，不受交换机 LED 控制器控制（这是硬件设计）|
| `SFP` 灯 | 已由固件驱动，插模块亮、拔掉灭 |
| 无电池时钟 | 断电后时间丢失，联网后从 NTP 重新获取 |
| 配置区只有 4 KB | 塞太多命令会写不进去 |

---

## 八、上游更新了怎么办

### 8.1 我的分支能不能跟上

**能，而且很简单。** 我的分支 = 上游 + 4 个文件（`httpd/httpd.c`、`html/index.html`、`html/login.html`、`doc/themes/example.css`）。

```bash
# 在一个干净的 clone 里
git remote add upstream https://github.com/RTLPlayground/firmware.git
git fetch upstream main
git merge upstream/main     # 或者 git rebase upstream/main
```

- 上游**没动**这 4 个文件 → 自动合并，零冲突，直接编
- 上游**动了** `httpd/httpd.c` → 大概率只有一处小冲突（上游偶尔会改结构体字段名），照上游改
- 上游**重写了** `html/index.html` → 皮肤会冲突，需要重新对一遍（这是最容易冲突的地方，上游 11 月就整页重写过一次，从 47 KB 变成 35 KB）

### 8.2 只想要上游、不要皮肤

```bash
git checkout upstream/main
```
皮肤就没了，但功能一切正常。

### 8.3 主题功能本身有没有被上游合并

目前**没有**。上游维护者认为「允许用户上传 CSS 是个灾难」（PR #1086 的评论）。

所以这个功能只存在于我的分支里，**上游更新不会自带**，要跟上就必须保留那 4 个文件。

### 8.4 实用建议

- 想长期跟进上游 → 只用上游，皮肤当作临时装饰（主题上传功能会没有）
- 想要主题 → 锁一个我验证过的版本，等上游有大功能更新（比如新机型、性能优化）再手动合一次
- 两者都想要 → 每次上游更新后，编一次、刷一次、确认三项：配置还在、9 个端口正常、主题能传

---

## 九、速查

```bash
# 版本信息
curl -s http://192.168.10.247/information.json | jq .

# 端口状态
curl -s http://192.168.10.247/ports.json | jq .
curl -s http://192.168.10.247/traffic.json | jq .

# 配置
curl -b /tmp/ck http://192.168.10.247/config

# 主题
curl -s http://192.168.10.247/theme.json

# 命令日志（排错用）
curl -b /tmp/ck http://192.168.10.247/cmd_log

# 重启
curl -b /tmp/ck -X POST http://192.168.10.247/reset
```

---

*本手册随固件一起维护。有问题把「仪表盘截图 + `information.json` 全文」发出来，排错快十倍。*
