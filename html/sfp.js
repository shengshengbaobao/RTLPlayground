const fieldLabels = {
    en: {
        field: "Field", presence: "Module presence", inserted: "Inserted", empty: "Empty slot",
        type: "Transceiver type", connector: "Connector", compliance: "Ethernet compliance",
        medium: "Medium", wavelength: "Wavelength", rate: "Nominal bit rate",
        oui: "Vendor OUI", vendor: "Vendor", model: "Part number", revision: "Revision",
        serial: "Serial number", date: "Date code",
        reading: "Reading SFP modules…", unreadable: "Module information could not be read.",
        passive: "Passive copper cable", active: "Active copper cable", optical: "Optical fiber",
        twistedPair: "Copper twisted pair", inapplicable: "Not applicable"
    },
    zh: {
        field: "项目", presence: "模块状态", inserted: "已插入", empty: "未插入",
        type: "收发器类型", connector: "连接器", compliance: "以太网合规代码",
        medium: "传输介质", wavelength: "波长", rate: "标称比特率",
        oui: "供应商 OUI", vendor: "供应商名称", model: "模块型号", revision: "模块修订",
        serial: "序列号", date: "日期代码",
        reading: "正在读取 SFP 模块…", unreadable: "无法读取模块信息。",
        passive: "无源铜缆", active: "有源铜缆", optical: "光纤",
        twistedPair: "铜双绞线", inapplicable: "不适用"
    }
};

const connectorTypes = {
    1: "SC", 7: "LC", 8: "MT-RJ", 9: "MU", 11: "Optical pigtail",
    12: "MPO 1×12", 33: "Copper pigtail", 34: "RJ45", 35: "Fixed connector"
};
const ethernetCodes = [
    [3, 0x80, "10GBASE-ER"], [3, 0x40, "10GBASE-LRM"],
    [3, 0x20, "10GBASE-LR"], [3, 0x10, "10GBASE-SR"],
    [6, 0x08, "1000BASE-T"], [6, 0x04, "1000BASE-CX"],
    [6, 0x02, "1000BASE-LX"], [6, 0x01, "1000BASE-SX"]
];

function moduleFields(hex, label) {
    if (!/^[0-9a-f]{192}$/i.test(hex)) return [];
    const data = hex.match(/../g).map(byte => parseInt(byte, 16));
    if (data[0] !== 3) return [];
    const ascii = (offset, length) => data.slice(offset, offset + length)
        .map(byte => byte >= 32 && byte <= 126 ? String.fromCharCode(byte) : " ").join("").trim();
    const compliance = ethernetCodes
        .filter(([offset, bit]) => data[offset] & bit).map(([, , standard]) => standard);
    if ((data[3] & 1) && data[36]) compliance.push("0x" + hex.slice(72, 74).toUpperCase());
    const connectorCode = data[2];
    const connector = connectorCode && (connectorTypes[connectorCode] || "0x" + hex.slice(4, 6).toUpperCase());
    const copper = data[8] & 0x0c;
    const wavelength = data[60] * 256 + data[61];
    const rate = data[12] === 255 ? data[66] * 250 : data[12] * 100;
    const oui = data.slice(37, 40).some(Boolean) && hex.slice(74, 80).match(/../g).join(":").toUpperCase();
    const medium = connectorCode === 34 ? label.twistedPair : copper & 4 ? label.passive : copper & 8 ? label.active :
        wavelength && wavelength !== 65535 && ![33, 35].includes(connectorCode) ? label.optical : "";
    const wave = connectorCode === 34 ? label.inapplicable : medium === label.optical && wavelength + " nm";
    return [
        [label.type, "SFP/SFP+/SFP28"], [label.connector, connector],
        [label.compliance, compliance.join(", ")], [label.medium, medium],
        [label.wavelength, wave],
        [label.rate, rate && rate + " Mbps"], [label.oui, oui],
        [label.vendor, ascii(20, 16)], [label.model, ascii(40, 16)],
        [label.revision, ascii(56, 4)], [label.serial, ascii(68, 16)], [label.date, ascii(84, 8)]
    ].map(([name, value]) => [name, value || "–"]);
}

let tableLayout;
function renderModuleTable(ports, identity, label) {
    const state = t("p_state");
    const modules = ports.map(port => {
        const fields = port.enabled ? moduleFields(identity[port.port], label) : [];
        if (port.enabled && !fields.length) {
            fields.push(
                [label.vendor, port.sfp_vendor || "–"],
                [label.model, port.sfp_model || "–"],
                [label.serial, port.sfp_serial || "–"],
                ["EEPROM", label.unreadable]
            );
        }
        return {port, fields, diagnostics: port.enabled ? sfpDiagnosticRows(port) : []};
    });
    const rows = new Set([label.presence, state]);
    modules.forEach(module => module.fields.forEach(([name]) => rows.add(name)));
    modules.forEach(module => module.diagnostics.forEach(([name]) => rows.add(name)));
    const values = modules.map(({port, fields, diagnostics}) => new Map([
        [label.presence, port.enabled ? label.inserted : label.empty],
        [state, port.enabled ? linkText(port, true) : t("p_disabled")],
        ...fields, ...diagnostics
    ]));
    const table = $("sfp-table");
    const layout = JSON.stringify([rtlLang, ports.map(port => port.port), Array.from(rows)]);
    if (tableLayout !== layout) {
        tableLayout = layout;
        const heading = h("tr", null, [
            h("th", {scope: "col", text: label.field}),
            ...ports.map(port => h("th", {scope: "col", text: t("c_port") + " " + port.port + " (SFP)"}))
        ]);
        const body = Array.from(rows, name => h("tr", null, [
            h("th", {scope: "row", text: name}),
            ...ports.map(() => h("td"))
        ]));
        table.style.setProperty("--sfp-slots", ports.length);
        table.replaceChildren(h("thead", null, [heading]), h("tbody", null, body));
    }
    Array.from(rows).forEach((name, i) => {
        const cells = table.tBodies[0].rows[i].cells;
        values.forEach((column, j) => {
            const cell = cells[j + 1];
            const value = column.get(name) || "–";
            if (cell.textContent !== String(value)) cell.textContent = value;
        });
    });
}

let moduleKey;
let identity = {};
let reading = false;
let readAfter = 0;

export async function refresh() {
    const label = fieldLabels[rtlLang] || fieldLabels.en;
    const ports = S.ports.filter(port => port.isSFP);
    const present = ports.filter(port => port.enabled);
    const key = JSON.stringify(present.map(port =>
        [port.port, port.sfp_vendor, port.sfp_model, port.sfp_serial]));
    if (key !== moduleKey) {
        moduleKey = key;
        identity = {};
        readAfter = 0;
    }
    const status = $("sfp-status");
    if (present.length && !reading && Date.now() >= readAfter) {
        // This endpoint reads the EEPROM over I²C. The port poll supplies live diagnostics.
        reading = true;
        readAfter = Date.now() + 15000;
        status.textContent = label.reading;
        try {
            const data = await getJSON("/sfp.json");
            if (key === moduleKey) {
                identity = data;
                if (present.every(port => /^[0-9a-f]{192}$/i.test(data[port.port])))
                    readAfter = Infinity;
            }
        } catch (error) {
            // The next eligible port poll retries a failed read.
        } finally {
            reading = false;
            status.textContent = "";
        }
    }
    if (curTab !== "ports" || key !== moduleKey) return;
    const current = S.ports.filter(port => port.isSFP);
    renderModuleTable(current, identity, label);
}
