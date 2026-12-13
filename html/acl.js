"use strict";

var ACL_LABELS = {
    en: {
        acl_rules: "ACL rules",
        acl_rule: "Rule",
        acl_mode: "Mode",
        acl_ingress: "Ingress ports",
        acl_matches: "Match all",
        acl_actions: "Actions",
        acl_template: "Template",
        acl_intro:
            "Rules apply immediately. Use Save to flash to keep changes after reboot.",
        acl_order:
            "Lower numbered rules win for each action type. AND entries extend the preceding rule.",
        acl_editor: "Add or replace a rule",
        acl_normal: "Normal",
        acl_not: "Invert match (NOT)",
        acl_and: "Join previous (AND)",
        acl_ingress_note:
            "Ingress ports: leave all unchecked to apply to every front panel port.",
        acl_add_match: "Add match",
        acl_add_action: "Add action",
        acl_new: "New rule",
        acl_limits:
            "Each entry allows 14 words and 126 bytes. Split larger matches into following AND entries; incompatible templates also require AND.",
        acl_interrupt_note:
            "A rule with only interrupt or GPIO actions drops matching frames. Add Permit to keep forwarding.",
        acl_default: "Unmatched traffic",
        acl_default_permit: "Permit on all ports",
        acl_default_drop: "Drop on selected ports",
        acl_default_note:
            "Any matching rule allows traffic through the default policy. Allow management traffic before dropping unmatched traffic on your management port.",
        acl_meters: "Meters",
        acl_meter: "Meter",
        acl_rate: "Rate",
        acl_units: "Units",
        acl_burst: "Burst",
        acl_ifg: "Include IFG",
        acl_pps: "packets/s",
        acl_meter_note:
            "Rate 0–16777215; burst 0–268435455 bytes (kbps) or packets (pps). A zero burst passes nothing. IFG includes preamble and inter-frame gap.",
        acl_selectors: "Field selectors",
        acl_selector: "Selector",
        acl_format: "Format",
        acl_offset: "Byte offset",
        acl_field_note:
            "Select 16 bits at a byte offset (0–255) into the selected header or payload.",
        acl_format_off: "Off",
        acl_format_raw: "Frame after VLAN tags",
        acl_format_llc: "LLC header",
        acl_format_ipv4: "IPv4 header",
        acl_format_arp: "ARP header",
        acl_format_ipv6: "IPv6 header",
        acl_format_ip: "IP payload (L4 header)",
        acl_format_l4: "TCP/UDP payload",
        acl_counters: "Counters",
        acl_counter: "Counter",
        acl_counter_mode: "Mode",
        acl_width: "Width (bits)",
        acl_pair: "Counter pair",
        acl_bytes: "Bytes",
        acl_packets: "Packets",
        acl_reset: "Reset all counters",
        acl_counter_note:
            "Mode and width apply to each adjacent pair. 64 bit mode combines both counters.",
        acl_gpio: "ACL GPIO",
        acl_gpio_note:
            "Taking over GPIO 52, 53, 54 or 30 removes its board function. Check the board wiring before enabling a pin.",
        acl_pin_0: "Pin 0 (GPIO 52)",
        acl_pin_1: "Pin 1 (GPIO 53)",
        acl_pin_2: "Pin 2 (GPIO 54)",
        acl_pin_3: "Pin 3 (GPIO 30)",
        acl_polarity: "Polarity",
        acl_high: "High",
        acl_low: "Low",
        acl_status: "Hardware status",
        acl_hit: "Hit indicators (hex)",
        acl_exceeded: "Meters exceeded",
        acl_none: "None",
        acl_status_note:
            "Meter exceeded flags remain set until cleared by the CLI.",
        acl_empty: "No ACL rules configured.",
        acl_all_ports: "All ports",
        acl_any: "Any frame",
        acl_rule_count: "{n} / 64 rules",
        acl_delete_q: "Delete ACL rule {n}?",
        acl_delete_note:
            "Following AND entries joined to this rule are removed too.",
        acl_replace_q: "Replace ACL rule {n}?",
        acl_immediate:
            "The rule takes effect immediately; following AND entries remain joined to it.",
        acl_default_q: "Apply the default ACL policy?",
        acl_gpio_q: "Apply ACL GPIO settings?",
        acl_reset_q: "Reset all ACL counters?",
        acl_invalid:
            "Enter a valid value within the field’s range. Hexadecimal values omit 0x; ranges use a hyphen.",
        acl_ports_err: "Select at least one valid front panel port.",
        acl_conflict:
            "These fields or actions conflict. Use one action of each kind; additional police meters occupy the C-VLAN and S-VLAN action slots.",
        acl_and_actions: "An AND entry cannot have actions.",
        acl_need_action: "Add at least one action.",
        acl_too_long:
            "The entry exceeds 14 words or 126 bytes. Split its matches into following AND entries.",
        acl_predecessor:
            "An AND entry needs an existing rule immediately before it.",
        acl_dmac: "Destination MAC",
        acl_smac: "Source MAC",
        acl_ethertype: "EtherType (hex)",
        acl_vlan: "C-VLAN ID / range",
        acl_pri: "C-tag priority",
        acl_cfi: "C-tag CFI",
        acl_svlan: "S-VLAN ID / range",
        acl_spri: "S-tag priority",
        acl_sdei: "S-tag DEI",
        acl_tagged: "C-tag present",
        acl_untagged: "C-tag absent",
        acl_stagged: "S-tag present",
        acl_pppoe: "PPPoE session",
        acl_nonip: "Non-IP",
        acl_arp: "ARP",
        acl_ipv4: "IPv4",
        acl_ipv6: "IPv6",
        acl_tcp: "TCP",
        acl_udp: "UDP",
        acl_icmp: "ICMP / ICMPv6",
        acl_igmp: "IGMP",
        acl_l4other: "Other IP protocol",
        acl_sip: "Src IPv4 / prefix / range",
        acl_dip: "Dst IPv4 / prefix / range",
        acl_sip6: "Src IPv6 low 32 bits",
        acl_dip6: "Dst IPv6 low 32 bits",
        acl_proto: "IPv4 protocol number",
        acl_tos: "IPv4 ToS (hex)",
        acl_sport: "Src L4 port / range",
        acl_dport: "Dst L4 port / range",
        acl_field: "Custom field (hex)",
        acl_valid: "Valid field selector",
        acl_permit: "Permit",
        acl_drop: "Drop",
        acl_redirect: "Redirect to ports",
        acl_copy: "Copy to ports",
        acl_mirror: "Mirror to ports",
        acl_isolate: "Restrict to ports",
        acl_cpu: "Send to CPU",
        acl_trap: "Trap to CPU",
        acl_int: "Internal",
        acl_ext: "External",
        acl_both: "Both",
        acl_setvlan: "Classify into C-VLAN",
        acl_outvlan: "Outgoing C-VID",
        acl_cvidfromsvid: "C-VID from S-VID",
        acl_setsvlan: "Classify into S-VLAN",
        acl_outsvlan: "Outgoing S-VID",
        acl_svidfromcvid: "S-VID from C-VID",
        acl_tag: "Add C-tag",
        acl_untag: "Remove C-tag",
        acl_keeptag: "Keep received C-tag",
        acl_keepremark: "Keep C-tag, remark PCP",
        acl_priority: "Internal priority",
        acl_pcp: "Remark PCP",
        acl_dscp: "Remark DSCP",
        acl_police: "Police with meters",
        acl_count: "Count in counter",
        acl_interrupt: "Raise interrupt",
        acl_gpio_pin: "Pulse ACL GPIO",
        acl_bypass: "Bypass",
        acl_storm: "Storm control",
        acl_stp: "STP source check",
        acl_v_lan: "VLAN ingress filter",
    },
    zh: {
        acl_rules: "ACL 规则",
        acl_rule: "规则编号",
        acl_mode: "模式",
        acl_ingress: "入端口",
        acl_matches: "匹配条件",
        acl_actions: "动作",
        acl_template: "硬件模板",
        acl_intro: "规则立即生效，点击「保存到 Flash」可在重启后保留。",
        acl_order:
            "规则编号越小，同类动作的优先级越高。AND 条目附加到上一条规则。",
        acl_editor: "添加或替换规则",
        acl_normal: "普通",
        acl_not: "反向匹配（NOT）",
        acl_and: "与上一条组合（AND）",
        acl_ingress_note: "留空表示匹配所有面板入端口。",
        acl_add_match: "添加条件",
        acl_add_action: "添加动作",
        acl_new: "新建规则",
        acl_limits:
            "每条最多 14 个参数词和 126 字节。可用 AND 条目组合更长或采用不同模板的条件。",
        acl_interrupt_note:
            "仅配置中断或 GPIO 动作时，匹配帧会被丢弃。可添加「允许」动作保持转发。",
        acl_default: "未匹配流量",
        acl_default_permit: "所有端口允许",
        acl_default_drop: "在所选入端口丢弃",
        acl_default_note: "在管理端口丢弃未匹配流量前，请先允许管理流量。",
        acl_meters: "流量计量器",
        acl_meter: "计量器",
        acl_rate: "速率",
        acl_units: "单位",
        acl_burst: "突发量",
        acl_ifg: "计入帧间开销",
        acl_pps: "包/秒",
        acl_meter_note:
            "突发量以字节或包计，取决于速率单位。突发量为零时不放行。",
        acl_selectors: "自定义字段选择器",
        acl_selector: "选择器",
        acl_format: "格式",
        acl_offset: "字节偏移",
        acl_field_note: "从选中的包头或载荷偏移处提取 16 位。",
        acl_format_off: "关闭",
        acl_format_raw: "VLAN 标签后的帧",
        acl_format_llc: "LLC 头",
        acl_format_ipv4: "IPv4 头",
        acl_format_arp: "ARP 头",
        acl_format_ipv6: "IPv6 头",
        acl_format_ip: "IP 载荷",
        acl_format_l4: "TCP/UDP 载荷",
        acl_counters: "计数器",
        acl_counter: "计数器",
        acl_counter_mode: "计数模式",
        acl_width: "位宽",
        acl_pair: "计数器对",
        acl_bytes: "字节",
        acl_packets: "包",
        acl_reset: "清零所有计数器",
        acl_counter_note:
            "计数模式与位宽按相邻两项配置，64 位模式合并一对计数器。",
        acl_gpio: "ACL GPIO",
        acl_gpio_note:
            "启用 ACL GPIO 会接管该引脚的板级功能。请先确认板型接线。",
        acl_pin_0: "引脚 0（GPIO 52）",
        acl_pin_1: "引脚 1（GPIO 53）",
        acl_pin_2: "引脚 2（GPIO 54）",
        acl_pin_3: "引脚 3（GPIO 30）",
        acl_polarity: "极性",
        acl_high: "高",
        acl_low: "低",
        acl_status: "硬件状态",
        acl_hit: "命中标志（十六进制）",
        acl_exceeded: "超限的计量器",
        acl_none: "无",
        acl_status_note: "超限标志会保留到 CLI 清除时。",
        acl_empty: "尚未配置 ACL 规则。",
        acl_all_ports: "所有端口",
        acl_any: "任意帧",
        acl_rule_count: "{n} / 64 条规则",
        acl_delete_q: "删除 ACL 规则 {n}？",
        acl_delete_note: "与此规则连接的后续 AND 条目也会删除。",
        acl_replace_q: "替换 ACL 规则 {n}？",
        acl_immediate: "规则立即生效，后续 AND 条目仍与此规则连接。",
        acl_default_q: "应用 ACL 默认策略？",
        acl_gpio_q: "应用 ACL GPIO 设置？",
        acl_reset_q: "清零所有 ACL 计数器？",
        acl_invalid:
            "请输入有效范围内的值。十六进制省略 0x，范围用连字符表示。",
        acl_ports_err: "请选择至少一个有效的面板端口。",
        acl_conflict:
            "条件或动作冲突。同类动作只能用一次，额外的计量器会占用 C-VLAN 与 S-VLAN 动作槽。",
        acl_and_actions: "AND 条目不能配置动作。",
        acl_need_action: "请添加至少一个动作。",
        acl_too_long: "超出命令长度限制，请将条件拆到后续 AND 条目。",
        acl_predecessor: "AND 条目前必须紧邻一条已有规则。",
        acl_dmac: "目的 MAC",
        acl_smac: "源 MAC",
        acl_ethertype: "EtherType（十六进制）",
        acl_vlan: "C-VLAN ID 或范围",
        acl_pri: "C 标签优先级",
        acl_cfi: "C 标签 CFI",
        acl_svlan: "S-VLAN ID 或范围",
        acl_spri: "S 标签优先级",
        acl_sdei: "S 标签 DEI",
        acl_tagged: "带 C 标签",
        acl_untagged: "无 C 标签",
        acl_stagged: "带 S 标签",
        acl_pppoe: "PPPoE 会话",
        acl_nonip: "非 IP",
        acl_l4other: "其他 IP 协议",
        acl_sip: "源 IPv4、前缀或范围",
        acl_dip: "目的 IPv4、前缀或范围",
        acl_sip6: "源 IPv6 低 32 位（十六进制）",
        acl_dip6: "目的 IPv6 低 32 位（十六进制）",
        acl_proto: "IPv4 协议号",
        acl_tos: "IPv4 ToS（十六进制）",
        acl_sport: "源四层端口或范围",
        acl_dport: "目的四层端口或范围",
        acl_field: "自定义字段（十六进制）",
        acl_valid: "有效字段选择器",
        acl_permit: "允许",
        acl_drop: "丢弃",
        acl_redirect: "重定向到端口",
        acl_copy: "复制到端口",
        acl_mirror: "镜像到端口",
        acl_isolate: "限制到指定端口",
        acl_cpu: "发送到 CPU",
        acl_trap: "捕获到 CPU",
        acl_int: "内部",
        acl_ext: "外部",
        acl_both: "内部和外部",
        acl_setvlan: "归类到 C-VLAN",
        acl_outvlan: "设置出方向 C-VID",
        acl_cvidfromsvid: "从 S-VID 取 C-VID",
        acl_setsvlan: "归类到 S-VLAN",
        acl_outsvlan: "设置出方向 S-VID",
        acl_svidfromcvid: "从 C-VID 取 S-VID",
        acl_tag: "添加 C 标签",
        acl_untag: "移除 C 标签",
        acl_keeptag: "保留 C 标签",
        acl_keepremark: "保留 C 标签并重标记 PCP",
        acl_priority: "内部优先级",
        acl_pcp: "重标记 PCP",
        acl_dscp: "重标记 DSCP",
        acl_police: "使用计量器限速",
        acl_count: "计入计数器",
        acl_interrupt: "触发中断",
        acl_gpio_pin: "触发 ACL GPIO",
        acl_bypass: "绕过",
        acl_storm: "风暴控制",
        acl_stp: "STP 源端口检查",
        acl_v_lan: "VLAN 入方向过滤",
    },
};

export function setupAcl() {
    Object.assign(LANG.en, ACL_LABELS.en);
    Object.assign(LANG.zh, ACL_LABELS.zh);
    i18nApply();
    /* ACL helpers */
    // Hardware templates are fixed by acl_tmpl[] in rtl837x_acl.c.
    var ACL_TEMPLATES = [
        [0, 1, 2, 3, 4, 5, 6, 8],
        [16, 17, 18, 19, 52, 53, 54, 8],
        [48, 49, 50, 51, 64, 65, 66, 67],
        [68, 69, 70, 71, 72, 73, 74, 75],
        [76, 77, 78, 79, 7, 8, 6, 52],
    ];
    // Each entry describes a CLI field, its GUI label and its value grammar.
    var ACL_MATCHES = {
        dmac: ["acl_dmac", "mac"],
        smac: ["acl_smac", "mac"],
        ethertype: ["acl_ethertype", "hex16"],
        vlan: ["acl_vlan", "range4095"],
        pri: ["acl_pri", "num7"],
        cfi: ["acl_cfi", "num1"],
        svlan: ["acl_svlan", "range4095"],
        spri: ["acl_spri", "num7"],
        sdei: ["acl_sdei", "num1"],
        tagged: ["acl_tagged", "flag"],
        untagged: ["acl_untagged", "flag"],
        stagged: ["acl_stagged", "flag"],
        pppoe: ["acl_pppoe", "flag"],
        nonip: ["acl_nonip", "flag"],
        arp: ["acl_arp", "flag"],
        ipv4: ["acl_ipv4", "flag"],
        ipv6: ["acl_ipv6", "flag"],
        tcp: ["acl_tcp", "flag"],
        udp: ["acl_udp", "flag"],
        icmp: ["acl_icmp", "flag"],
        igmp: ["acl_igmp", "flag"],
        l4other: ["acl_l4other", "flag"],
        sip: ["acl_sip", "ip"],
        dip: ["acl_dip", "ip"],
        sip6: ["acl_sip6", "hexrange"],
        dip6: ["acl_dip6", "hexrange"],
        proto: ["acl_proto", "num255"],
        tos: ["acl_tos", "hex8"],
        sport: ["acl_sport", "range65535"],
        dport: ["acl_dport", "range65535"],
        field: ["acl_field", "field"],
        valid: ["acl_valid", "num15"],
    };
    var ACL_ACTIONS = {
        permit: ["acl_permit", "flag", "fwd"],
        drop: ["acl_drop", "flag", "fwd"],
        redirect: ["acl_redirect", "ports", "fwd"],
        copy: ["acl_copy", "ports", "fwd"],
        mirror: ["acl_mirror", "ports", "fwd"],
        isolate: ["acl_isolate", "ports", "fwd"],
        cpu: ["acl_cpu", "flag", "fwd"],
        trap: ["acl_trap", "trap", "fwd"],
        setvlan: ["acl_setvlan", "num4095", "cvlan"],
        outvlan: ["acl_outvlan", "num4095", "cvlan"],
        cvidfromsvid: ["acl_cvidfromsvid", "flag", "cvlan"],
        setsvlan: ["acl_setsvlan", "num4095", "svlan"],
        outsvlan: ["acl_outsvlan", "num4095", "svlan"],
        svidfromcvid: ["acl_svidfromcvid", "flag", "svlan"],
        tag: ["acl_tag", "flag", "tag"],
        untag: ["acl_untag", "flag", "tag"],
        keeptag: ["acl_keeptag", "flag", "tag"],
        keepremark: ["acl_keepremark", "flag", "tag"],
        priority: ["acl_priority", "num7", "priority"],
        pcp: ["acl_pcp", "num7", "remark"],
        dscp: ["acl_dscp", "num63", "remark"],
        police: ["acl_police", "meters", "police"],
        count: ["acl_count", "num31", "police"],
        interrupt: ["acl_interrupt", "flag", "interrupt"],
        gpio: ["acl_gpio_pin", "num3", "gpio"],
        bypass: ["acl_bypass", "bypass", "bypass"],
    };
    function aclFail(k) {
        throw new Error(t(k));
    }
    function aclInt(v, max, min) {
        if (!/^\d+$/.test(String(v)) || +v > max || +v < (min || 0))
            aclFail("acl_invalid");
        return +v;
    }
    function aclHex(v, max) {
        if (!/^[\da-f]+$/i.test(v) || v.length > 8 || parseInt(v, 16) > max)
            aclFail("acl_invalid");
        return parseInt(v, 16).toString(16);
    }
    function aclIpNum(v) {
        if (!/^(\d{1,3}\.){3}\d{1,3}$/.test(v)) aclFail("acl_invalid");
        return v.split(".").reduce(function (a, b) {
            return a * 256 + aclInt(b, 255);
        }, 0);
    }
    function aclIpText(v) {
        return [v >>> 24, (v >>> 16) & 255, (v >>> 8) & 255, v & 255].join(".");
    }
    function aclPhysical() {
        return S.ports.map(function (p) {
            return p.port;
        });
    }
    function aclPortList(v) {
        if (!Array.isArray(v) || !v.length) aclFail("acl_ports_err");
        var all = aclPhysical(),
            out = [];
        v.forEach(function (p) {
            p = aclInt(p, 9, 1);
            if (all.indexOf(p) < 0) aclFail("acl_ports_err");
            if (out.indexOf(p) < 0) out.push(p);
        });
        return out.sort(function (a, b) {
            return a - b;
        });
    }
    function aclValue(entry, spec) {
        var type = spec[1],
            v = String(entry.value == null ? "" : entry.value).trim(),
            parts,
            lo,
            hi;
        if (type === "flag") return [];
        if (type.slice(0, 3) === "num")
            return [String(aclInt(v, +type.slice(3)))];
        if (type.slice(0, 5) === "range") {
            parts = v.split("-");
            if (parts.length > 2) aclFail("acl_invalid");
            lo = aclInt(parts[0], +type.slice(5));
            hi = parts.length === 2 ? aclInt(parts[1], +type.slice(5)) : lo;
            if (lo > hi) aclFail("acl_invalid");
            return [lo + (lo === hi ? "" : "-" + hi)];
        }
        if (type === "mac") {
            if (
                !/^[\da-f]{2}(:[\da-f]{2}){5}(\/[\da-f]{2}(:[\da-f]{2}){5})?$/i.test(
                    v
                )
            )
                aclFail("acl_invalid");
            return [v.toLowerCase()];
        }
        if (type === "hex16" || type === "hex8" || type === "field") {
            parts = v.split("/");
            if (parts.length > 2) aclFail("acl_invalid");
            var max = type === "hex8" ? 255 : 65535;
            parts = parts.map(function (p) {
                return aclHex(p, max);
            });
            return (
                type === "field" ? [String(aclInt(entry.index, 15))] : []
            ).concat(parts.join("/"));
        }
        if (type === "hexrange") {
            parts = v.split("-");
            if (parts.length > 2) aclFail("acl_invalid");
            parts = parts.map(function (p) {
                return aclHex(p, 0xffffffff);
            });
            if (
                parts.length === 2 &&
                parseInt(parts[0], 16) > parseInt(parts[1], 16)
            )
                aclFail("acl_invalid");
            return [parts.join("-")];
        }
        if (type === "ip") {
            parts = v.split(/[-/]/);
            if (parts.length > 2 || (/-/.test(v) && /\//.test(v)))
                aclFail("acl_invalid");
            lo = aclIpNum(parts[0]);
            if (v.indexOf("/") >= 0)
                return [aclIpText(lo) + "/" + aclInt(parts[1], 32)];
            if (parts.length === 1) return [aclIpText(lo)];
            hi = aclIpNum(parts[1]);
            if (lo > hi) aclFail("acl_invalid");
            return [aclIpText(lo) + "-" + aclIpText(hi)];
        }
        if (type === "ports") return [aclPortList(entry.value).join(",")];
        if (type === "meters") {
            parts = v.split(",");
            if (!parts.length || parts.length > 3) aclFail("acl_invalid");
            return [
                parts
                    .map(function (p) {
                        return aclInt(p, 63);
                    })
                    .join(","),
            ];
        }
        if (type === "trap" && (v === "" || v === "int")) return [];
        var opts =
            type === "trap" ? ["int", "ext", "both"] : ["storm", "stp", "vlan"];
        if (opts.indexOf(v) < 0) aclFail("acl_invalid");
        return [v];
    }
    function aclRuleCommand(model) {
        var n = aclInt(model.n, 64, 1),
            mode = model.mode,
            seen = {},
            groups = {},
            tokens = ["acl", String(n)],
            police = 0;
        if (["normal", "not", "and"].indexOf(mode) < 0) aclFail("acl_invalid");
        if (mode === "and" && n === 1) aclFail("acl_predecessor");
        if (mode !== "normal") tokens.push(mode);
        model.matches.forEach(function (e) {
            var spec = ACL_MATCHES[e.key];
            if (!spec) aclFail("acl_invalid");
            var key =
                    e.key === "field"
                        ? e.key + e.index
                        : e.key === "valid"
                          ? e.key + e.value
                          : e.key,
                group = "";
            if (["nonip", "arp", "ipv4", "ipv6"].indexOf(e.key) >= 0)
                group = "l3";
            if (["tcp", "udp", "icmp", "igmp", "l4other"].indexOf(e.key) >= 0)
                group = "l4";
            if (["tagged", "untagged"].indexOf(e.key) >= 0) group = "ctag";
            if (seen[key] || (group && groups[group])) aclFail("acl_conflict");
            seen[key] = true;
            if (group) groups[group] = true;
            tokens.push(e.key);
            tokens = tokens.concat(aclValue(e, spec));
        });
        if (mode === "and" && model.actions.length) aclFail("acl_and_actions");
        if (mode !== "and" && !model.actions.length) aclFail("acl_need_action");
        groups = {};
        model.actions.forEach(function (e) {
            var spec = ACL_ACTIONS[e.key];
            if (!spec) aclFail("acl_invalid");
            var args = aclValue(e, spec),
                group = spec[2] + (e.key === "bypass" ? args[0] : "");
            if (groups[group]) aclFail("acl_conflict");
            groups[group] = true;
            if (e.key === "police") police = args[0].split(",").length;
            tokens.push(e.key);
            tokens = tokens.concat(args);
        });
        if ((police > 1 && groups.cvlan) || (police > 2 && groups.svlan))
            aclFail("acl_conflict");
        var ports = model.ports.length ? aclPortList(model.ports) : [];
        if (ports.length !== aclPhysical().length)
            tokens = tokens.concat(ports.map(String));
        var cmd = tokens.join(" ");
        if (tokens.length > 14 || cmd.length > 126) aclFail("acl_too_long");
        return cmd;
    }
    function aclDecodeRule(rule, ranges) {
        var model = {
                n: rule.n,
                mode:
                    rule.ctrl === 0
                        ? "and"
                        : rule.ctrl & 256
                          ? "not"
                          : "normal",
                matches: [],
                actions: [],
                ports: [],
            },
            f = {};
        function match(k, v, i) {
            var e = { key: k, value: v == null ? "" : String(v) };
            if (i != null) e.index = i;
            model.matches.push(e);
        }
        function action(k, v) {
            model.actions.push({ key: k, value: v == null ? "" : v });
        }
        function hex(v, d) {
            return (v >>> 0).toString(16).padStart(d || 1, "0");
        }
        function fm(ft) {
            return f[ft] || [0, 0];
        }
        rule.fields.forEach(function (e, i) {
            f[ACL_TEMPLATES[rule.t][i]] = e;
        });
        [0, 3].forEach(function (base) {
            var v = "",
                m = "",
                any = false;
            for (var i = 2; i >= 0; i--) {
                var a = fm(base + i);
                v += hex(a[0], 4);
                m += hex(a[1], 4);
                any = any || !!a[1];
            }
            function mac(x) {
                return x.match(/../g).join(":");
            }
            if (any)
                match(
                    base ? "smac" : "dmac",
                    mac(v) + (m === "ffffffffffff" ? "" : "/" + mac(m))
                );
        });
        var a = fm(6);
        if (a[1])
            match(
                "ethertype",
                hex(a[0]) + (a[1] === 65535 ? "" : "/" + hex(a[1]))
            );
        [8, 7].forEach(function (ft) {
            var a = fm(ft),
                s = ft === 7;
            if (a[1] & 4095) match(s ? "svlan" : "vlan", a[0] & 4095);
            if (a[1] & 0xe000) match(s ? "spri" : "pri", (a[0] >>> 13) & 7);
            if (a[1] & 0x1000) match(s ? "sdei" : "cfi", (a[0] >>> 12) & 1);
        });
        [16, 18].forEach(function (ft) {
            var low = fm(ft),
                high = fm(ft + 1),
                mask = (high[1] * 65536 + low[1]) >>> 0,
                value = (high[0] * 65536 + low[0]) >>> 0;
            if (!mask) return;
            var prefix = 0;
            while (prefix < 32 && (mask >>> (31 - prefix)) & 1) prefix++;
            match(
                ft === 16 ? "sip" : "dip",
                aclIpText(value) + (prefix === 32 ? "" : "/" + prefix)
            );
        });
        a = fm(0x34);
        if (a[1] & 255) match("proto", a[0] & 255);
        if (a[1] & 0xff00)
            match(
                "tos",
                hex(a[0] >>> 8) +
                    (a[1] >>> 8 === 255 ? "" : "/" + hex(a[1] >>> 8))
            );
        [0x35, 0x36].forEach(function (ft) {
            var a = fm(ft);
            if (a[1]) match(ft === 0x35 ? "sport" : "dport", a[0]);
        });
        [0, 1, 2].forEach(function (kind) {
            var a = fm(0x30 + kind);
            for (var i = 0; i < 16; i++)
                if (a[0] & a[1] & (1 << i)) {
                    var r = ranges[kind][i];
                    if (!r || !r.type) continue;
                    var lo = parseInt(r.lo, 16),
                        hi = parseInt(r.hi, 16),
                        key,
                        value;
                    if (kind === 0) {
                        key = r.type === 1 ? "vlan" : "svlan";
                        value = lo + (lo === hi ? "" : "-" + hi);
                    } else if (kind === 2) {
                        key = r.type === 1 ? "sport" : "dport";
                        value = lo + (lo === hi ? "" : "-" + hi);
                    } else {
                        key = ["", "sip", "dip", "sip6", "dip6"][r.type];
                        value = r.type < 3 ? aclIpText(lo) : hex(lo);
                        if (lo !== hi) {
                            var bits = Math.log2(hi - lo + 1);
                            if (
                                r.type < 3 &&
                                bits === Math.floor(bits) &&
                                lo % (hi - lo + 1) === 0
                            )
                                value += "/" + (32 - bits);
                            else
                                value +=
                                    "-" +
                                    (r.type < 3 ? aclIpText(hi) : hex(hi));
                        }
                    }
                    match(key, value);
                }
        });
        a = fm(0x33);
        for (var i = 0; i < 16; i++)
            if (a[0] & a[1] & (1 << i)) match("valid", i);
        for (var ft = 0x40; ft < 0x50; ft++) {
            a = fm(ft);
            if (a[1])
                match(
                    "field",
                    hex(a[0]) + (a[1] === 65535 ? "" : "/" + hex(a[1])),
                    ft - 0x40
                );
        }
        var iv = rule.info[0],
            im = rule.info[2];
        if (im & 8) match(iv & 8 ? "tagged" : "untagged");
        if (im & 16) match("stagged");
        if (im & 32) match("pppoe");
        if (im & 0xc0) match(["nonip", "arp", "ipv4", "ipv6"][(iv >>> 6) & 3]);
        if (im & 0x700)
            match(
                ["l4other", "icmp", "igmp", "tcp", "udp", "", "", "l4other"][
                    (iv >>> 8) & 7
                ]
            );
        var pm = (iv >>> 11) | ((rule.info[1] & 31) << 5);
        S.ports.forEach(function (p) {
            if (pm & (1 << S.acl.global.portMap.indexOf(p.port)))
                model.ports.push(p.port);
        });
        if (model.mode === "and") return model;
        var cv = parseInt(rule.act[0], 16),
            q = parseInt(rule.act[1], 16),
            misc = parseInt(rule.act[2], 16),
            ctrl = rule.ctrl;
        if (ctrl & 32) {
            var kind = (q >>> 17) & 15,
                mask = (q >>> 21) & 1023,
                ports = [];
            S.ports.forEach(function (p) {
                if (mask & (1 << S.acl.global.portMap.indexOf(p.port)))
                    ports.push(p.port);
            });
            if (kind === 0) action(mask ? "copy" : "permit", mask ? ports : "");
            else if (kind === 1) {
                if (!mask) action("drop");
                else if (!ports.length) action("cpu");
                else action("redirect", ports);
            } else if (kind === 2) action("mirror", ports);
            else if (kind === 8) action("isolate", ports);
            else action("trap", ["int", "ext", "both"][kind - 3]);
        }
        var meters = [];
        if (ctrl & 16) {
            if (q & 0x10000) action("count", (q >>> 10) & 31);
            else meters.push((q >>> 10) & 63);
        }
        if (ctrl & 1) {
            var vm = (cv >>> 2) & 3,
                kind = cv & 3;
            if (vm !== 2) {
                if (kind === 3) meters.push((cv >>> 4) & 63);
                else
                    action(
                        ["setvlan", "outvlan", "cvidfromsvid"][kind],
                        kind === 2 ? "" : (cv >>> 4) & 4095
                    );
            }
            if (vm)
                action(
                    ["untag", "tag", "keeptag", "keepremark"][(cv >>> 16) & 3]
                );
        }
        if (ctrl & 2) {
            var kind = (cv >>> 18) & 3;
            if (kind === 3) meters.push((cv >>> 20) & 63);
            else
                action(
                    ["setsvlan", "outsvlan", "svidfromcvid"][kind],
                    kind === 2 ? "" : (cv >>> 20) & 4095
                );
        }
        if (meters.length) action("police", meters.join(","));
        if (ctrl & 4) action("priority", q & 7);
        if (ctrl & 8)
            action(q & 8 ? "dscp" : "pcp", (q >>> 4) & (q & 8 ? 63 : 7));
        if (ctrl & 64) {
            if (q & 0x80000000) action("interrupt");
            if (misc & 16) action("gpio", misc & 3);
        }
        if (ctrl & 128)
            ["storm", "stp", "vlan"].forEach(function (k, i) {
                if (misc & (32 << i)) action("bypass", k);
            });
        return model;
    }
    /* ACL UI */
    S.acl = {
        rules: [],
        models: [],
        ranges: [],
        meters: [],
        fields: [],
        global: null,
        counters: [],
        loaded: false,
        ready: false,
        busy: false,
    };
    function aclSelect(id, options) {
        var el = h("select", { class: "in", id: id });
        options.forEach(function (o) {
            el.appendChild(h("option", { value: o[0], text: o[1] }));
        });
        return el;
    }
    function aclNumbers(n, start) {
        var r = [];
        for (var i = start || 0; i < n; i++) r.push([i, String(i)]);
        return r;
    }
    function aclPicks(el, selected) {
        el.innerHTML = "";
        S.ports.forEach(function (p) {
            var input = h("input", {
                type: "checkbox",
                value: p.port,
                "aria-label": t("c_port") + " " + portLabel(p),
            });
            input.checked = (selected || []).map(Number).indexOf(p.port) >= 0;
            el.appendChild(
                h("label", null, [input, h("span", { text: portLabel(p) })])
            );
        });
    }
    function aclPicked(el) {
        return Array.from(el.querySelectorAll("input:checked")).map(
            function (e) {
                return +e.value;
            }
        );
    }
    function aclRowEntry(row) {
        var entry = { key: row.querySelector("select").value, value: "" },
            value = row.querySelector("[data-value]"),
            index = row.querySelector("[data-index]");
        if (value)
            entry.value = value.classList.contains("acl-picks")
                ? aclPicked(value)
                : value.value;
        if (index) entry.index = index.value;
        return entry;
    }
    function aclAddRow(action, entry) {
        var specs = action ? ACL_ACTIONS : ACL_MATCHES,
            row = h("div", { class: "actions" }),
            sel = aclSelect(
                "",
                Object.keys(specs).map(function (k) {
                    return [k, t(specs[k][0])];
                })
            ),
            values = h("span", { class: "actions" });
        sel.setAttribute(
            "aria-label",
            t(action ? "acl_actions" : "acl_matches")
        );
        sel.value = entry ? entry.key : action ? "permit" : "dmac";
        function build() {
            values.innerHTML = "";
            var spec = specs[sel.value],
                type = spec[1],
                input;
            if (type === "flag") return;
            if (type === "field") {
                input = h("input", {
                    class: "in sm",
                    type: "number",
                    min: 0,
                    max: 15,
                    "data-index": "",
                    "aria-label": t("acl_selector"),
                    placeholder: "0–15",
                    required: "",
                });
                values.appendChild(input);
            }
            if (type === "ports") {
                input = h("span", { class: "acl-picks", "data-value": "" });
                aclPicks(input);
            } else if (type === "trap" || type === "bypass") {
                input = aclSelect(
                    "",
                    (type === "trap"
                        ? ["int", "ext", "both"]
                        : ["storm", "stp", "vlan"]
                    ).map(function (k) {
                        return [k, t(k === "vlan" ? "acl_v_lan" : "acl_" + k)];
                    })
                );
                input.setAttribute("data-value", "");
            } else {
                var examples = {
                    mac: "aa:bb:cc:dd:ee:ff/ff:ff:ff:ff:ff:00",
                    hex16: "0800/ffff",
                    hex8: "b8/fc",
                    ip: "192.168.1.0/24",
                    hexrange: "fd000001-fd0000ff",
                    field: "abcd/ffff",
                    meters: "0,1,2",
                };
                input = h("input", {
                    class: "in",
                    type: type.slice(0, 3) === "num" ? "number" : "text",
                    "data-value": "",
                    required: "",
                    "aria-label": t(spec[0]),
                    placeholder:
                        examples[type] ||
                        (type.slice(0, 5) === "range"
                            ? "0-" + type.slice(5)
                            : "0–" + type.slice(3)),
                });
                if (type.slice(0, 3) === "num") {
                    input.min = 0;
                    input.max = type.slice(3);
                    input.classList.add("sm");
                } else input.size = examples[type] ? examples[type].length : 12;
            }
            values.appendChild(input);
        }
        sel.addEventListener("change", function () {
            build();
            aclPreview();
        });
        build();
        row.appendChild(sel);
        row.appendChild(values);
        row.appendChild(
            h("button", {
                type: "button",
                class: "ctl",
                text: "×",
                "aria-label": t("c_delete"),
                onclick: function () {
                    row.remove();
                    aclPreview();
                },
            })
        );
        $(action ? "acl-actions" : "acl-matches").appendChild(row);
        if (entry) {
            var v = row.querySelector("[data-value]"),
                idx = row.querySelector("[data-index]");
            if (v) {
                if (v.classList.contains("acl-picks")) aclPicks(v, entry.value);
                else v.value = entry.value;
            }
            if (idx) idx.value = entry.index;
        }
        aclPreview();
    }
    function aclFormModel() {
        return {
            n: $("acl-id").value,
            mode: $("acl-mode").value,
            ports: aclPicked($("acl-ports")),
            matches: Array.from($("acl-matches").children).map(aclRowEntry),
            actions:
                $("acl-mode").value === "and"
                    ? []
                    : Array.from($("acl-actions").children).map(aclRowEntry),
        };
    }
    function aclPreview() {
        try {
            $("acl-preview").textContent = aclRuleCommand(aclFormModel());
        } catch (e) {
            $("acl-preview").textContent = e.message;
        }
    }
    function aclMode() {
        var joined = $("acl-mode").value === "and";
        $("acl-action-section").hidden = joined;
        $("acl-action-section")
            .querySelectorAll("input,select,button")
            .forEach(function (el) {
                el.disabled = joined || S.acl.busy || !S.acl.ready;
            });
        aclPreview();
    }
    function aclEdit(model) {
        $("acl-id").value = model.n;
        $("acl-mode").value = model.mode;
        $("acl-matches").innerHTML = "";
        $("acl-actions").innerHTML = "";
        aclPicks(
            $("acl-ports"),
            model.ports.length === S.ports.length ? [] : model.ports
        );
        model.matches.forEach(function (e) {
            aclAddRow(false, e);
        });
        model.actions.forEach(function (e) {
            aclAddRow(true, e);
        });
        $("acl-form-error").textContent = "";
        aclMode();
    }
    function aclNew() {
        var n = 1;
        while (
            n <= 64 &&
            S.acl.rules.some(function (r) {
                return r.n === n;
            })
        )
            n++;
        aclEdit({
            n: Math.min(n, 64),
            mode: "normal",
            matches: [],
            actions: [],
            ports: [],
        });
    }
    function aclDescribe(entries, specs) {
        return entries
            .map(function (e) {
                var v = Array.isArray(e.value) ? e.value.join(", ") : e.value;
                if (e.key === "field") v = e.index + ": " + v;
                if (e.key === "bypass" || e.key === "trap")
                    v = t(v === "vlan" ? "acl_v_lan" : "acl_" + v);
                return (
                    t(specs[e.key][0]) + (v !== "" && v != null ? " " + v : "")
                );
            })
            .join("\n");
    }
    function aclRenderRules() {
        var body = $("acl-rules").tBodies[0];
        body.innerHTML = "";
        S.acl.models = S.acl.rules.map(function (r) {
            return aclDecodeRule(r, S.acl.ranges);
        });
        if (!S.acl.rules.length) {
            body.appendChild(
                h("tr", null, [
                    h("td", { colspan: 7, class: "mut", text: t("acl_empty") }),
                ])
            );
            return;
        }
        S.acl.models.forEach(function (m, i) {
            var row = h("tr");
            [
                m.n,
                t("acl_" + m.mode),
                m.ports.length === S.n
                    ? t("acl_all_ports")
                    : m.ports.join(", "),
                m.matches.length
                    ? aclDescribe(m.matches, ACL_MATCHES)
                    : t("acl_any"),
                aclDescribe(m.actions, ACL_ACTIONS),
                S.acl.rules[i].t,
            ].forEach(function (v) {
                row.appendChild(h("td", { class: "acl-expression", text: v }));
            });
            var controls = h("span", { class: "actions" }, [
                    h("button", {
                        class: "ctl",
                        text: t("c_load"),
                        onclick: function () {
                            aclEdit(m);
                            $("acl-editor").scrollIntoView({
                                behavior: "smooth",
                                block: "start",
                            });
                        },
                    }),
                    h("button", {
                        class: "ctl",
                        text: t("c_delete"),
                        onclick: function () {
                            confirmModal(
                                t("acl_delete_q", { n: m.n }),
                                t("acl_delete_note"),
                                function () {
                                    aclRun("acl " + m.n + " off");
                                }
                            );
                        },
                    }),
            ]);
            row.appendChild(h("td", { class: "row-actions" }, [controls]));
            body.appendChild(row);
        });
    }
    function aclBusy(b) {
        S.acl.busy = b;
        document.querySelectorAll("#tab-acl :is(input,select,button)").forEach(function (el) {
            el.disabled = b || !S.acl.ready;
        });
        $("acl-refresh").disabled = b;
        if (!b) aclMode();
    }
    function aclReport(error) {
        var el = $("acl-error");
        el.textContent = el.textContent ? el.textContent + " " + error.message : error.message;
    }
    async function aclRun(cmd, after = aclRulesLoad) {
        if (S.acl.busy || !S.acl.ready) return;
        aclBusy(true);
        $("acl-error").textContent = "";
        try {
            if (cmd) await postCmds(Array.isArray(cmd) ? cmd : [cmd], aclReport).catch(function () {});
            await after();
        } catch (error) {
            S.acl.ready = false;
            aclReport(error);
        } finally {
            aclBusy(false);
        }
    }
    function aclPaged(path, key, start) {
        var rows = [];
        function step(idx) {
            return getJSON(path + "?idx=" + idx).then(function (data) {
                rows = rows.concat(data[key]);
                return data.next ? step(data.next) : rows;
            });
        }
        return step(start || 0);
    }
    function aclRulesLoad() {
        $("acl-state").textContent = t("l2_loading");
        return Promise.all([
            aclPaged("/aclrule.json", "rules", 1),
            Promise.all(
                [0, 1, 2].map(function (k) {
                    return getJSON("/aclrange.json?kind=" + k);
                })
            ),
        ])
            .then(function (r) {
                S.acl.rules = r[0];
                S.acl.ranges = r[1];
                aclRenderRules();
                $("acl-state").textContent = t("acl_rule_count", {
                    n: S.acl.rules.length,
                });
            })
            .catch(function (e) {
                $("acl-state").textContent = t("l2_failed");
                throw e;
            });
    }
    function aclMeterLoad(n) {
        return getJSON("/aclmeter.json?idx=" + n).then(function (data) {
            data.meters.forEach(function (m) {
                S.acl.meters[m.n] = m;
            });
            $("acl-meter-id").dispatchEvent(new Event("change"));
        });
    }
    function aclFieldLoad() {
        return getJSON("/aclfield.json").then(function (data) {
            S.acl.fields = data;
            $("acl-field-id").dispatchEvent(new Event("change"));
        });
    }
    function aclGlobalLoad(render) {
        return getJSON("/acl.json").then(function (data) {
            S.acl.global = data;
            render();
            aclRenderStatus();
            if (S.acl.counters.length === 32) aclRenderCounters();
        });
    }
    function aclLoad() {
        if (S.acl.busy) return Promise.resolve();
        S.acl.ready = false;
        aclBusy(true);
        $("acl-state").textContent = t("l2_loading");
        $("acl-error").textContent = "";
        // api() serializes these requests; each hardware response fits the shared buffer.
        return Promise.all([
            getJSON("/acl.json"),
            aclPaged("/aclrule.json", "rules", 1),
            Promise.all(
                [0, 1, 2].map(function (k) {
                    return getJSON("/aclrange.json?kind=" + k);
                })
            ),
            aclPaged("/aclmeter.json", "meters", 0),
            getJSON("/aclfield.json"),
            getJSON("/aclcounter.json"),
        ])
            .then(function (r) {
                S.acl.global = r[0];
                S.acl.rules = r[1];
                S.acl.ranges = r[2];
                S.acl.meters = r[3];
                S.acl.fields = r[4];
                S.acl.counters = r[5];
                aclRenderRules();
                aclRenderPolicy();
                aclRenderGpio();
                aclCounterFields();
                aclRenderStatus();
                aclRenderCounters();
                $("acl-meter-id").dispatchEvent(new Event("change"));
                $("acl-field-id").dispatchEvent(new Event("change"));
                if (!S.acl.loaded) {
                    aclNew();
                    S.acl.loaded = true;
                }
                S.acl.ready = true;
                $("acl-state").textContent = t("acl_rule_count", {
                    n: S.acl.rules.length,
                });
            })
            .catch(function (e) {
                $("acl-state").textContent = t("l2_failed");
                $("acl-error").textContent = e.message;
            })
            .then(function () {
                aclBusy(false);
            });
    }
    function aclRenderPolicy() {
        var g = S.acl.global,
            drop = [];
        S.ports.forEach(function (p) {
            if (g.drop & (1 << g.portMap.indexOf(p.port)))
                drop.push(p.port);
        });
        $("acl-default").value = drop.length ? "drop" : "permit";
        aclPicks($("acl-default-ports"), drop);
        aclDefaultMode();
    }
    function aclRenderGpio() {
        var g = S.acl.global;
        for (var i = 0; i < 4; i++)
            $("acl-gpio-" + i).checked = !!(g.gpio & (1 << i));
        $("acl-polarity").value = g.polarity ? "high" : "low";
    }
    function aclRenderStatus() {
        var g = S.acl.global;
        var exceeded = [];
        g.exceeded.forEach(function (word, i) {
            var v = parseInt(word, 16);
            for (var b = 0; b < 32; b++)
                if (v & (1 << b)) exceeded.push(i * 32 + b);
        });
        $("acl-status").textContent =
            t("acl_hit") +
            ": " +
            g.hit.join(" ") +
            "\n" +
            t("acl_exceeded") +
            ": " +
            (exceeded.length ? exceeded.join(", ") : t("acl_none"));
    }
    function aclDefaultMode() {
        $("acl-default-ports").hidden = $("acl-default").value === "permit";
    }
    function aclRenderCounters() {
        var body = $("acl-counters").tBodies[0];
        body.innerHTML = "";
        var g = S.acl.global;
        for (var i = 0; i < 32; i++) {
            var wide = !!(g.counterWidth & (1 << (i >>> 1))),
                bytes = !!(g.counterMode & (1 << (i >>> 1))),
                value = BigInt("0x" + S.acl.counters[i]);
            if (wide) value |= BigInt("0x" + S.acl.counters[i + 1]) << 32n;
            var row = h("tr");
            [
                wide ? i + "–" + (i + 1) : String(i),
                t(bytes ? "acl_bytes" : "acl_packets"),
                wide ? "64" : "32",
                bytes ? value.toString() : formatPacketCount(value),
            ].forEach(function (v, j) {
                row.appendChild(
                    h("td", j === 3 ? { class: "mono", text: v, title: value.toString() } : { text: v })
                );
            });
            body.appendChild(row);
            if (wide) i++;
        }
    }
    function aclCounterLoad() {
        return Promise.all([getJSON("/acl.json"), getJSON("/aclcounter.json")]).then(function ([global, counters]) {
            S.acl.global = global;
            S.acl.counters = counters;
            aclCounterFields();
            aclRenderStatus();
            aclRenderCounters();
        });
    }
    function aclCounterFields() {
        var bit = 1 << (+$("acl-pair-id").value >>> 1), g = S.acl.global;
        $("acl-counter-mode").value = g.counterMode & bit ? "bytes" : "packets";
        $("acl-counter-width").value = g.counterWidth & bit ? "64" : "32";
    }
    var aclPoller = new Poller(function () {
        if (!S.acl.ready || S.acl.busy) return;
        return Promise.all([getJSON("/acl.json"), getJSON("/aclcounter.json")]).then(function ([global, counters]) {
            if (curTab !== "acl" || !S.acl.ready || S.acl.busy) return;
            var previous = S.acl.global;
            S.acl.global = global;
            aclRenderStatus();
            if (previous.counterMode !== global.counterMode || previous.counterWidth !== global.counterWidth ||
                counters.some(function (value, i) { return value !== S.acl.counters[i]; })) {
                S.acl.counters = counters;
                aclRenderCounters();
            }
        });
    });
    function aclSettings() {
        aclPicks($("acl-ports"));
        aclPicks($("acl-default-ports"));
        var meter = $("acl-meter-form"),
            field = $("acl-field-form"),
            counterOptions = $("acl-counter-options"),
            gpio = $("acl-gpio-form");
        function label(parent, key, control) {
            var above = parent.classList.contains("options");
            parent.appendChild(
                h("label", above ? null : { class: "row" }, [
                    h("span", { class: above ? "small mut" : "lb", text: t(key) }),
                    control,
                ])
            );
        }
        label(meter, "acl_meter", aclSelect("acl-meter-id", aclNumbers(64)));
        label(
            meter,
            "acl_rate",
            h("input", {
                class: "in",
                id: "acl-rate",
                type: "number",
                min: 0,
                max: 16777215,
            })
        );
        label(
            meter,
            "acl_units",
            aclSelect("acl-units", [
                ["kbps", "kbit/s"],
                ["pps", t("acl_pps")],
            ])
        );
        label(
            meter,
            "acl_burst",
            h("input", {
                class: "in",
                id: "acl-burst",
                type: "number",
                min: 0,
                max: 268435455,
            })
        );
        label(
            meter,
            "acl_ifg",
            h("input", { id: "acl-ifg", type: "checkbox" })
        );
        meter.appendChild(
            h("button", {
                class: "ctl pri",
                text: t("c_apply"),
                onclick: function () {
                    try {
                        var n = aclInt($("acl-meter-id").value, 63),
                            rate = aclInt($("acl-rate").value, 16777215),
                            burst = aclInt($("acl-burst").value, 268435455);
                        aclRun(
                            "acl meter " +
                                n +
                                " " +
                                rate +
                                " " +
                                $("acl-units").value +
                                " " +
                                burst +
                                ($("acl-ifg").checked ? " ifg" : ""),
                            function () {
                                return aclMeterLoad(n);
                            }
                        );
                    } catch (e) {
                        $("acl-error").textContent = e.message;
                    }
                },
            })
        );
        $("acl-meter-id").addEventListener("change", function () {
            var m = S.acl.meters[+this.value];
            if (!m) return;
            $("acl-rate").value = m.rate;
            $("acl-burst").value = m.burst;
            $("acl-units").value = m.pps ? "pps" : "kbps";
            $("acl-ifg").checked = !!m.ifg;
        });
        label(field, "acl_selector", aclSelect("acl-field-id", aclNumbers(16)));
        label(
            field,
            "acl_format",
            aclSelect(
                "acl-format",
                ["off", "raw", "llc", "ipv4", "arp", "ipv6", "ip", "l4"].map(
                    function (k) {
                        return [k, t("acl_format_" + k)];
                    }
                )
            )
        );
        label(
            field,
            "acl_offset",
            h("input", {
                class: "in",
                id: "acl-offset",
                type: "number",
                min: 0,
                max: 255,
            })
        );
        field.appendChild(
            h("button", {
                class: "ctl pri",
                text: t("c_apply"),
                onclick: function () {
                    try {
                        var n = aclInt($("acl-field-id").value, 15),
                            offset = aclInt($("acl-offset").value, 255);
                        aclRun(
                            "acl field " +
                                n +
                                " " +
                                $("acl-format").value +
                                " " +
                                offset,
                            aclFieldLoad
                        );
                    } catch (e) {
                        $("acl-error").textContent = e.message;
                    }
                },
            })
        );
        $("acl-field-id").addEventListener("change", function () {
            var f = S.acl.fields[+this.value];
            if (!f) return;
            $("acl-format").value = [
                "off",
                "raw",
                "llc",
                "ipv4",
                "arp",
                "ipv6",
                "ip",
                "l4",
            ][f.format];
            $("acl-offset").value = f.offset;
        });
        label(
            counterOptions,
            "acl_pair",
            aclSelect(
                "acl-pair-id",
                aclNumbers(16).map(function (o) {
                    return [o[0] * 2, o[0] * 2 + "–" + (o[0] * 2 + 1)];
                })
            )
        );
        label(
            counterOptions,
            "acl_counter_mode",
            aclSelect("acl-counter-mode", [
                ["packets", t("acl_packets")],
                ["bytes", t("acl_bytes")],
            ])
        );
        label(
            counterOptions,
            "acl_width",
            aclSelect("acl-counter-width", [
                ["32", "32"],
                ["64", "64"],
            ])
        );
        counterOptions.appendChild(
            h("button", {
                id: "acl-counter-apply",
                class: "ctl pri",
                text: t("c_apply"),
                onclick: function () {
                    var n = $("acl-pair-id").value, bit = 1 << (+n >>> 1),
                        g = S.acl.global, mode = $("acl-counter-mode").value,
                        width = $("acl-counter-width").value, cmds = [];
                    if ((mode === "bytes") !== !!(g.counterMode & bit))
                        cmds.push("acl counter " + n + " mode " + mode);
                    if ((width === "64") !== !!(g.counterWidth & bit))
                        cmds.push("acl counter " + n + " width " + width);
                    if (cmds.length) aclRun(cmds, aclCounterLoad);
                },
            })
        );
        $("acl-pair-id").addEventListener("change", aclCounterFields);
        [52, 53, 54, 30].forEach(function (pin, i) {
            label(
                gpio,
                "acl_pin_" + i,
                h("input", {
                    type: "checkbox",
                    id: "acl-gpio-" + i,
                    title: "GPIO " + pin,
                })
            );
        });
        label(
            gpio,
            "acl_polarity",
            aclSelect("acl-polarity", [
                ["high", t("acl_high")],
                ["low", t("acl_low")],
            ])
        );
        gpio.appendChild(
            h("button", {
                class: "ctl pri",
                text: t("c_apply"),
                onclick: function () {
                    confirmModal(
                        t("acl_gpio_q"),
                        t("acl_gpio_note"),
                        function () {
                            var cmds = [];
                            for (var i = 0; i < 4; i++)
                                cmds.push(
                                    "acl gpio " +
                                        i +
                                        " " +
                                        ($("acl-gpio-" + i).checked
                                            ? "on"
                                            : "off")
                                );
                            cmds.push(
                                "acl gpio polarity " + $("acl-polarity").value
                            );
                            aclRun(cmds, function () { return aclGlobalLoad(aclRenderGpio); });
                        }
                    );
                },
            })
        );
    }
    $("acl-add-match").addEventListener("click", function () {
        aclAddRow(false);
    });
    $("acl-add-action").addEventListener("click", function () {
        aclAddRow(true);
    });
    $("acl-mode").addEventListener("change", aclMode);
    $("acl-editor").addEventListener("input", aclPreview);
    $("acl-editor").addEventListener("change", aclPreview);
    $("acl-new").addEventListener("click", aclNew);
    $("acl-refresh").addEventListener("click", function () {
        aclLoad();
    });
    $("acl-editor").addEventListener("submit", function (e) {
        e.preventDefault();
        if (S.acl.busy || !S.acl.ready) return;
        $("acl-form-error").textContent = "";
        try {
            var model = aclFormModel(),
                cmd = aclRuleCommand(model);
            if (
                model.mode === "and" &&
                !S.acl.rules.some(function (r) {
                    return r.n === +model.n - 1;
                })
            )
                aclFail("acl_predecessor");
            var apply = function () {
                aclRun(cmd);
            };
            if (
                S.acl.rules.some(function (r) {
                    return r.n === +model.n;
                })
            )
                confirmModal(
                    t("acl_replace_q", { n: model.n }),
                    t("acl_immediate"),
                    apply
                );
            else apply();
        } catch (err) {
            $("acl-form-error").textContent = err.message;
        }
    });
    $("acl-default").addEventListener("change", aclDefaultMode);
    $("acl-default-apply").addEventListener("click", function () {
        try {
            var cmd = "acl default permit";
            if ($("acl-default").value === "drop")
                cmd =
                    "acl default drop " +
                    aclPortList(aclPicked($("acl-default-ports"))).join(" ");
            confirmModal(
                t("acl_default_q"),
                t("acl_default_note"),
                function () {
                    aclRun(cmd, function () { return aclGlobalLoad(aclRenderPolicy); });
                }
            );
        } catch (e) {
            $("acl-error").textContent = e.message;
        }
    });
    $("acl-counter-refresh").addEventListener("click", function () {
        aclRun(null, aclCounterLoad);
    });
    $("acl-counter-reset").addEventListener("click", function () {
        confirmModal(t("acl_reset_q"), "", function () {
            aclRun("acl counter reset", aclCounterLoad);
        });
    });
    var aclBuilt = false;
    tabHooks.acl = {
        enter: function () {
            needPorts(function () {
                if (curTab !== "acl") return;
                if (!aclBuilt) {
                    aclSettings();
                    aclBuilt = true;
                }
                aclLoad();
                aclPoller.start();
            });
        },
        leave: function () {
            aclPoller.stop();
        },
    };
}
