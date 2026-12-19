"use strict";

var DOT1X_LABELS_EN = {
    x_title: "802.1X port authentication",
    x_enabled: "Enabled",
    x_guest: "Guest VLAN",
    x_mode: "Mode",
    x_action: "Unauthorized traffic",
    x_status: "Status",
    x_open: "open",
    x_auth: "authorized",
    x_unauth: "unauthorized",
    x_server: "RADIUS server",
    x_secret_p: "shared secret",
    x_secret_set: "secret set",
    x_secret_none: "no secret",
    x_secret_err: "Use 1–32 printable ASCII characters without spaces for the shared secret",
    x_supplicant: "Supplicant",
    x_mab: "MAC bypass",
    x_counts: "OK / fail",
    x_by_mac: "by address",
    x_off: "off",
    x_auto: "auto",
    x_fauth: "force authorized",
    x_funauth: "force unauthorized",
    x_drop: "drop",
    x_gvlan: "guest VLAN",
    x_note: "auto waits for a supplicant on the port, force-auth and force-unauth set the state by hand. Unauthorized traffic is dropped or moved to the guest VLAN (0 = none).",
};

var DOT1X_LABELS_ZH = {
    x_title: "802.1X 端口认证",
    x_enabled: "启用",
    x_guest: "访客 VLAN",
    x_mode: "认证模式",
    x_action: "未授权流量",
    x_status: "状态",
    x_open: "开放",
    x_auth: "已授权",
    x_unauth: "未授权",
    x_server: "RADIUS 服务器",
    x_secret_p: "共享密钥",
    x_secret_set: "已设置密钥",
    x_secret_none: "未设置密钥",
    x_secret_err: "共享密钥须为 1–32 个不含空格的可打印 ASCII 字符",
    x_supplicant: "客户端",
    x_mab: "MAC 认证旁路",
    x_counts: "成功 / 失败",
    x_by_mac: "MAC 认证",
    x_off: "关闭",
    x_auto: "自动",
    x_fauth: "强制授权",
    x_funauth: "强制未授权",
    x_drop: "丢弃",
    x_gvlan: "访客 VLAN",
    x_note: "自动模式等待端口客户端认证。未授权流量可丢弃或送往访客 VLAN，0 表示无访客 VLAN。"
};

export function initDot1x() {
    Object.assign(LANG.en, DOT1X_LABELS_EN);
    Object.assign(LANG.zh, DOT1X_LABELS_ZH);
    i18nApply($("tab-dot1x"));

    var X_MODES = [
        ["off", "x_off"],
        ["auto", "x_auto"],
        ["force-auth", "x_fauth"],
        ["force-unauth", "x_funauth"]
    ];
    var X_ACTS = [
        ["drop", "x_drop"],
        ["guest", "x_gvlan"]
    ];

    function xSel(opts, fn) {
        var s = h("select", {
            class: "in",
            onchange: function() {
                fn(this)
            }
        });
        opts.forEach(function(o) {
            s.appendChild(h("option", {
                value: o[0],
                text: t(o[1])
            }))
        });
        return s;
    }

    function xApply(control, cmd) {
        control.disabled = true;
        postCmd(cmd).catch(function() {}).finally(function() {
            control.disabled = false;
        }).then(dot1xLoad).catch(function() {});
    }

    var form = $("x_form"), settings = $("x_settings"), secret = $("x_secret"), enabled = $("x_en");
    var current, applying = false, edited = new Set();
    form.addEventListener("input", function(event) {
        edited.add(event.target.id);
    });

    function renderSettings(s) {
        current = s;
        if (!edited.has("x_guest")) $("x_guest").value = s.guest;
        if (!edited.has("x_server")) $("x_server").value = s.server === "0.0.0.0" ? "" : s.server;
        if (!edited.has("x_sport")) $("x_sport").value = s.serverPort;
        secret.placeholder = t(s.secretSet ? "x_secret_set" : "x_secret_none");
        settings.disabled = false;
    }

    function dot1xLoad() {
        if (curTab !== "dot1x" || applying) return;
        return getJSON("/dot1x.json").then(function(s) {
            if (curTab !== "dot1x" || applying) return;
            if (!current || !enabled.disabled) enabled.checked = s.on;
            if (!current) enabled.disabled = false;
            renderSettings(s);
            var tb = $("x_table").tBodies[0];
            s.ports.sort(function(a, b) { return a.portNum - b.portNum; });
            var ports = s.ports.map(function(p) { return p.portNum; }).join(",");
            if (tb.dataset.ports !== ports) {
                tb.dataset.ports = ports;
                tb.replaceChildren();
                s.ports.forEach(function(p) {
                    var tr = tb.insertRow(),
                        cmd = "port " + p.portNum + " dot1x ";
                    tr.insertCell().textContent = p.portNum;
                    tr.insertCell().appendChild(xSel(X_MODES, function(el) {
                        xApply(el, cmd + el.value);
                    }));
                    tr.insertCell().appendChild(xSel(X_ACTS, function(el) {
                        xApply(el, cmd + "action " + el.value);
                    }));
                    var mb = h("label", {class: "switch", hidden: ""}, [
                        h("input", {type: "checkbox", onchange: function() {
                            xApply(this, cmd + "mab " + (this.checked ? "on" : "off"));
                        }}), h("i")
                    ]);
                    tr.insertCell().append(mb, h("span", {text: "-"}));
                    for (var i = 0; i < 3; i++) tr.insertCell();
                });
            }
            s.ports.forEach(function(p, i) {
                var cells = tb.rows[i].cells,
                    mode = cells[1].firstChild,
                    action = cells[2].firstChild,
                    mb = cells[3].firstChild;
                if (!mode.disabled && document.activeElement !== mode) mode.value = p.mode;
                if (!action.disabled && document.activeElement !== action) action.value = p.action;
                mb.hidden = p.mode !== "auto";
                mb.nextSibling.hidden = !mb.hidden;
                if (!mb.firstChild.disabled) mb.firstChild.checked = !!p.mab;
                if (!s.on || p.mode === "off") cells[4].innerHTML = badge(t("x_open"));
                else cells[4].innerHTML = p.authorized ? badge(t("x_auth"), "ok") : badge(t("x_unauth"), "bad");
                cells[5].textContent = p.state ? (p.identity ? p.identity + (p.viaMab ? " " + t("x_by_mac") : "") + " (" + p.state + ")" : p.state) : "-";
                cells[6].textContent = p.state ? p.ok + " / " + p.fail : "-";
            });
        });
    }
    enabled.addEventListener("change", function() {
        xApply(this, "dot1x " + (this.checked ? "on" : "off"));
    });
    form.addEventListener("submit", function(event) {
        event.preventDefault();
        if (settings.disabled) return;
        var guest = Number($("x_guest").value),
            ip = $("x_server").value.trim(),
            port = Number($("x_sport").value || 1812),
            sec = secret.value,
            server = current.server === "0.0.0.0" ? "" : current.server,
            setServer = ip !== server || port !== current.serverPort;
        if (sec && !/^[!-~]{1,32}$/.test(sec)) {
            toast(t("x_secret_err"), "err");
            return;
        }
        if (setServer && !unicastIp(ip)) {
            toast(t("sy_ip_err"), "err");
            return;
        }
        var cmds = [];
        if (guest !== current.guest) cmds.push("dot1x guest " + guest);
        if (setServer) cmds.push("dot1x server " + ip + " " + port);
        if (sec) cmds.push("dot1x secret " + sec);
        if (!cmds.length) {
            edited.clear();
            renderSettings(current);
            return;
        }
        applying = true;
        settings.disabled = true;
        postCmds(cmds, null).then(function() {
            secret.value = "";
            edited.clear();
        }).catch(function(error) {
            toast(redactSecrets(error.message), "err");
        }).finally(function() {
            applying = false;
            return dot1xLoad();
        }).catch(function() {
            toast(t("feature_load_error"), "err");
        });
    });
    var dot1xPoller = new Poller(dot1xLoad);
    return {
        enter: function() {
            dot1xPoller.start()
        },
        leave: function() {
            dot1xPoller.stop()
        }
    };
}
