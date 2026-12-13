"use strict";
var LANG = {
    en: {
        nav_acl: "Access control",
        nav_sfp: "SFP modules",
        snmp_read_only: "Read-only",
        snmp_agent: "SNMP agent",
        snmp_enabled: "Enabled",
        snmp_disabled: "Disabled",
        snmp_manager: "Allowed manager",
        snmp_manager_note: "Enter an IPv4 address or network in CIDR notation. Use /32 for one host.",
        snmp_community: "Community",
        snmp_community_set: "Leave blank to keep the current community.",
        snmp_community_unset: "Set a community to enable SNMP.",
        snmp_save_note: "Save to flash to keep these settings after reboot.",
        snmp_invalid_manager: "Enter an IPv4 address or network with a CIDR prefix from /1 to /32.",
        snmp_invalid_community: "Use 1–32 printable ASCII characters without spaces.",
        sy_ip2: "Secondary IPv4 address",
        sy_mask2: "Secondary netmask",
        sy_led_panel: "Panel LEDs",
        sy_led_ports: "Port LEDs",
        sy_network_reboot: "The switch will reboot after saving the network settings.",
        sy_mac_error: "Enter a unicast MAC address or leave blank to use the factory address.",
        sy_ip2_error: "Enter a unicast IPv4 address and a valid netmask for secondary management.",
        feature_load_error: "Could not load this page. Select the page again to retry.",
        nav_dash: "Overview",
        nav_ports: "Port configuration",
        nav_stp: "Spanning tree",
        nav_vlan: "VLANs",
        nav_l2: "IP/MAC",
        "nav_port-control": "Port control",
        "nav_link-control": "Link control",
        nav_bw: "Bandwidth control",
        nav_menu_open: "Open menu",
        nav_menu_close: "Close menu",
        nav_system: "System",
        nav_tools: "Tools",
        nav_dhcp: "DHCP",
        "nav_dhcp-server": "DHCP Server",
        dhcpd_first: "Start address",
        dhcpd_last: "End address",
        dhcpd_vlan: "Service VLAN",
        dhcpd_management: "Management VLAN",
        dhcpd_address: "Server IP",
        dhcpd_lease: "Lease (seconds)",
        dhcpd_option_mode: "Option 43 mode",
        dhcpd_option_value: "Option 43 value",
        dhcpd_none: "None",
        dhcpd_option_error: "Enter 1–32 bytes of HEX or printable ASCII.",
        dhcpd_note: "Use .1–.254 in the service /24. The pool skips the server and same-subnet gateway. Blank gateway and primary DNS fields use system settings.",
        dhcpd_client_note: "Switch management addressing to Static to enable the DHCP server.",
        dhcpd_pool_error: "Enter a valid address range within the server /24 and check the network settings.",
        nav_cabletest: "Copper cable test",
        cable_start: "Run test",
        cable_pair: "Pair",
        cable_distance: "Estimated fault distance",
        cable_confirm: "The selected port will briefly lose its link.",
        cable_idle: "Ready",
        cable_running: "Testing port {port}…",
        cable_done: "Port {port} test complete",
        cable_timeout: "Port {port} test timed out",
        cable_read_error: "Could not read cable test status.",
        cable_no_ports: "No compatible copper ports",
        cable_unknown: "Unknown",
        cable_ok: "Normal",
        cable_open: "Open",
        cable_short: "Short",
        cable_cross: "Cross-pair short",
        cable_mismatch: "Impedance mismatch",
        ping_settings: "Settings",
        ping_type: "Address type",
        ping_host: "Hostname",
        ping_target: "Target address",
        ping_count: "Packet count",
        ping_stop: "Stop",
        ping_results: "Ping results",
        ping_status: "Status",
        ping_sent: "Packets sent",
        ping_received: "Packets received",
        ping_loss: "Packet loss",
        ping_min: "Minimum RTT",
        ping_max: "Maximum RTT",
        ping_avg: "Average RTT",
        ping_idle: "Ready",
        ping_resolving: "Resolving hostname…",
        ping_running: "Running…",
        ping_done: "Completed",
        ping_stopped: "Stopped",
        ping_dns_failed: "DNS lookup failed",
        ping_unreachable: "Target or gateway unreachable",
        ping_invalid: "Enter a valid target address",
        ping_read_failed: "Could not read Ping results",
        wol_mac: "MAC address",
        wol_mac_p: "aa:bb:cc:dd:ee:ff",
        wol_vlan: "VLAN (optional)",
        wol_vlan_p: "Auto",
        wol_title: "Wake-on-LAN",
        wol_schedule_note: "Uses the switch’s local time after clock synchronization. Leave the time blank for manual wake-up only.",
        wol_daily: "Daily wake-up",
        wol_actions: "Other actions",
        wol_add: "Add host",
        wol_wake: "Wake",
        wol_name_err: "Enter a host name of up to 31 UTF-8 bytes",
        wol_load_err: "Could not load scheduled hosts",
        wol_sent: "Magic packet sent",
        wol_mac_err: "Enter a valid MAC address",
        wol_unicast_err: "Enter the target network adapter’s unicast MAC address",
        wol_vlan_err: "VLAN must be 0-4094 or empty",
        hdr_dirty: "Unsaved changes",
        hdr_dirty_t: "View unsaved changes",
        changes_reboot: "Discard and reboot",
        changes_note: "Discarding these changes reboots the switch and reloads the startup configuration. The connection will be interrupted briefly.",
        changes_empty: "No pending configuration commands were found.",
        changes_updated: "The pending changes were updated. Review them before discarding.",
        hdr_save: "Save to flash",
        hdr_save_t: "Save running config to flash",
        hdr_logout: "Log out",
        th_auto: "System",
        sy_display: "Display",
        sy_theme: "Theme",
        sy_display_note: "Stored in this browser only.",
        th_light: "Light",
        th_dark: "Dark",
        c_port: "Port",
        c_name: "Name",
        c_field: "Field",
        c_controls: "Controls",
        c_link: "Link",
        c_apply: "Apply",
        c_cancel: "Cancel",
        c_confirm: "Confirm",
        c_close: "Close",
        c_refresh: "Refresh",
        c_off: "off",
        c_offc: "Off",
        c_down: "down",
        c_on: "On",
        c_auto: "Auto",
        c_delete: "Delete",
        c_type: "Type",
        c_state: "State",
        c_enabled: "Enabled",
        c_load: "Load",
        c_disable: "Disable",
        c_sfp: "SFP",
        c_full: "full",
        c_half: "half",
        c_yes: "yes",
        c_no: "no",
        d_system: "System",
        d_tx_rate: "TX rate",
        d_rx_rate: "RX rate",
        i_host: "Hostname",
        i_ip: "IP address",
        i_mask: "Netmask",
        i_gw: "Gateway",
        i_mac: "MAC",
        i_fw: "Firmware",
        i_built: "Build date",
        i_uptime: "Uptime",
        i_uptime_d: "{d} d {t}",
        i_current_time: "Current time",
        i_hw: "Hardware",
        i_pcb: "PCB",
        i_temp: "Temperature",
        i_flash: "Flash",
        i_syslog: "Syslog",
        p_state: "State",
        p_disabled: "disabled",
        p_pkts: "pkts",
        p_module: "Module",
        p_temp: "Temperature",
        p_vcc: "Vcc",
        p_txbias: "TX bias",
        p_txpower: "TX power",
        p_rxpower: "RX power",
        p_reported: " (module-reported)",
        p_txfault: "TX fault",
        p_txdis: "TX disabled",
        p_rxlos: "RX LOS",
        p_adv: "Advertised capabilities",
        pt_title: "Port configuration",
        pt_conn: "Learned MACs",
        pt_speed: "Speed",
        pt_mtu: "MTU",
        pt_sfp_note: "Use Save to flash to keep SFP speed after reboot.",
        pt_name_err: "Use up to 15 characters without whitespace. Leave blank to clear.",
        pt_mtu_err: "MTU must be 64–16383 bytes.",
        stp_title: "Spanning tree",
        stp_h: "STP / RSTP",
        stp_version: "Version",
        stp_v_stp: "STP compatible",
        stp_prio: "Bridge priority",
        stp_hello: "Hello interval (s)",
        stp_maxage: "Max age (s)",
        stp_fwd: "Forward delay (s)",
        stp_txhold: "BPDU transmit limit",
        stp_bridge_apply: "Apply bridge settings",
        stp_times_err: "Max age must be between 2 × (Hello interval + 1) and 2 × (forward delay − 1).",
        stp_off_msg: "Spanning tree disabled.",
        stp_bridge: "Bridge",
        stp_root: "Root",
        stp_root_self: "this bridge is the root",
        stp_via: "via port",
        stp_cost: "path cost",
        stp_tc: "topology changes",
        stp_prio_note: "Lower priority wins the root election (default 8 = 32768). Settings apply immediately; use Save to flash to keep them.",
        stp_portcfg: "Port configuration",
        stp_edge: "Edge",
        stp_pcost: "Path cost",
        stp_pprio: "Priority",
        stp_guard: "Guard",
        stp_filter: "BPDU filter",
        stp_p2p: "Point-to-point",
        stp_port_note: "Edge ports forward immediately and cause no topology change; Auto treats a port as edge after 3 s without BPDUs, and any received BPDU revokes it. Path cost 0 = automatic.",
        stp_status: "Port status",
        stp_role: "Role",
        stp_db: "Designated bridge",
        stp_dp: "Designated port",
        stp_dc: "Designated cost",
        stp_oedge: "Operational edge",
        stp_op2p: "Operational P2P",
        stp_s0: "disabled",
        stp_s1: "blocking",
        stp_s2: "learning",
        stp_s3: "forwarding",
        stp_r1: "Root port",
        stp_r2: "Designated port",
        stp_r3: "Alternate port",
        stp_trip: "guard tripped",
        stp_trip_t: "Change the guard of this port and press apply to bring it back",
        stp_g_none: "None",
        stp_g_bpdu: "BPDU",
        stp_g_root: "Root guard",
        stp_en_q: "Enable spanning tree?",
        stp_en_d: "Non-edge ports may block for up to twice the forward delay. Edge ports forward immediately.",
        stp_dis_q: "Disable spanning tree?",
        stp_dis_d: "Disabling spanning tree can allow Layer 2 loops.",
        stp_cost_err: "Path cost must be 0-200000000",
        lldp_enabled: "LLDP Enabled",
        lldp_portname: "Name",
        lldp_enable: "Send Frames",
        stp_pcs: "Path cost",
        stp_pcs_long: "Long (32 bit)",
        stp_pcs_short: "Short (16 bit)",
        stp_bh: "BPDUs while disabled",
        stp_bh_flood: "Flood",
        stp_bh_filter: "Filter",
        stp_r4: "Backup port",
        stp_times: "max age / forward delay",
        stp_proto: "Protocol",
        stp_nolink: "no link",
        stp_lasttc: "last",
        stp_mcheck: "Check",
        stp_mcheck_t: "Send RST BPDUs again to find out whether the neighbour still needs 802.1D",
        stp_cnt: "Counters",
        stp_crx: "BPDUs received",
        stp_ctx: "BPDUs sent",
        stp_ctrx: "TC received",
        stp_cttx: "TC sent",
        stp_cage: "Last BPDU (s ago)",
        st_txg: "TX good",
        st_txb: "TX errors",
        st_rxg: "RX good",
        st_rxb: "RX errors",
        st_details: "Details",
        st_counters: "MIB counters",
        st_nonzero: "non-zero only",
        st_autoref: "auto-refresh",
        st_counter: "Counter",
        st_value: "Value",
        st_fail: "failed to load counters",
        v_title: "VLANs",
        v_vid: "VLAN ID",
        v_members: "Members",
        v_tagged: "Tagged",
        v_untagged: "Untagged",
        v_pvid_on: "Ports with this PVID",
        v_empty: "No VLANs configured.",
        v_mgmt: "Management VLAN",
        v_mgmt_none: "untagged",
        v_add_title: "Add VLAN",
        v_rename_title: "Rename VLAN {n}",
        v_pvid_yes: "Yes",
        v_pvid_no: "No",
        v_editor: "VLAN editor",
        v_optional: "Optional",
        v_setmgmt_q: "Set {n} as the management ID?",
        v_setmgmt_t: "Set as management VLAN",
        v_member: "Member",
        v_pvid: "PVID",
        v_add: "Add a new VLAN",
        v_mgmt_c: "WARNING: You must be able to access this VLAN to continue to manage the switch.",
        v_legend: "U = untagged, T = tagged, - = non-member. Selecting U sets the port’s PVID for untagged ingress frames.",
        v_accept: "Accept",
        v_ing_all: "All",
        v_del_t: "Delete VLAN",
        v_rename: "Rename",
        v_rename_t: "Rename VLAN",
        v_del_q: "Delete VLAN {n}?",
        v_del_d: "Ports keep their PVID until reassigned.",
        v_vid_err: "Enter a VLAN ID (1-4094)",
        v_name_err: "Start with a letter. Use only letters, digits and underscores. The names d and mgmt are reserved.",
        v_loaded: "Loaded VLAN {n}",
        v_notfound: "VLAN {n} not found (a new one can still be created)",
        v_nomember: "Select at least one member port (or delete the VLAN instead)",
        v_members_unavailable: "Could not read VLAN membership. Reload the VLAN page and try again.",
        v_vid_first: "Enter a VLAN ID first",
        v_mgmt_q: "Set VLAN {n} as management VLAN?",
        v_vid_dup: "VLAN ID already exists",
        v_mgmt_d: "Management moves to the selected VLAN. Use the serial console if you lose access.",
        v_mgmt_tt: "Move management to another VLAN before deleting this one.",
        l2_static_title: "Static MAC table",
        l2_dynamic_title: "Dynamic IP/MAC table",
        l2_static_name: "Hostname (optional)",
        l2_static_add: "Add entry",
        l2_static_pin: "Make static",
        l2_static_invalid: "Enter a unicast MAC, a valid VLAN and port",
        l2_static_name_limit: "Hostname is limited to 40 UTF-8 bytes.",
        l2_static_full: "The static table supports up to 16 entries",
        l2_aging: "Aging time",
        l2_aging_hint: "Seconds (1–13107, default ≈300). Press Enter or leave the field to apply.",
        l2_filter: "Filter",
        l2_hostname: "Hostname",
        l2_flush: "Flush learned entries",
        l2_static: "static",
        l2_learned: "learned",
        l2_loading: "loading...",
        l2_failed: "load failed",
        l2_del_t: "Delete entry",
        l2_flush_q: "Clear all learned MAC entries?",
        m_title: "Port mirroring",
        m_active: "active",
        m_monitor: "Monitor port",
        m_both: "Both",
        m_note: "Both = mirror RX and TX of the port to the monitor port.",
        m_none: "Select at least one mirrored port",
        iso_title: "Port isolation",
        iso_from: "Ingress port",
        iso_to: "Egress port",
        iso_all: "Allow all",
        iso_intro: "Each ingress port forwards only to the egress ports selected in its row.",
        iso_legend: "A port’s own cell is always allowed. Red port numbers indicate a blocked destination.",
        lag_hash: "Hash:",
        lag_label: "LAG",
        lag_group: "LAG {n}",
        lag_note: "A LAG needs at least one member to be saved in the startup config; applying an empty group clears it.",
        lacp_heading: "LACP (802.3ad)",
        lag_mode: "Mode",
        lag_static: "Static",
        lacp_neg: "negotiating",
        lacp_agg: "aggregator",
        lacp_members: "active members",
        lacp_hint: "Select ports and click Apply to start LACP.",
        lacp_actor: "Actor",
        lacp_partner: "Partner",
        lacp_rxstate: "RX state",
        lacp_rx: "LACPDUs received",
        lacp_psys: "Partner system",
        lag_clear_q: "Clear LAG {n}?",
        lag_clear_d: "All member ports return to normal operation.",
        e_title: "Energy Efficient Ethernet",
        e_adv: "Local advertisement",
        e_lp: "Partner advertisement",
        e_active: "Active",
        e_enable: "Enable",
        e_note: "Shows EEE capabilities at 100M, 1G and 2.5G on compatible copper ports.",
        e_idle: "Idle",
        bw_title: "Bandwidth limits",
        bw_h: "Mbit/s, 0.016-10000",
        bw_in: "Ingress limit",
        bw_out: "Egress limit",
        bw_exceed: "When exceeded",
        bw_fc: "Flow control",
        bw_drop: "Drop",
        bw_in_err: "Ingress limit must be 0.016-10000 Mbit/s",
        bw_out_err: "Egress limit must be 0.016-10000 Mbit/s",
        sc_title: "Storm control",
        sc_h: "per port and traffic type, empty = off",
        sc_bcast: "Broadcast",
        sc_mcast: "Multicast",
        sc_ucast: "Unknown unicast",
        sc_umcast: "Unknown multicast",
        sc_err: "Storm limit must be 1-1048575 pps or 1-10000000 Kbit/s",
        sc_note: "Frames of a type above its limit are dropped where they enter the switch.",
        sy_network: "Network",
        sy_mode: "Addressing",
        sy_static: "Static",
        sy_dhcp_t: "Request address via DHCP",
        sy_services: "Services",
        nav_multicast: "Multicast",
        mld_note: "MLDv1 uses hardware snooping. MLDv2 reports and unknown IPv6 multicast are flooded within the VLAN.",
        multicast_router_ports: "Static router ports",
        igmp_router_note: "Only active VLAN members can act as routers. Clear all selections to remove the settings for this VLAN.",
        mld_router_note: "Applies to MLDv1 snooping across the switch. Clear all selections to remove the setting.",
        nav_igmp: "IGMP Snooping",
        nav_mld: "MLD Snooping",
        mc_groups: "IGMP group memberships",
        mc_mac: "Multicast MAC",
        mc_members: "Listener ports",
        mc_forward: "Forwarding ports",
        mc_empty: "No group memberships learned.",
        mc_off: "IGMP snooping is disabled.",
        mc_rates: "Port activity (packets/s)",
        mc_bcast_rx: "Broadcast RX",
        mc_bcast_tx: "Broadcast TX",
        mc_mcast_rx: "Multicast RX",
        mc_mcast_tx: "Multicast TX",
        mc_read_failed: "Could not read multicast status.",
        "nav_dhcp-snooping": "DHCP Snooping",
        sy_dhcp_trust: "Trusted ports",
        sy_dhcp_trust_required: "Select at least one trusted port toward a DHCP server.",
        sy_sysip: "server IP",
        sy_server: "Server",
        sy_port: "Port",
        sy_sesstmo: "Session timeout (s)",
        sy_sesstmo_err: "Session timeout must be 1-65535 s",
        sy_telnet_note: "Telnet sends the administrator password without encryption on TCP port 23.",
        sy_password: "Password",
        sy_newpw: "New password",
        sy_repeat: "Repeat",
        sy_pwapply: "Change password",
        sy_pw_note: "Takes effect immediately; save to flash to keep it after reboot.",
        sy_console: "Console",
        sy_cmd: "CLI command...",
        sy_send: "Send",
        sy_startup: "Startup configuration",
        sy_replayed: "replayed on every boot, with unknown lines highlighted before writing",
        sy_reload: "Reload from flash",
        sy_cfg_backup: "Download backup",
        sy_cfg_import: "Import file",
        sy_cfg_bad_file: "Select a nonempty UTF-8 configuration file.",
        sy_write: "Write to flash",
        sy_maint: "Maintenance",
        sy_reboot: "Reboot switch",
        sy_reboot_schedule: "Scheduled reboot",
        sy_reboot_time: "Reboot time",
        sy_reboot_note: "Select the days to reboot. Clear all days to disable. The switch clock must be set.",
        sy_mon: "Mon", sy_tue: "Tue", sy_wed: "Wed", sy_thu: "Thu",
        sy_fri: "Fri", sy_sat: "Sat", sy_sun: "Sun",
        sy_factory_reset: "Restore factory settings",
        sy_lang: "Language",
        sy_ip_err: "Invalid IP / netmask / gateway",
        sy_host_err: "Use 1–23 printable ASCII characters, excluding spaces, double quotes and backslashes.",
        sy_net_q: "Apply network settings?",
        sy_net_d: "The management IP changes to {ip}: this page will need to be reopened there.",
        sy_ip_changed: "IP changed, reconnect at http://{ip}/",
        sy_dhcp_q: "Switch to DHCP?",
        sy_dhcp_d: "The switch requests an address via DHCP. You must find its new IP to reconnect.",
        sy_sysip_err: "Invalid syslog server IP",
        sy_dns1: "Primary DNS",
        sy_dns2: "Secondary DNS",
        sy_dns_err: "Invalid DNS server IP",
        sy_dns_dhcp: "from DHCP: {ip}",
        sy_time: "Time",
        sy_browser_sync: "Sync with browser",
        sy_browser_synced: "Clock synced with the browser",
        sy_manual_ago: "{n} min ago (manual)",
        sy_ntp: "NTP",
        sy_ntpsrv: "NTP server",
        sy_ntpsrv_p: "host name or IPv4 address",
        sy_ntpint: "Sync interval (min)",
        sy_tz: "Time zone",
        sy_dst: "Daylight saving",
        sy_dst_eu: "Europe",
        sy_dst_us: "United States",
        sy_now: "Local time",
        sy_sync: "Last synchronisation",
        sy_ntpaddr: "Server address",
        sy_nosync: "not synchronised",
        sy_waiting: "waiting for the server",
        sy_ago: "{n} min ago",
        sy_ntp_err: "Enter the host name or IPv4 address of the NTP server",
        sy_ntpint_err: "Sync interval must be 1–1440 minutes.",
        sy_time_note: "Rebooting resets the clock. With NTP enabled, the clock syncs when the server is reachable. Save to flash to keep these settings.",
        sy_sysport_err: "Syslog port must be 1-65535",
        sy_pw_len: "Password: 1-20 bytes",
        sy_pw_space: "Passwords cannot contain whitespace.",
        sy_pw_match: "Passwords do not match",
        sy_pw_q: "Change admin password?",
        sy_pw_d: "Changing the password ends all sessions. Sign in again and save to flash to keep it after reboot.",
        sy_reboot_q: "Reboot the switch?",
        sy_reboot_interrupt: "Network traffic will pause while the switch reboots.",
        sy_reboot_d: "There are UNSAVED changes and they will be lost. Save to flash first if you want to keep them.",
        sy_rebooting: "Rebooting. Reconnect in about 20 s.",
        sy_reboot_failed: "The reboot request failed (HTTP {n}).",
        sy_factory_q: "Restore factory settings?",
        sy_factory_d: "This replaces the startup configuration with the firmware defaults and reboots the switch. Its management address and password may change.",
        sy_factory_resetting: "Restoring factory settings and rebooting",
        sy_factory_failed: "The switch did not confirm the factory reset",
        sy_bytes: "bytes",
        cw_title: "Write this startup configuration?",
        cw_save_title: "Save running configuration to flash?",
        cw_info: "{n} / 4095 bytes, replayed line by line on every boot",
        cw_toolarge: "Configuration limit is 4095 bytes. Remove some lines before saving.",
        cw_longline: "Line {n} is {m} bytes. Shorten it to 126 bytes or fewer.",
        cw_unknown: "Unrecognized lines will be saved as entered. ",
        cw_empty: "(empty)",
        cw_writing: "Writing configuration...",
        cw_failed: "Configuration write failed (HTTP {n}).",
        cw_verify_fail: "Saved content differs from submitted content. The command log was kept.",
        cw_saved: "Startup configuration saved and verified",
        cw_log_pending: "Startup configuration saved. Changes are still listed in the command log.",
        cw_collect: "Collecting running changes...",
        t_applied: "Applied: {c}",
        t_cmds: "{n} command(s) applied",
        t_rejected: "command rejected: {c}",
        t_failed: "failed: {c}",
        fw_title: "Firmware update",
        fw_intro: "Upload an RTLPlayground image (512 KiB .bin). The image is staged to flash and CRC-checked; on success the switch reboots itself, re-verifies the image and applies it. The startup configuration is preserved.",
        fw_upload: "Upload",
        fw_checking: "{f}: {n} bytes. Checking...",
        fw_size_err: "Image is {n} bytes. Expected 524288 bytes (512 KiB).",
        fw_magic_err: "missing bank header / LJMP magic: not a firmware image",
        fw_crc_err: "CRC16 check failed: corrupt image",
        fw_valid: "valid RTLPlayground image (size, magic and CRC16 OK)",
        fw_q: "Upload firmware?",
        fw_other: "This image was not built for this switch ({m}): its SFP, LED and button pins may differ. Upload it only if you are sure.",
        fw_d: "On a good checksum the switch resets itself and applies the image during boot (the startup config is preserved). Do not power it off until it comes back.",
        fw_finishing: "finishing flash write... {s} s",
        fw_uploading: "uploading... {p}% / {s} s",
        fw_verified: "checksum verified, the switch is rebooting...",
        fw_rejected: "The switch rejected the firmware image",
        fw_lost: "upload failed: connection lost mid-transfer",
        fw_noreboot: "no reboot detected: the image was most likely rejected. If updating from old firmware, verify the version in the sidebar after logging in again.",
        fw_applied: "Firmware update complete",
        fw_done_t: "Firmware updated",
        fw_done: "The switch verified the image and rebooted into it. The session was reset, so you will be asked to log in again.",
        fw_login: "Go to login",
        fw_busy: "A firmware update is in progress.",
        fw_rebooting: "switch is rebooting...",
        fw_timeout: "No connection after 150 s. Check power or the serial console.",
        fw_toosmall: "Updates via HTTP are not supported on flash sizes < 1MB"
    },
    zh: {
        nav_acl: "访问控制",
        nav_sfp: "光模块",
        snmp_read_only: "只读",
        snmp_agent: "SNMP 代理",
        snmp_enabled: "已启用",
        snmp_disabled: "已停用",
        snmp_manager: "允许的管理端",
        snmp_manager_note: "输入 CIDR 格式的 IPv4 地址或网段，单台主机使用 /32。",
        snmp_community: "团体名",
        snmp_community_set: "留空可保留当前团体名。",
        snmp_community_unset: "请先设置团体名。",
        snmp_save_note: "保存到闪存后，重启仍会保留这些设置。",
        snmp_invalid_manager: "请输入有效的 IPv4 地址或网段，前缀长度为 /1 至 /32。",
        snmp_invalid_community: "请输入 1 至 32 个不含空格的可打印 ASCII 字符。",
        sy_ip2: "第二管理 IPv4 地址",
        sy_mask2: "第二管理子网掩码",
        sy_led_panel: "面板指示灯",
        sy_led_ports: "端口指示灯",
        sy_network_reboot: "保存网络设置后交换机将重启。",
        sy_mac_error: "请输入单播 MAC 地址，留空时恢复出厂地址。",
        sy_ip2_error: "请输入第二管理地址及有效的子网掩码。",
        feature_load_error: "页面加载失败，请重新选择该页面。",
        nav_dash: "首页",
        nav_ports: "端口配置",
        nav_stp: "生成树",
        nav_vlan: "VLAN",
        nav_l2: "IP/MAC",
        "nav_port-control": "端口控制",
        "nav_link-control": "链路控制",
        nav_bw: "带宽控制",
        nav_menu_open: "打开导航菜单",
        nav_menu_close: "关闭导航菜单",
        nav_system: "系统",
        nav_tools: "工具",
        nav_dhcp: "DHCP",
        "nav_dhcp-server": "DHCP 服务器",
        dhcpd_first: "起始地址",
        dhcpd_last: "结束地址",
        dhcpd_vlan: "服务 VLAN",
        dhcpd_management: "管理 VLAN",
        dhcpd_address: "服务器 IP",
        dhcpd_lease: "租期（秒）",
        dhcpd_option_mode: "Option 43 模式",
        dhcpd_option_value: "Option 43 值",
        dhcpd_none: "无",
        dhcpd_option_error: "请输入 1–32 字节的十六进制值或可打印 ASCII。",
        dhcpd_note: "服务 /24 网段内可用 .1–.254。地址池跳过服务器和同网段网关。网关和首选 DNS 留空时使用系统设置。",
        dhcpd_client_note: "请将管理接口设为静态地址，再启用 DHCP 服务器。",
        dhcpd_pool_error: "请填写服务器所在 /24 网段内的有效地址范围和网络参数。",
        nav_cabletest: "铜缆诊断",
        cable_start: "开始测试",
        cable_pair: "线对",
        cable_distance: "故障距离（估算）",
        cable_confirm: "测试会短暂断开所选端口的链路。",
        cable_idle: "就绪",
        cable_running: "正在测试端口 {port}…",
        cable_done: "端口 {port} 测试完成",
        cable_timeout: "端口 {port} 测试超时",
        cable_read_error: "无法读取铜缆诊断状态。",
        cable_no_ports: "没有支持测试的铜口",
        cable_unknown: "未知",
        cable_ok: "正常",
        cable_open: "开路",
        cable_short: "短路",
        cable_cross: "线对间短路",
        cable_mismatch: "阻抗异常",
        ping_settings: "设置",
        ping_type: "地址类型",
        ping_host: "主机名",
        ping_target: "目标地址",
        ping_count: "发包数",
        ping_stop: "停止",
        ping_results: "Ping 结果",
        ping_status: "状态",
        ping_sent: "已发送",
        ping_received: "已接收",
        ping_loss: "丢包率",
        ping_min: "最小延迟",
        ping_max: "最大延迟",
        ping_avg: "平均延迟",
        ping_idle: "就绪",
        ping_resolving: "正在解析主机名…",
        ping_running: "正在运行…",
        ping_done: "已完成",
        ping_stopped: "已停止",
        ping_dns_failed: "DNS 解析失败",
        ping_unreachable: "目标或网关不可达",
        ping_invalid: "请输入有效的目标地址",
        ping_read_failed: "无法读取 Ping 结果",
        wol_mac: "MAC 地址",
        wol_mac_p: "aa:bb:cc:dd:ee:ff",
        wol_vlan: "VLAN (可选)",
        wol_vlan_p: "自动",
        wol_title: "网络唤醒",
        wol_schedule_note: "交换机校时后，按本地时间执行。留空时仅手动唤醒。",
        wol_daily: "每日唤醒",
        wol_actions: "其他操作",
        wol_add: "添加主机",
        wol_wake: "唤醒",
        wol_name_err: "请输入主机名称（UTF-8 最多 31 字节）",
        wol_load_err: "无法读取定时唤醒列表",
        wol_sent: "魔术包已发送",
        wol_mac_err: "请输入有效的 MAC 地址",
        wol_unicast_err: "请输入目标网卡的单播 MAC 地址",
        wol_vlan_err: "VLAN 必须为 0-4094 或留空",
        hdr_dirty: "未保存的更改",
        hdr_dirty_t: "查看未保存的更改",
        changes_reboot: "丢弃并重启",
        changes_note: "丢弃更改会重启交换机并重新加载启动配置，连接将短暂中断。",
        changes_empty: "未找到待保存的配置命令。",
        changes_updated: "待保存的更改已更新，请核对后再丢弃。",
        hdr_save: "保存到 Flash",
        hdr_save_t: "将运行配置保存到 Flash",
        hdr_logout: "退出登录",
        th_auto: "跟随系统",
        sy_display: "显示",
        sy_theme: "主题",
        sy_display_note: "仅保存在此浏览器中。",
        th_light: "浅色",
        th_dark: "深色",
        c_port: "端口",
        c_name: "名称",
        c_field: "项目",
        c_controls: "操作",
        c_link: "链路",
        c_apply: "应用",
        c_cancel: "取消",
        c_confirm: "确认",
        c_close: "关闭",
        c_refresh: "刷新",
        c_off: "关",
        c_offc: "关",
        c_down: "未连接",
        c_on: "开",
        c_auto: "自动",
        c_delete: "删除",
        c_type: "类型",
        c_state: "状态",
        c_enabled: "启用",
        c_load: "读取",
        c_disable: "禁用",
        c_sfp: "SFP",
        c_full: "全双工",
        c_half: "半双工",
        c_yes: "是",
        c_no: "否",
        d_system: "系统",
        d_tx_rate: "TX 速率",
        d_rx_rate: "RX 速率",
        i_host: "主机名",
        i_ip: "IP 地址",
        i_mask: "子网掩码",
        i_gw: "网关",
        i_mac: "MAC",
        i_fw: "固件",
        i_built: "构建日期",
        i_uptime: "运行时间",
        i_uptime_d: "{d}天 {t}",
        i_current_time: "当前时间",
        i_hw: "硬件",
        i_pcb: "PCB",
        i_temp: "温度",
        i_flash: "Flash",
        i_syslog: "Syslog",
        p_state: "状态",
        p_disabled: "已禁用",
        p_pkts: "个包",
        p_module: "模块",
        p_temp: "温度",
        p_vcc: "供电电压",
        p_txbias: "TX 偏置电流",
        p_txpower: "TX 光功率",
        p_rxpower: "RX 光功率",
        p_reported: "（模块报告）",
        p_txfault: "TX 故障",
        p_txdis: "TX 禁用",
        p_rxlos: "RX 信号丢失",
        p_adv: "通告能力",
        pt_title: "端口配置",
        pt_conn: "已学习 MAC 数",
        pt_speed: "速率",
        pt_mtu: "MTU",
        pt_sfp_note: "点击「保存到 Flash」可在重启后保留 SFP 速率。",
        pt_name_err: "端口名最多 15 个字符，不含空白字符。留空可清除。",
        pt_mtu_err: "MTU 必须为 64–16383 字节。",
        stp_title: "生成树",
        stp_h: "STP / RSTP",
        stp_version: "版本",
        stp_v_stp: "STP 兼容",
        stp_prio: "网桥优先级",
        stp_hello: "Hello 间隔（秒）",
        stp_maxage: "最大老化时间（秒）",
        stp_fwd: "转发延迟（秒）",
        stp_txhold: "BPDU 发送上限",
        stp_bridge_apply: "应用网桥设置",
        stp_times_err: "最大老化时间须介于 2 ×（Hello 间隔 + 1）和 2 ×（转发延迟 − 1）之间。",
        stp_off_msg: "生成树已禁用。",
        stp_bridge: "网桥",
        stp_root: "根桥",
        stp_root_self: "本网桥为根桥",
        stp_via: "经由端口",
        stp_cost: "路径开销",
        stp_tc: "拓扑变更次数",
        stp_prio_note: "优先级数值越小越容易被选为根桥 (默认 8 = 32768)。设置立即生效，如需保留请保存到 Flash。",
        stp_portcfg: "端口配置",
        stp_edge: "边缘端口",
        stp_pcost: "路径开销",
        stp_pprio: "优先级",
        stp_guard: "保护",
        stp_filter: "BPDU 过滤",
        stp_p2p: "点对点",
        stp_port_note: "边缘端口立即转发且不触发拓扑变更；自动模式下 3 秒未收到 BPDU 即视为边缘端口，收到 BPDU 后立即撤销。路径开销 0 = 自动。",
        stp_status: "端口状态",
        stp_role: "角色",
        stp_db: "指定网桥",
        stp_dp: "指定端口",
        stp_dc: "指定开销",
        stp_oedge: "边缘端口状态",
        stp_op2p: "点对点状态",
        stp_s0: "禁用",
        stp_s1: "阻塞",
        stp_s2: "学习",
        stp_s3: "转发",
        stp_r1: "根端口",
        stp_r2: "指定端口",
        stp_r3: "替代端口",
        stp_trip: "保护触发",
        stp_trip_t: "更改此端口的保护设置并应用即可恢复",
        stp_g_none: "无",
        stp_g_bpdu: "BPDU",
        stp_g_root: "根保护",
        stp_en_q: "启用生成树?",
        stp_en_d: "非边缘端口最多阻塞两倍转发延迟。边缘端口立即转发。",
        stp_dis_q: "禁用生成树?",
        stp_dis_d: "禁用生成树可能引发二层环路。",
        stp_cost_err: "路径开销范围为 0-200000000",
        lldp_enabled: "LLDP 启用",
        lldp_portname: "名称",
        lldp_enable: "发送帧",
        stp_pcs: "路径开销",
        stp_pcs_long: "长格式 (32 bit)",
        stp_pcs_short: "短格式 (16 bit)",
        stp_bh: "STP 禁用时的 BPDU 处理方式",
        stp_bh_flood: "泛洪",
        stp_bh_filter: "过滤",
        stp_r4: "备份端口",
        stp_times: "最大老化时间 / 转发延迟",
        stp_proto: "协议",
        stp_nolink: "无链路",
        stp_lasttc: "上次拓扑变更",
        stp_mcheck: "重新检查",
        stp_mcheck_t: "重新发送 RST BPDU，以确认邻居是否仍需要 802.1D 兼容模式",
        stp_cnt: "计数器",
        stp_crx: "收到的 BPDU",
        stp_ctx: "发送的 BPDU",
        stp_ctrx: "收到的 TC",
        stp_cttx: "发送的 TC",
        stp_cage: "距上次收到 BPDU（秒）",
        st_txg: "TX 正常",
        st_txb: "TX 错误",
        st_rxg: "RX 正常",
        st_rxb: "RX 错误",
        st_details: "详情",
        st_counters: "MIB 计数器",
        st_nonzero: "仅显示非零",
        st_autoref: "自动刷新",
        st_counter: "计数器",
        st_value: "值",
        st_fail: "读取计数器失败",
        v_title: "VLAN",
        v_vid: "VLAN ID",
        v_members: "成员",
        v_tagged: "带标签",
        v_untagged: "无标签",
        v_pvid_on: "使用此 PVID 的端口",
        v_empty: "尚未配置 VLAN。",
        v_mgmt: "管理 VLAN",
        v_mgmt_none: "untagged",
        v_add_title: "添加 VLAN",
        v_rename_title: "重命名 VLAN {n}",
        v_pvid_yes: "是",
        v_pvid_no: "否",
        v_editor: "VLAN 编辑器",
        v_optional: "可选",
        v_setmgmt_q: "将 {n} 设为管理 VLAN ID？",
        v_setmgmt_t: "设为管理 VLAN",
        v_member: "成员",
        v_pvid: "PVID",
        v_add: "添加新 VLAN",
        v_mgmt_c: "警告：必须能够访问此 VLAN，才能继续管理交换机。",
        v_legend: "U 为无标签成员，T 为带标签成员，- 为非成员。选 U 会将该 VLAN 设为端口 PVID，供入站无标签帧使用。",
        v_accept: "接受",
        v_ing_all: "全部",
        v_del_t: "删除 VLAN",
        v_rename: "重命名",
        v_rename_t: "重命名 VLAN",
        v_del_q: "删除 VLAN {n}?",
        v_del_d: "端口的 PVID 在重新分配前保持不变。",
        v_vid_err: "请输入 VLAN ID (1-4094)",
        v_name_err: "以字母开头，只能使用字母、数字和下划线。d 和 mgmt 为保留名称。",
        v_loaded: "已读取 VLAN {n}",
        v_notfound: "VLAN {n} 不存在 (仍可新建)",
        v_nomember: "请至少选择一个成员端口 (或改为删除该 VLAN)",
        v_members_unavailable: "未能读取 VLAN 成员，请重新进入 VLAN 页面后重试。",
        v_vid_first: "请先输入 VLAN ID",
        v_vid_dup: "该 VLAN ID 已存在",
        v_mgmt_q: "将 VLAN {n} 设为管理 VLAN?",
        v_mgmt_d: "管理接口将切换到所选 VLAN。若失去连接，请通过串口控制台恢复。",
        v_mgmt_tt: "删除前，先将管理接口移到其他 VLAN。",
        l2_static_title: "静态 MAC 地址表",
        l2_dynamic_title: "动态 IP/MAC 地址表",
        l2_static_name: "主机名（可选）",
        l2_static_add: "添加条目",
        l2_static_pin: "转为静态",
        l2_static_invalid: "请输入单播 MAC、有效的 VLAN 和端口",
        l2_static_name_limit: "主机名最多 40 字节（UTF-8）。",
        l2_static_full: "静态表最多支持 16 条",
        l2_aging: "老化时间",
        l2_aging_hint: "秒（1–13107，默认约 300）。按回车或离开输入框应用。",
        l2_filter: "过滤",
        l2_hostname: "主机名",
        l2_flush: "清除学习条目",
        l2_static: "静态",
        l2_learned: "动态学习",
        l2_loading: "加载中...",
        l2_failed: "加载失败",
        l2_del_t: "删除条目",
        l2_flush_q: "清除全部学习到的 MAC 条目？",
        m_title: "端口镜像",
        m_active: "已启用",
        m_monitor: "镜像目的端口",
        m_both: "双向",
        m_note: "双向 = 将该端口的 RX 和 TX 都镜像到目的端口。",
        m_none: "请至少选择一个被镜像端口",
        iso_title: "端口隔离",
        iso_from: "入口端口",
        iso_to: "出口端口",
        iso_all: "全部放行",
        iso_intro: "每个入口端口只向该行勾选的出口转发帧。",
        iso_legend: "端口自身始终放行。红色端口号表示该行有出口被限制。",
        lag_hash: "哈希:",
        lag_label: "汇聚组",
        lag_group: "汇聚组 {n}",
        lag_note: "汇聚组至少需要一个成员端口才能保存到启动配置。应用空组将清除该组。",
        lacp_heading: "LACP (802.3ad)",
        lag_mode: "模式",
        lag_static: "静态",
        lacp_neg: "协商中",
        lacp_agg: "聚合器",
        lacp_members: "活动成员",
        lacp_hint: "选择端口后点击「应用」，开始 LACP 协商。",
        lacp_actor: "本端",
        lacp_partner: "对端",
        lacp_rxstate: "接收状态",
        lacp_rx: "已接收的 LACPDU",
        lacp_psys: "对端系统",
        lag_clear_q: "清除汇聚组 {n}？",
        lag_clear_d: "所有成员端口恢复正常工作。",
        e_title: "节能以太网 (EEE)",
        e_adv: "本端通告",
        e_lp: "对端通告",
        e_active: "已生效",
        e_enable: "启用",
        e_note: "支持 EEE 的电口显示 100M、1G 和 2.5G 的通告。",
        e_idle: "空闲",
        bw_title: "带宽限制",
        bw_h: "Mbit/s，0.016-10000",
        bw_in: "入口限速",
        bw_out: "出口限速",
        bw_exceed: "超限动作",
        bw_fc: "流量控制",
        bw_drop: "丢弃",
        bw_in_err: "入口限速范围为 0.016-10000 Mbit/s",
        bw_out_err: "出口限速范围为 0.016-10000 Mbit/s",
        sc_title: "风暴控制",
        sc_h: "按端口和流量类型设置，留空表示关闭",
        sc_bcast: "广播",
        sc_mcast: "组播",
        sc_ucast: "未知单播",
        sc_umcast: "未知组播",
        sc_err: "风暴控制阈值必须为 1-1048575 pps 或 1-10000000 Kbit/s",
        sc_note: "超过对应类型限值的数据帧会在进入交换机时被丢弃。",
        sy_network: "网络",
        sy_mode: "地址分配",
        sy_static: "静态",
        sy_dhcp_t: "通过 DHCP 获取地址",
        sy_services: "服务",
        nav_multicast: "组播",
        mld_note: "硬件侦听 MLDv1。MLDv2 报告和未知 IPv6 组播在 VLAN 内泛洪。",
        multicast_router_ports: "静态路由端口",
        igmp_router_note: "只有符合转发条件的 VLAN 成员端口可作为路由端口。取消全部勾选可清除该 VLAN 的设置。",
        mld_router_note: "适用于整台交换机的 MLDv1 侦听。取消全部勾选可清除设置。",
        nav_igmp: "IGMP 侦听",
        nav_mld: "MLD 侦听",
        mc_groups: "IGMP 成员表",
        mc_mac: "组播 MAC",
        mc_members: "成员端口",
        mc_forward: "转发端口",
        mc_empty: "尚未学习到组播成员。",
        mc_off: "IGMP 侦听已关闭。",
        mc_rates: "端口活动（包/秒）",
        mc_bcast_rx: "广播接收",
        mc_bcast_tx: "广播发送",
        mc_mcast_rx: "组播接收",
        mc_mcast_tx: "组播发送",
        mc_read_failed: "无法读取组播状态。",
        "nav_dhcp-snooping": "DHCP 侦听",
        sy_dhcp_trust: "可信端口",
        sy_dhcp_trust_required: "请选择至少一个通往 DHCP 服务器的可信端口。",
        sy_sysip: "服务器 IP",
        sy_server: "服务器",
        sy_port: "端口",
        sy_sesstmo: "会话超时（秒）",
        sy_sesstmo_err: "会话超时必须为 1-65535 秒",
        sy_telnet_note: "Telnet 通过 TCP 23 明文传输管理员密码。",
        sy_password: "密码",
        sy_newpw: "新密码",
        sy_repeat: "重复输入",
        sy_pwapply: "修改密码",
        sy_pw_note: "立即生效；如需重启后保留请保存到 Flash。",
        sy_console: "控制台",
        sy_cmd: "CLI 命令...",
        sy_send: "发送",
        sy_startup: "启动配置",
        sy_replayed: "每次启动时重新执行，未知行会在写入前高亮显示。",
        sy_reload: "从 Flash 重新读取",
        sy_cfg_backup: "下载备份",
        sy_cfg_import: "导入文件",
        sy_cfg_bad_file: "请选择非空的 UTF-8 配置文件。",
        sy_write: "写入 Flash",
        sy_maint: "维护",
        sy_reboot: "重启交换机",
        sy_reboot_schedule: "定时重启",
        sy_reboot_time: "重启时间",
        sy_reboot_note: "选择重启的星期，全部取消即关闭。交换机需先完成校时。",
        sy_mon: "周一", sy_tue: "周二", sy_wed: "周三", sy_thu: "周四",
        sy_fri: "周五", sy_sat: "周六", sy_sun: "周日",
        sy_factory_reset: "恢复出厂设置",
        sy_lang: "语言",
        sy_ip_err: "IP / 子网掩码 / 网关无效",
        sy_host_err: "主机名须为 1–23 个可打印 ASCII 字符，不含空格、双引号或反斜杠。",
        sy_net_q: "应用网络设置?",
        sy_net_d: "管理 IP 将变为 {ip}，需要使用新地址重新打开本页面。",
        sy_ip_changed: "IP 已更改，请访问 http://{ip}/ 重新连接",
        sy_dhcp_q: "切换到 DHCP?",
        sy_dhcp_d: "交换机将通过 DHCP 请求地址。您需要查到新的 IP 才能重新连接。",
        sy_sysip_err: "syslog 服务器 IP 无效",
        sy_dns1: "首选 DNS",
        sy_dns2: "备用 DNS",
        sy_dns_err: "DNS 服务器 IP 地址无效",
        sy_dns_dhcp: "DHCP 下发：{ip}",
        sy_time: "时间",
        sy_browser_sync: "与浏览器同步",
        sy_browser_synced: "已与浏览器同步时间",
        sy_manual_ago: "{n} 分钟前（手动同步）",
        sy_ntp: "NTP",
        sy_ntpsrv: "NTP 服务器",
        sy_ntpsrv_p: "主机名或 IPv4 地址",
        sy_ntpint: "同步间隔（分钟）",
        sy_tz: "时区",
        sy_dst: "夏令时",
        sy_dst_eu: "欧洲",
        sy_dst_us: "美国",
        sy_now: "本地时间",
        sy_sync: "上次同步时间",
        sy_ntpaddr: "服务器地址",
        sy_nosync: "未同步",
        sy_waiting: "正在等待服务器",
        sy_ago: "{n} 分钟前",
        sy_ntp_err: "请输入 NTP 服务器的主机名或 IPv4",
        sy_ntpint_err: "同步间隔须为 1–1440 分钟。",
        sy_time_note: "重启会重置时钟。启用 NTP 后，服务器可达时自动校时。保存到 Flash 可保留设置。",
        sy_sysport_err: "syslog 端口范围为 1-65535",
        sy_pw_len: "密码: 1-20 字节",
        sy_pw_space: "密码不能包含空白字符。",
        sy_pw_match: "两次输入的密码不一致",
        sy_pw_q: "修改管理员密码?",
        sy_pw_d: "修改密码会结束所有会话。重新登录后保存到 Flash，可在重启后保留新密码。",
        sy_reboot_q: "重启交换机?",
        sy_reboot_interrupt: "重启期间网络连接会暂时中断。",
        sy_reboot_d: "存在未保存的更改，重启后将丢失。如需保留请先保存到 Flash。",
        sy_rebooting: "正在重启，约 20 秒后可重新连接。",
        sy_reboot_failed: "重启请求失败（HTTP {n}）。",
        sy_factory_q: "恢复出厂设置？",
        sy_factory_d: "交换机将用固件内置的出厂设置覆盖启动配置并重启，管理地址和密码可能变化。",
        sy_factory_resetting: "正在恢复出厂设置并重启",
        sy_factory_failed: "未收到交换机的恢复出厂确认",
        sy_bytes: "字节",
        cw_title: "写入此启动配置?",
        cw_save_title: "将运行配置保存到 Flash?",
        cw_info: "{n} / 4095 字节，每次启动时逐行执行",
        cw_toolarge: "配置最多 4095 字节。保存前请删减部分内容。",
        cw_longline: "第 {n} 行有 {m} 字节，请缩短至 126 字节以内。",
        cw_unknown: "以下未识别的行将原样保存。 ",
        cw_empty: "(空)",
        cw_writing: "正在写入配置...",
        cw_failed: "配置写入失败（HTTP {n}）。",
        cw_verify_fail: "读回内容与提交内容不一致，命令日志已保留。",
        cw_saved: "启动配置已保存并校验",
        cw_log_pending: "启动配置已保存，更改仍在命令日志中。",
        cw_collect: "正在收集运行中的更改...",
        t_applied: "已应用: {c}",
        t_cmds: "已应用 {n} 条命令",
        t_rejected: "命令被拒绝: {c}",
        t_failed: "失败: {c}",
        fw_title: "固件升级",
        fw_intro: "上传 RTLPlayground 镜像 (512 KiB 的 .bin)。镜像会写入 Flash 并进行 CRC 校验；成功后交换机自动重启，再次校验并应用镜像。启动配置将被保留。",
        fw_upload: "上传",
        fw_checking: "{f}: {n} 字节。正在检查...",
        fw_size_err: "镜像为 {n} 字节，须为 524288 字节（512 KiB）。",
        fw_magic_err: "缺少 bank 头 / LJMP 魔数: 不是固件镜像",
        fw_crc_err: "CRC16 校验失败: 镜像已损坏",
        fw_valid: "有效的 RTLPlayground 镜像 (大小、魔数和 CRC16 正确)",
        fw_q: "上传固件?",
        fw_other: "此镜像并非为这台交换机（{m}）构建：其 SFP、LED 和按键引脚可能不同。只有在确认兼容的情况下才上传。",
        fw_d: "校验和正确时交换机会自动复位并在启动时应用镜像 (启动配置保留)。在其恢复前请勿断电。",
        fw_finishing: "正在完成 Flash 写入... {s} 秒",
        fw_uploading: "上传中... {p}% / {s} 秒",
        fw_verified: "校验和通过，交换机正在重启...",
        fw_rejected: "交换机拒绝了固件镜像",
        fw_lost: "上传失败: 传输中连接断开",
        fw_noreboot: "未检测到重启: 镜像很可能被拒绝。若从旧固件升级，请重新登录后在侧边栏确认版本。",
        fw_applied: "固件升级完成",
        fw_done_t: "固件已升级",
        fw_done: "交换机已校验镜像并以新镜像重启。会话已重置，需要重新登录。",
        fw_login: "前往登录",
        fw_busy: "正在更新固件。",
        fw_rebooting: "交换机正在重启...",
        fw_timeout: "150 秒后仍无法连接，请检查电源或串口控制台。",
        fw_toosmall: "闪存容量小于 1MB 时，不支持通过 HTTP 更新"
    }
};
var rtlLang = (function() {
    var s = null;
    try {
        s = localStorage.getItem("rtl_lang");
    } catch (e) {}
    if (s === "en" || s === "zh") return s;
    var browserLanguage = (navigator.language || "en").split("-")[0].toLowerCase();
    return browserLanguage === "zh" ? "zh" : "en";
})();

function t(k, v) {
    var s = LANG[rtlLang][k] || LANG.en[k] || k;
    if (v)
        for (var x in v) s = s.split("{" + x + "}").join(v[x]);
    return s;
}

var PACKET_UNITS = {
    zh: [[1000000000000n, "兆"], [100000000n, "亿"], [10000n, "万"]],
    en: [[1000000000000n, " Tr"], [1000000000n, " Bi"], [1000000n, " Mi"], [1000n, " Th"]]
};

function formatPacketCount(value) {
    var count = BigInt(value);
    var magnitude = count < 0n ? -count : count;
    for (var [scale, unit] of PACKET_UNITS[rtlLang]) {
        if (magnitude < scale) continue;
        var hundredths = (magnitude * 100n + scale / 2n) / scale;
        return (count < 0n ? "-" : "") + (hundredths / 100n) + "." +
            String(hundredths % 100n).padStart(2, "0") + unit;
    }
    return count.toString();
}

function setPacketCount(cell, value) {
    cell.textContent = value == null ? "-" : formatPacketCount(value);
    cell.title = value == null ? "" : BigInt(value).toString();
}

function i18nApply() {
    document.documentElement.lang = rtlLang === "zh" ? "zh-Hans" : "en";
    document.querySelectorAll("[data-i18n]").forEach(function(el) {
        el.textContent = t(el.getAttribute("data-i18n"))
    });
    document.querySelectorAll("[data-i18n-t]").forEach(function(el) {
        el.title = t(el.getAttribute("data-i18n-t"))
    });
    document.querySelectorAll("[data-i18n-a]").forEach(function(el) {
        el.setAttribute("aria-label", t(el.getAttribute("data-i18n-a")))
    });
    document.querySelectorAll("[data-i18n-p]").forEach(function(el) {
        el.placeholder = t(el.getAttribute("data-i18n-p"))
    });
}

var S = {
    ports: [],
    n: 0,
    info: {},
    detail: null,
    tip: null,
    dirty: false,
    prev: null,
    prevT: 0,
    rates: [],
};
var $ = function(id) {
    return document.getElementById(id)
};

function h(tag, attrs, kids) {
    var e = document.createElement(tag);
    if (attrs)
        for (var k in attrs) {
            if (k === "text") e.textContent = attrs[k];
            else if (k === "html") e.innerHTML = attrs[k];
            else if (k.slice(0, 2) === "on") e.addEventListener(k.slice(2), attrs[k]);
            else e.setAttribute(k, attrs[k]);
        }
    if (kids) kids.forEach(function(c) {
        e.appendChild(c)
    });
    return e;
}

function esc(s) {
    return String(s).replace(/[&<>"]/g, function(c) {
        return {
            "&": "&amp;",
            "<": "&lt;",
            ">": "&gt;",
            '"': "&quot;"
        } [c]
    })
}

function badge(txt, cls, tip) {
    return '<span class="badge' + (cls ? " " + cls : "") + '"' + (tip ? ' title="' + esc(tip) + '"' : "") + ">" + esc(txt) + (tip ? " 🛈" : "") + "</span>"
}

function linkUp(p) {
    return p.enabled && p.link && p.link !== "DOWN";
}

function linkText(p, duplex) {
    if (!p.enabled) return t("c_off");
    if (!linkUp(p)) return t("c_down");
    var speed = p.link === "1000M" ? "1G" : p.link;
    if (duplex && typeof p.full_duplex === "boolean") {
        return speed + "/" + t(p.full_duplex ? "c_full" : "c_half");
    }
    return speed;
}

function linkBadge(p) {
    return badge(linkText(p, true), linkUp(p) ? "ok" : "");
}

$("themeSel").value = selectedTheme;
$("themeSel").addEventListener("change", function() {
    selectedTheme = this.value;
    try {
        localStorage.setItem("theme", selectedTheme);
    } catch (e) {}
    applyTheme();
});
$("langSel").value = rtlLang;
$("langSel").addEventListener("change", function() {
    try {
        localStorage.setItem("rtl_lang", this.value);
    } catch (e) {}
    location.reload();
});
i18nApply();

var cardFields = "input.in, select.in";

function inputLength(input) {
    if (input.type === "number") return Math.max(input.min.length, input.max.length, 1);
    return Number(input.getAttribute("size")) || (input.maxLength > 0 ? input.maxLength : input.size);
}

function fitCardControls(card, selector) {
    if (!card.clientWidth) return;
    var inputWidth = 0, selectWidth = 0;
    var fields = card.querySelectorAll(selector);
    var labels = card.querySelectorAll(".row > .lb");
    if (!fields.length && !labels.length) return;
    fields.forEach(function(field) {
        if (field.matches("input")) field.style.setProperty("--input-content", inputLength(field) + "ch");
    });
    card.setAttribute("data-measuring-controls", "");
    fields.forEach(function(field) {
        var width = Math.ceil(field.getBoundingClientRect().width);
        if (field.matches("select")) selectWidth = Math.max(width, selectWidth);
        else inputWidth = Math.max(width, inputWidth);
    });
    var labelWidth = Math.ceil(Math.max(0, ...Array.from(labels, function(label) {
        return label.getBoundingClientRect().width;
    })));
    card.removeAttribute("data-measuring-controls");
    var shorter = Math.min(inputWidth, selectWidth);
    var similar = Math.abs(inputWidth - selectWidth) <= Math.max(36, shorter / 4);
    if (shorter && (similar || card.hasAttribute("data-align-controls")))
        inputWidth = selectWidth = Math.max(inputWidth, selectWidth);
    card.style.setProperty("--input-width", inputWidth ? inputWidth + "px" : "auto");
    card.style.setProperty("--select-width", selectWidth ? selectWidth + "px" : "auto");
    if (labels.length)
        card.style.setProperty("--row-label-width", labelWidth + "px");
}

function observeControlWidths(card) {
    var selector = card.hasAttribute("data-fit-selects") ? "select.in" : cardFields;
    var measured = selector + ", .row";
    var frame;
    function resize() {
        if (!frame) frame = requestAnimationFrame(function() {
            frame = 0;
            fitCardControls(card, selector);
        });
    }
    new ResizeObserver(resize).observe(card);
    new MutationObserver(function(changes) {
        if (changes.some(function(change) {
            var target = change.target.nodeType === 1 ? change.target : change.target.parentElement;
            return change.attributeName === "hidden" || (target && target.closest(measured)) ||
                Array.from(change.addedNodes).concat(Array.from(change.removedNodes)).some(function(node) {
                    return node.nodeType === 1 && (node.matches(measured) || node.querySelector(measured));
                });
        })) resize();
    }).observe(card, {
        childList: true, subtree: true, characterData: true, attributes: true,
        attributeFilter: ["hidden", "label", "min", "max", "maxlength", "size"]
    });
}
document.querySelectorAll(".match-control-width, [data-fit-selects]").forEach(observeControlWidths);

/* The firmware shares one output buffer across connections and delimits
 * responses by closing, so the next request must wait for the previous
 * BODY, not just its headers. */
var _q = Promise.resolve();
var fwUpdating = false;

function api(path, opts, binary) {
    return new Promise(function(resolve, reject) {
        _q = _q.then(function() {
            if (fwUpdating) {
                reject(new Error(t("fw_busy")));
                return;
            }
            opts = opts || {};
            var ctl = ("AbortController" in window) ? new AbortController() : null;
            if (ctl) opts.signal = ctl.signal;
            var to = setTimeout(function() {
                if (ctl) ctl.abort()
            }, 10000);
            return fetch(path, opts).then(function(r) {
                if (r.status === 401) {
                    clearTimeout(to);
                    if (!fwUpdating) location.href = "/login.html";
                    throw new Error("auth");
                }
                return (binary ? r.blob() : r.text()).then(function(body) {
                    clearTimeout(to);
                    resolve({
                        ok: r.ok,
                        status: r.status,
                        body: body
                    });
                });
            }).catch(function(e) {
                clearTimeout(to);
                reject(e)
            });
        });
    });
}

function getJSON(p) {
    return api(p).then(function(r) {
        if (!r.ok) throw new Error(p + " " + r.status);
        return JSON.parse(r.body)
    })
}

function getText(p) {
    return api(p).then(function(r) {
        if (!r.ok) throw new Error(p + " " + r.status);
        return r.body
    })
}

var CONF_CMDS = [
    /^ip2\s+(off|(\d{1,3}\.){3}\d{1,3}\s+(\d{1,3}\.){3}\d{1,3})$/,
    /^mac\s+[0-9a-f]{2}(:[0-9a-f]{2}){5}$/i,
    /^led\s+(panel|ports)\s+(on|off)$/,
    /^snmp\s+(on|off|changed|manager\s+\S+|community\s+[!-~]{1,32})$/,
    /^dot1x\s+(on|off|guest\s+\d{1,4}|server\s+\S+(\s+\d{1,5})?|secret\s+[!-~]{1,32})$/,
    /^port\s+\d{1,2}\s+dot1x\s+(off|auto|force-auth|force-unauth|action\s+(drop|guest)|mab\s+(on|off))$/,
    /^ip\s+(\d{1,3}\.){3}\d{1,3}$/,
    /^ip\s+dhcp$/,
    /^gw\s+(\d{1,3}\.){3}\d{1,3}$/,
    /^netmask\s+(\d{1,3}\.){3}\d{1,3}$/,
    /^syslog\s+(on|off)$/,
    /^poe\s+port\s+[1-8]\s+(on|off)$/,
    /^syslog\s+ip\s+(\d{1,3}\.){3}\d{1,3}$/,
    /^syslog\s+port\s+\d{1,5}$/,
    /^session\s+\d{1,5}$/,
    /^dns\s+server\s+(\d{1,3}\.){3}\d{1,3}(\s+(\d{1,3}\.){3}\d{1,3})?$/,
    /^ntp\s+(on|off)$/,
    /^ntp\s+server\s+[A-Za-z0-9.-]{1,47}$/,
    /^ntp\s+interval\s+\d{1,4}$/,
    /^ntp\s+timezone\s+[+-]?\d{1,2}(:\d{2})?$/,
    /^ntp\s+dst\s+(off|eu|us)$/,
    /^passwd\s+\S+$/, /^hostname\s+\S{1,23}$/,
    /^vlan\s+\d+\s+(d|mgmt)$/m,
    /^vlan\s+\d+(\s+(?:[a-zA-Z]\w*|-))?(\s+\d+t?)*$/m,
    /^pvid\s+\d+\s+\d+$/m,
    /^ingress(\s+\d+[tua])+$/, /^ingress\s+[tua]$/,
    /^port\s+\d+\s+(10m|100m|1g|2g5|5g|10g|auto|on|off)(\s+(half|full))?$/,
    /^port\s+\d+\s+name(\s+\S+)?$/,
    /^port\s+\d+\s+lldp\s+(permit|block)+$/,
    /^sfp\s+\d+\s+(auto|100m|1g|2g5|10g)$/,
    /^eee\s+(on|off)(\s+\d+)?(\s+(100m|1g|2g5))?$/,
    /^mirror(\s+\d+)(\s+\d+[tr]?)+$/, /^mirror\s+off$/,
    /^lag\s+[1-4](\s+\d+)+$/, /^lag\s+[1-4]\s+d$/,
    /^lag\s+[1-4]\s+lacp(\s+\d+)+$/,
    /^lag\s+[1-4]\s+lacp\s+off$/,
    /^laghash\s+[1-4](\s+\w+)+$/,
    /^isolate\s+\d+(\s+(off|\d+))+$/,
    /^stp\s+(on|off)$/, /^stp\s+(prio|hello|maxage|fwd|txhold)\s+\d+$/,
    /^stp\s+version\s+(rstp|stp)$/,
    /^stp\s+pathcost\s+(long|short)$/,
    /^stp\s+bpdu\s+(filter|flood)$/,
    /^stp\s+(port\s+\d+|lag\s+[1-4])\s+(on|off)$/,
    /^stp\s+(port\s+\d+|lag\s+[1-4])\s+edge\s+(on|off|auto)$/,
    /^stp\s+(port\s+\d+|lag\s+[1-4])\s+cost\s+\d+$/,
    /^stp\s+(port\s+\d+|lag\s+[1-4])\s+prio\s+\d+$/,
    /^stp\s+(port\s+\d+|lag\s+[1-4])\s+guard\s+(none|bpdu|root)$/,
    /^stp\s+(port\s+\d+|lag\s+[1-4])\s+filter\s+(on|off)$/,
    /^stp\s+(port\s+\d+|lag\s+[1-4])\s+p2p\s+(auto|on|off)$/,
    /^(igmp|mld)\s+(on|off)$/,
    /^igmp\s+router\s+\d{1,4}\s+(delete|[1-9](\s+[1-9])*)$/,
    /^mld\s+router\s+(off|[1-9](\s+[1-9])*)$/,
    /^mtu\s+\d+\s+\d+$/,
    /^l2\s+aging\s+\d+$/,
    /^l2\s+static\s+\d{1,2}\s+(?:delete|\d{1,4}\s+[a-fA-F0-9:-]{17}\s+\d{1,2}(?:\s+(?:name=[a-fA-F0-9]{2,80}|[\d.]+))?)$/,
    /^wol\s+schedule\s+[1-8]\s+(?:delete|(?:off|\d{1,4})\s+[a-f0-9:-]{17}\s+(?:auto|\d{1,4})\s+[a-f0-9]{2,62})$/i,
    /^reboot\s+schedule\s+\d{1,3}\s+\d{1,4}(?:\s+\d{1,2})?$/,
    /^lldp\s+(on|off)$/,
    /^bw\s+(in|out)\s+\d+\s+\S+$/,
    /^storm\s+\d+\s+(bcast|mcast|ucast|umcast)\s+(off|\d+\s+(pps|kbps))$/,
    /^acl\s+\d{1,2}\s+\S.*$/,
    /^acl\s+meter\s+\d{1,2}\s+\d+\s+(kbps|pps)\s+\d+(\s+ifg)?$/,
    /^acl\s+field\s+\d{1,2}\s+(off(\s+\d{1,3})?|(raw|llc|ipv4|arp|ipv6|ip|l4)\s+\d{1,3})$/,
    /^acl\s+default\s+(permit|drop(\s+\d)+)$/,
    /^acl\s+counter\s+\d{1,2}\s+(mode\s+(bytes|packets)|width\s+(32|64))$/,
    /^acl\s+gpio\s+([0-3]\s+(on|off)|polarity\s+(high|low))$/,
    /^dhcp\s+snooping\s+(on|off)$/,
    /^dhcp\s+snooping\s+trust(\s+\d)+$/,
    /^dhcp\s+snooping\s+trust\s+none$/,
    /^dhcpd\s+(on|off|pool\s+\d{1,3}\s+\d{1,3}|settings\s+[0-9a-f]+)$/i,
];

function isConfCmd(line) {
    for (var i = 0; i < CONF_CMDS.length; i++)
        if (CONF_CMDS[i].test(line)) return true;
    return false;
}

function configLog(text) {
    return text.replace(/\0[\s\S]*$/, "").split(/\r?\n/).map(function(line) {
        return line.trim();
    }).filter(isConfCmd).join("\n");
}

function setDirty(d) {
    S.dirty = d;
    $("dirty").classList.toggle("show", d);
    $("saveBtn").classList.toggle("pri", d);
}

function reportCmdError(error) {
    toast(redactSecrets(error.message), "err");
}

function postCmd(cmd, quiet) {
    return api("/cmd", {
        method: "POST",
        body: cmd
    }).then(function(r) {
        if (!r.ok) throw new Error(redactSecrets((r.body || "").split("\n")[0]) || t("t_rejected", {
            c: redactSecrets(cmd)
        }));
        if (configLog(cmd)) setDirty(true);
        if (!quiet) toast(t("t_applied", {
            c: redactSecrets(cmd)
        }), "ok");
        return r;
    }).catch(function(error) {
        if (!quiet) reportCmdError(error);
        throw error;
    });
}

async function postCmds(list, report = reportCmdError) {
    try {
        for (var command of list) await postCmd(command, true);
        toast(t("t_cmds", {
            n: list.length
        }), "ok");
    } catch (error) {
        if (report) report(error);
        throw error;
    }
}

function toast(msg, cls) {
    var el = h("div", {
        class: "toast " + (cls || ""),
        text: msg
    });
    $("toasts").appendChild(el);
    setTimeout(function() {
        el.style.opacity = "0";
        el.style.transition = "opacity .3s";
    }, 3400);
    setTimeout(function() {
        el.remove()
    }, 3800);
}

function modal(title, bodyEl, buttons) {
    closeModal();
    portTip(); // Hide if open
    $("mtitle").textContent = title;
    var b = $("mbody");
    b.innerHTML = "";
    b.appendChild(bodyEl);
    var f = $("mfoot");
    f.innerHTML = "";
    (buttons || []).forEach(function(bt) {
        f.appendChild(bt)
    });
    $("mback").classList.add("show");
}

function closeModal() {
    S.detail = null;
    if (ctrPoll) {
        ctrPoll.stop();
        ctrPoll = null;
    }
    $("mback").classList.remove("show")
}
$("mx").addEventListener("click", closeModal);
$("mback").addEventListener("click", function(e) {
    if (e.target === this) closeModal()
});

function confirmModal(title, detail, onok) {
    var b = h("div");
    if (detail) b.appendChild(h("p", {
        class: "small",
        text: detail
    }));
    modal(title, b, [
        h("button", {
            class: "ctl",
            text: t("c_cancel"),
            onclick: closeModal
        }),
        h("button", {
            class: "ctl pri",
            text: t("c_confirm"),
            onclick: function() {
                closeModal();
                onok()
            }
        }),
    ]);
}

var TABS = [{
        id: "dash",
        icon: "M3 13h4v8H3zM10 8h4v13h-4zM17 3h4v18h-4z"
    },
    {
        id: "stp",
        icon: "M12 3v5M12 8L5 13v8M12 8l7 5v8M2 21h20"
    },
    {
        id: "ports",
        icon: "M2 7h20v10H2zM6 11v2M10 11v2M14 11v2M18 11v2"
    },
    {
        id: "port-control",
        icon: "M4 4h6v6H4zM14 14h6v6h-6zM14 4h6v6h-6zM4 14h6v6H4z"
    },
    {
        id: "vlan",
        icon: "M12 3v6M12 9l-7 5M12 9l7 5M5 14v5M19 14v5M3 21h4M17 21h4"
    },
    {
        id: "l2",
        icon: "M4 5h16M4 12h16M4 19h10"
    },
    {
        id: "dhcp",
        icon: "M4 4h16v7H4zM4 13h16v7H4zM7 7h2m-2 9h2"
    },
    {
        id: "link-control",
        icon: "M7 8a4 4 0 100 8h3M17 8a4 4 0 110 8h-3M9 12h6"
    },
    {
        id: "bw",
        icon: "M4 18a8 8 0 0116 0M12 18l4-6"
    },
    {
        id: "acl",
        icon: "M12 2l8 4v6c0 5-4 8-8 10-4-2-8-5-8-10V6zM9 12l2 2 4-4"
    },
    {
        id: "multicast",
        icon: "M12 3v7m0 0L5 16m7-6 7 6M3 16h4v4H3zM17 16h4v4h-4z"
    },
    {
        id: "tools",
        icon: "M14 3l7 7-3 3-7-7zM3 18l6-6 3 3-6 6H3z"
    },
    {
        id: "system",
        icon: "M12 8a4 4 0 100 8 4 4 0 000-8zM4 12h2M18 12h2M12 4v2M12 18v2M6 6l1.5 1.5M16.5 16.5L18 18M18 6l-1.5 1.5M7.5 16.5L6 18"
    },
];
var curTab = "dash";
var tabHooks = {};

function tabFromHash() {
    var id = location.hash.slice(1);
    return id === "dot1x" || TABS.some(function(tab) { return tab.id === id; }) ? id : "dash";
}

function showTab(id) {
    var old = tabHooks[curTab];
    if (old && old.leave) old.leave();
    curTab = id;
    var access = id === "acl" || id === "dot1x";
    TABS.forEach(function(tb) {
        $("tab-" + tb.id).classList.toggle("act", tb.id === id);
        $("nv-" + tb.id).classList.toggle("act", tb.id === (access ? "acl" : id));
    });
    $("tab-dot1x").classList.toggle("act", id === "dot1x");
    $("access-tabs").hidden = !access;
    document.querySelectorAll("[data-access]").forEach(function(button) {
        var active = button.dataset.access === id;
        button.classList.toggle("pri", active);
        button.setAttribute("aria-pressed", active);
    });
    $("ttitle").textContent = t("nav_" + (access ? "acl" : id));
    document.querySelector("main").scrollTop = 0;
    $("nav").classList.remove("open");
    if (location.hash !== "#" + id) history.replaceState(null, "", "#" + id);
    var hk = tabHooks[id];
    if (hk && hk.enter) hk.enter();
}
TABS.forEach(function(tb) {
    var li = h("li", {
        id: "nv-" + tb.id,
        onclick: function() {
            showTab(tb.id)
        }
    }, [
        h("span", {
            html: '<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke-width="2"><path d="' + tb.icon + '"/></svg>'
        }),
        h("span", {
            text: t("nav_" + tb.id)
        }),
    ]);
    $("navlist").appendChild(li);
});
document.querySelectorAll("[data-access]").forEach(function(button) {
    button.addEventListener("click", function() { showTab(button.dataset.access); });
});

function loadFeature(id, initialize) {
    var loading;
    return {
        enter: function() {
            if (!loading) {
                loading = initialize().then(function() {
                    if (curTab === id) tabHooks[id].enter();
                }).catch(function() {
                    loading = null;
                    if (curTab === id) toast(t("feature_load_error"), "err");
                });
            }
        }
    };
}

tabHooks.acl = loadFeature("acl", async function() {
    var page = await import("/acl.js");
    page.setupAcl();
});
tabHooks.dot1x = loadFeature("dot1x", async function() {
    var page = await import("/dot1x.js");
    tabHooks.dot1x = page.initDot1x();
});

async function updateSfpPage() {
    if (curTab !== "ports") return;
    var panel = $("sfp-panel");
    panel.hidden = !S.ports.some(function(port) { return port.isSFP; });
    if (panel.hidden) return;
    try {
        var page = await import("/sfp.js");
        if (curTab === "ports") await page.refresh();
    } catch (error) {
        if (curTab === "ports") $("sfp-status").textContent = t("feature_load_error");
    }
}

$("burger").addEventListener("click", function() {
    $("nav").classList.toggle("open")
});

$("nav-overlay").addEventListener("click", function() {
    $("nav").classList.remove("open");
    $("burger").focus();
});

var AUTO_REFRESH_MS = 3000,
    IDLE_STOP_MS = 600000,
    lastInput = Date.now(),
    activePollers = new Set();
["mousemove", "mousedown", "keydown", "touchstart", "wheel"].forEach(function(ev) {
    addEventListener(ev, function() {
        lastInput = Date.now()
    }, {
        passive: true
    });
});

function Poller(fn) {
    this.fn = fn;
    this.pending = false;
}
Poller.prototype.start = function() {
    if (activePollers.has(this)) return;
    activePollers.add(this);
    this.tick();
};
Poller.prototype.stop = function() {
    activePollers.delete(this);
};
Poller.prototype.tick = function() {
    if (this.pending || document.hidden || Date.now() - lastInput > IDLE_STOP_MS) return;
    var self = this;
    this.pending = true;
    Promise.resolve().then(function() {
        if (activePollers.has(self)) return self.fn();
    }).catch(function() {}).finally(function() {
        self.pending = false;
    });
};
setInterval(function() {
    activePollers.forEach(function(poller) { poller.tick(); });
}, AUTO_REFRESH_MS);

function byPort(a) {
    return a.sort(function(x, y) {
        return x.port - y.port
    })
}

var statusRequest;
function pollStatus() {
    if (statusRequest) return statusRequest;
    statusRequest = Promise.all([
        getJSON("/ports.json"),
        getJSON("/traffic.json")
    ]).then(function([s,t]) {
        byPort(s);
        var traffic = new Map(t.map(function(port) { return [port.port, port]; }));
        s = s.map(function(port) { return {...port, ...traffic.get(port.port)}; });
        S.ports = s;
        var now = Date.now();
        if (!S.n) {
            S.n = s.length;
            buildStrip();
        }
        if (S.prev) {
            var dt = (now - S.prevT) / 1000;
            var previous = new Map(S.prev.map(function(port) { return [port.port, port]; }));
            if (dt > 0.2) s.forEach(function(p) {
                var q = previous.get(p.port);
                if (q && p.txG != null && p.rxG != null && q.txG != null && q.rxG != null) {
                    var tx = BigInt(p.txG) - BigInt(q.txG);
                    var rx = BigInt(p.rxG) - BigInt(q.rxG);
                    S.rates[p.port - 1] = {
                        tx: tx >= 0 ? Number(tx) / dt : null,
                        rx: rx >= 0 ? Number(rx) / dt : null,
                    };
                } else delete S.rates[p.port - 1];
            });
        }
        S.prev = s;
        S.prevT = now;
        updateStrip();
        var hk = tabHooks[curTab];
        if (hk && hk.status) hk.status();
    }).finally(function() { statusRequest = null; });
    return statusRequest;
}
var statusPoller = new Poller(pollStatus);
statusPoller.start();

function needPorts(fn) {
    if (S.n) return fn();
    pollStatus().then(fn).catch(function() {});
}

function portLabel(p) {
    return p.name ? p.port + " " + p.name : String(p.port)
}

function portTip(i) {
    S.tip = (typeof i === "number" && S.detail == null && S.ports[i]) ? i : null;
    var tip = $("ptip");
    tip.classList.toggle("show", S.tip != null);
    if (S.tip == null) return;
    tip.innerHTML = "";
    tip.appendChild(detailTable(S.ports[S.tip]));
    var r = $("pp" + S.tip).getBoundingClientRect();
    var left = Math.max(8, Math.min(innerWidth - tip.offsetWidth - 8, r.left + (r.width - tip.offsetWidth) / 2));
    tip.style.top = (r.bottom + 8) + "px";
    tip.style.left = left + "px";
    tip.style.setProperty("--ax", (r.left + r.width / 2 - left) + "px");
}
["scroll", "resize"].forEach(function(ev) {
    addEventListener(ev, portTip, {
        passive: true,
        capture: true
    })
});

function animatePortDino(strip) {
    var dino = $("port-dino");
    if (!dino.animate) return;
    var reducedMotion = matchMedia("(prefers-reduced-motion: reduce)");
    var walk, duration, frame;

    function redraw() {
        frame = 0;
        var elapsed = walk ? walk.currentTime % duration : 0;
        if (walk) walk.cancel();
        walk = null;
        var width = strip.clientWidth;
        dino.hidden = reducedMotion.matches || !width;
        if (dino.hidden) return;

        var start = -dino.offsetWidth;
        dino.style.top = strip.clientHeight / 2 + "px";
        duration = (width - start) * 1000 / 64;
        walk = dino.animate([
            {transform: "translate(" + start + "px,-50%)"},
            {transform: "translate(" + width + "px,-50%)"}
        ], {duration: duration, iterations: Infinity});
        walk.currentTime = elapsed % duration;
    }

    function schedule() {
        if (!frame) frame = requestAnimationFrame(redraw);
    }
    new ResizeObserver(schedule).observe(strip);
    reducedMotion.addEventListener("change", schedule);
}

function buildStrip() {
    var st = $("strip");
    st.innerHTML = "";
    S.ports.forEach(function(p, i) {
        st.appendChild(h("div", {
            class: "port" + (p.isSFP ? " sfp" : ""),
            id: "pp" + i,
            onclick: function() {
                portDetail(i)
            },
            onpointerenter: function(e) {
                // Don't momentarily flash the modal when tapping via touchscreen
                if (e.pointerType !== "touch") portTip(i)
            },
            onpointerleave: portTip
        }, [
            h("span", {
                class: "pn",
                text: String(p.port)
            }),
            h("i", {
                class: "jack"
            }),
            h("span", {
                class: "ps",
                id: "ppl" + i,
                text: "..."
            }),
        ]));
    });
    if (S.n) animatePortDino(st);
}

function updateStrip() {
    var behind = false;
    S.ports.forEach(function(p, i) {
        var el = $("pp" + i),
            lb = $("ppl" + i);
        if (!el) return;
        el.classList.toggle("dis", !p.enabled);
        // Each card covers the sprite independently, including during overlap with its neighbor.
        var passable = !p.isSFP || p.enabled;
        el.classList.toggle("dino-cover", passable && behind);
        if (passable) behind = !behind;
        var up = linkUp(p);
        el.classList.toggle("up", !!up);
        if (up) el.style.setProperty("--pc", "var(" + "--s" + p.link.replace(/\-[HF]D$/,"").replace("2.5G","2G5").toLowerCase() + ")");
        lb.textContent = linkText(p, false);
    });
    if (S.tip != null) portTip(S.tip);
    if (S.detail != null) {
        var b = $("mbody");
        b.innerHTML = "";
        b.appendChild(detailTable(S.ports[S.detail]));
    }
}

function pU16(v) {
    return parseInt(v, 16) & 0xffff
}

function pI16(v) {
    var x = parseInt(v, 16),
        n = x & 0x7fff;
    return (x & 0x8000) ? n - 0x8000 : n
}

function calSO(val, cal) {
    if (typeof cal !== "string") return val;
    if (cal.slice(0, 2) === "0x") cal = cal.slice(2);
    if (cal.length !== 8) return val;
    return (pU16(cal.slice(0, 4)) / 256) * val + pI16(cal.slice(4, 8));
}

function calRx(val, cal) {
    if (typeof cal !== "string") return val;
    if (cal.slice(0, 2) === "0x") cal = cal.slice(2);
    if (cal.length !== 40) return val;
    var b = cal.match(/.{2}/g).map(function(x) {
        return parseInt(x, 16)
    });
    var v = new DataView(new Uint8Array(b).buffer);
    return v.getFloat32(0) * Math.pow(val, 4) + v.getFloat32(4) * Math.pow(val, 3) +
        v.getFloat32(8) * Math.pow(val, 2) + v.getFloat32(12) * val + v.getFloat32(16);
}

function dBm(mw) {
    return 10 * Math.log10(Math.max(mw, 1e-4))
}

function hasSfpWord(value) {
    return /^0x[0-9a-f]{4}$/i.test(value);
}

function sfpDiagnosticRows(p) {
    var rows = [];
    var ext = p.sfp_options & 0x40;
    var hasState = ext && /^0x[0-9a-f]{2}$/i.test(p.sfp_state);
    if (p.sfp_ddm_inferred && (!hasState || (Number(p.sfp_state) & 1))) {
        ext = 0;
        hasState = false;
    }
    if (ext) {
        var reported = p.sfp_ddm_inferred ? t("p_reported") : "";
        var tx = calSO(pU16(p.sfp_txpower), p.sfp_txpower_cal) / 10000;
        var rx = calRx(pU16(p.sfp_rxpower), p.sfp_rxpower_cal) / 10000;
        if (hasSfpWord(p.sfp_temp)) rows.push([t("p_temp"), (calSO(pI16(p.sfp_temp), p.sfp_temp_cal) / 256).toFixed(1) + " \u00b0C"]);
        if (hasSfpWord(p.sfp_vcc)) rows.push([t("p_vcc"), (calSO(pU16(p.sfp_vcc), p.sfp_vcc_cal) / 10000).toFixed(2) + " V"]);
        if (hasSfpWord(p.sfp_txbias)) rows.push([t("p_txbias"), (calSO(pU16(p.sfp_txbias), p.sfp_txbias_cal) / 500).toFixed(1) + " mA" + reported]);
        if (hasSfpWord(p.sfp_txpower)) rows.push([t("p_txpower"), tx.toFixed(3) + " mW / " + dBm(tx).toFixed(2) + " dBm" + reported]);
        if (hasSfpWord(p.sfp_rxpower)) rows.push([t("p_rxpower"), rx.toFixed(3) + " mW / " + dBm(rx).toFixed(2) + " dBm" + reported]);
        if (hasState) rows.push([t("p_txfault"), t((Number(p.sfp_state) & 0x4) ? "c_yes" : "c_no")]);
        if (hasState) rows.push([t("p_txdis"), t((Number(p.sfp_state) & 0x80) ? "c_yes" : "c_no")]);
    }
    var losPin = (p.sfp_los != null) ? !!Number(p.sfp_los) : null;
    var losMod = hasState ? !!(Number(p.sfp_state) & 0x2) : null;
    if (losPin != null || losMod != null) {
        var v = (losMod != null && losPin != null && losMod !== losPin) ?
            ("pin=" + losPin + " mod=" + losMod + " !") : t((losMod != null ? losMod : losPin) ? "c_yes" : "c_no");
        rows.push([t("p_rxlos"), v]);
    }
    return rows;
}

function portRows(p) {
    var rows = [
        [t("c_port"), String(p.port)],
        [t("c_type"), p.isSFP ? "SFP" : "RJ45"]
    ];
    if (p.name) rows.push([t("c_name"), p.name]);
    rows.push([t("p_state"), !p.enabled ? t("p_disabled") : linkText(p, true)]);
    [["st_txg", p.txG], ["st_txb", p.txB], ["st_rxg", p.rxG], ["st_rxb", p.rxB]].forEach(function([label, count]) {
        rows.push([t(label), formatPacketCount(count) + " " + t("p_pkts"), BigInt(count).toString()]);
    });
    if (p.isSFP) {
        if (p.sfp_vendor) rows.push([t("p_module"), [p.sfp_vendor, p.sfp_model, p.sfp_serial].filter(Boolean).join(" / ")]);
        rows.push(...sfpDiagnosticRows(p));
    } else if (p.adv) {
        rows.push([t("p_adv"), p.adv.join(", ").replaceAll("-HD"," " + t("c_half")).replaceAll("-FD"," " + t("c_full")) || "-"]);
    }
    return rows;
}

function detailTable(p) {
    var tb = h("table", { class: "t" });
    tb.createTHead().appendChild(h("tr", null, [
        h("th", {scope: "col", text: t("c_field")}),
        h("th", {scope: "col", text: t("st_value")})
    ]));
    var body = tb.createTBody();
    portRows(p).forEach(function([label, text, count]) {
        var value = h("td", {text: text});
        if (count !== undefined) value.title = count;
        body.appendChild(h("tr", null, [h("td", {class: "mut", text: label}), value]));
    });
    return tb;
}

function portDetail(i) {
    if (!S.ports[i]) return;
    modal(t("c_port") + " " + (i + 1), detailTable(S.ports[i]));
    S.detail = i;
}

/* "0x00015180" seconds -> "1 d 00:00:00" in the page language */
function fmtUptime(hex) {
    var s = parseInt(hex, 16);

    function p(n) {
        return String(n).padStart(2, "0");
    }
    var t3 = p(Math.floor(s / 3600) % 24) + ":" + p(Math.floor(s / 60) % 60) + ":" + p(s % 60),
        d = Math.floor(s / 86400);
    return d ? t("i_uptime_d", {
        d: d,
        t: t3
    }) : t3;
}

var infoSampleTime;
function updateClock() {
    var info = S.info,
        localTime = parseInt(info.current_time, 16),
        clock = t("sy_nosync"),
        sync = info.ntp_enabled ? t("sy_waiting") : "-";
    if (Number.isFinite(localTime) && Number.isFinite(info.time_offset)) {
        var elapsed = performance.now() - infoSampleTime,
            stamp = new Date(localTime * 1000 + elapsed),
            age = (parseInt(info.uptime, 16) - parseInt(info.time_last_sync, 16)) >>> 0;
        // The sample already includes the device's effective UTC offset.
        clock = stamp.toISOString().slice(0, 19).replace("T", " ") +
            " UTC" + tzText(info.time_offset) + (info.time_dst ? " DST" : "");
        sync = t(info.time_stratum ? "sy_ago" : "sy_manual_ago", {
            n: Math.floor((age + elapsed / 1000) / 60)
        });
    }
    var dashboard = $("dash-clock");
    if (dashboard) dashboard.textContent = clock;
    $("sy-now").textContent = clock;
    $("sy-sync").textContent = sync;
}

function renderInfo() {
    var m = [
        ["i_host", "hostname"],
        ["i_hw", "hw_ver"],
        ["i_ip", "ip_address"],
        ["i_gw", "ip_gateway"],
        ["i_mask", "ip_netmask"],
        ["i_mac", "mac_address"],
        ["i_fw", "sw_ver"],
        ["i_built", "build_date"],
        ["i_pcb", "pcb_ver"],
        ["i_flash", "flash_size"],
        ["i_temp", "chip_temp"],
        ["i_syslog", "syslog_server"],
        ["i_uptime", "uptime"],
        ["i_current_time", "current_time"]
    ];
    var tb = $("sysinfo");
    tb.innerHTML = "";
    m.forEach(function(r) {
        var v = S.info[r[1]];
        if (r[1] === "uptime" && v) v = fmtUptime(v);
        if (r[1] === "chip_temp" && v) v = String(v).replace(/ C$/, " \u00b0C");
        var value = h("dd", {
            class: "mono",
            text: v == null || v === "" ? "-" : String(v)
        });
        if (r[1] === "current_time") value.id = "dash-clock";
        tb.appendChild(h("div", null, [h("dt", {
            class: "mut",
            text: t(r[0])
        }), value]));
    });
    updateClock();
    var ntpAddress = S.info.ntp_address;
    $("sy-ntpaddr").textContent = ntpAddress && ntpAddress !== "0.0.0.0" ? ntpAddress : "-";
    if (S.info.hostname) {
        $("brandname").textContent = $("brandname").title = document.title = S.info.hostname;
        // Remembered per switch (each has its own origin) for the login page tab
        try {
            localStorage.setItem("rtl_host", S.info.hostname);
        } catch (e) {}
    }
    var version = S.info.sw_ver || "";
    var hash = /-([0-9a-f]{7})$/i.exec(version);
    $("fver").textContent = hash ? version.slice(0, hash.index) : version;
    $("fhash").textContent = hash ? hash[1] : "";
}

var infoRequest;
function pollInfo() {
    if (infoRequest) return infoRequest;
    infoRequest = getJSON("/information.json").then(function(j) {
        S.info = j;
        infoSampleTime = performance.now();
        renderInfo()
    }).finally(function() { infoRequest = null; });
    return infoRequest;
}

var clockPoller = new Poller(pollInfo),
    clockTimer;
function startClock() {
    clockPoller.start();
    clockTimer = setInterval(updateClock, 1000);
}
function stopClock() {
    clockPoller.stop();
    clearInterval(clockTimer);
}

var dashVlans = [];

async function dashLoadVlans() {
    var list = await getJSON("/vlanlist.json");
    var ports = [];
    for (var entry of list.vlan) {
        var vlan = await getJSON("/vlan.json?vid=" + entry.id).catch(function() { return null; });
        if (!vlan) continue;
        vlan.untagged_members.concat(vlan.tagged_members).forEach(function(port) {
            if (!ports[port]) ports[port] = [];
            ports[port].push(entry.id);
        });
    }
    dashVlans = ports;
    if (curTab === "dash") dashStatus();
}

function dashStatus() {
    var tb = $("traffic").tBodies[0];
    if (tb.rows.length !== S.n) {
        tb.innerHTML = "";
        S.ports.forEach(function(p) {
            var tr = tb.insertRow();
            for (var c = 0; c < 9; c++) tr.insertCell().className = c >= 3 ? "num" : "";
            tr.insertCell().appendChild(h("button", {
                class: "ctl",
                text: t("st_details"),
                onclick: function() { showCounters(p.port); }
            }));
        });
    }
    S.ports.forEach(function(p, i) {
        var r = tb.rows[i];
        if (!r) return;
        var rt = S.rates[p.port - 1];
        r.cells[0].textContent = portLabel(p);
        r.cells[1].innerHTML = linkBadge(p);
        r.cells[2].textContent = rangeStr(dashVlans[p.port] || []);
        setPacketCount(r.cells[3], rt && rt.tx != null ? Math.round(rt.tx) : null);
        setPacketCount(r.cells[4], p.txG);
        setPacketCount(r.cells[5], p.txB);
        setPacketCount(r.cells[6], rt && rt.rx != null ? Math.round(rt.rx) : null);
        setPacketCount(r.cells[7], p.rxG);
        setPacketCount(r.cells[8], p.rxB);
    });
}
tabHooks.dash = {
    enter: function() {
        dashStatus();
        startClock();
        Promise.allSettled([pollInfo(), pollStatus()]).then(function() {
            if (curTab === "dash") return dashLoadVlans();
        }).catch(function() {});
    },
    leave: function() {
        stopClock();
        if (ctrPoll) closeModal();
    },
    status: dashStatus,
};

var SPEEDS = [
    ["auto", "c_auto"],
    ["2g5", "2.5G"],
    ["1g", "1G"],
    ["100m full", "100M full"],
    ["100m half", "100M half"],
    ["10m full", "10M full"],
    ["10m half", "10M half"]
];
var COPPER_10G_RATES = [SPEEDS[0], ["10g", "10G"], ["5g", "5G"], ...SPEEDS.slice(1)];
var SFPRATES = [
    ["auto", "c_auto"],
    ["10g", "10G"],
    ["2g5", "2.5G"],
    ["1g", "1G"],
    ["100m", "100M"]
];
var SFP_SPEEDS = ["auto", "100m", "1g", "2g5", null, "10g"];

// Map adv strings to dropdown values for forced speed detection
var SPEED_MAP = {
    "10G": "10g",
    "5G": "5g",
    "2.5G": "2g5",
    "1G": "1g",
    "100M-FD": "100m full",
    "100M-HD": "100m half",
    "10M-FD": "10m full",
    "10M-HD": "10m half"
};

function speedLabel(s) {
    if (s === "c_auto") return t("c_auto");
    return s.replace(" full", " " + t("c_full")).replace(" half", " " + t("c_half"));
}

function buildPorts() {
    var tb = $("ptable").tBodies[0];
    if (tb.rows.length || !S.n) return;
    S.ports.forEach(function(p) {
        var i = p.port - 1;
        var spd = h("select", {
            class: "in",
            id: "pspd" + i,
            onchange: function() { this.dataset.dirty = "1"; }
        });
        var rates = p.isSFP ? SFPRATES : (p.copper10G ? COPPER_10G_RATES : SPEEDS);
        rates.forEach(function(o) {
            spd.appendChild(h("option", {
                value: o[0],
                text: speedLabel(o[1])
            }));
        });
        var tr = tb.insertRow();
        tr.insertCell().textContent = p.port + (p.isSFP ? " (SFP)" : "");
        var sw = h("label", {
            class: "switch"
        }, [h("input", {
            type: "checkbox",
            id: "pen" + i,
            onchange: function() { this.dataset.dirty = "1"; }
        }), h("i")]);
        sw.firstChild.defaultChecked = p.enabled;
        sw.firstChild.checked = p.enabled;
        sw.firstChild.disabled = p.isSFP;
        tr.insertCell().appendChild(sw);
        tr.insertCell().appendChild(h("input", {
            class: "in",
            id: "pname" + i,
            size: "9",
            maxlength: "15",
            value: p.name || "",
            placeholder: "-"
        }));
        tr.insertCell().id = "plink" + i;
        var mc = tr.insertCell();
        mc.id = "pmac" + i;
        mc.className = "mono";
        mc.textContent = "-";
        tr.insertCell().appendChild(spd);
        tr.insertCell().appendChild(h("input", {
            class: "in sm",
            id: "pmtu" + i,
            type: "number",
            min: "64",
            max: "16383",
            value: parseInt(p.mtu, 16),
        }));
        var poeCell = tr.insertCell();
        poeCell.id = "ppoe" + i;
        poeCell.hidden = true;
        tr.insertCell().appendChild(h("button", {
            class: "ctl",
            text: t("c_apply"),
            onclick: function() {
                applyPort(i)
            }
        }));
    });
}

async function loadPoePorts() {
    if (!S.info.poe || curTab !== "ports") return;
    $("pt-poe").hidden = false;
    var states = await getJSON("/poe.json").catch(function() { return []; });
    S.ports.forEach(function(port) {
        var cell = $("ppoe" + (port.port - 1));
        if (!cell) return;
        cell.hidden = false;
        var state = states.find(function(item) { return item.port === port.port; });
        if (!state || typeof state.admin !== "boolean") {
            cell.textContent = "–";
            return;
        }
        var input = h("input", {
            type: "checkbox",
            "aria-label": t("c_port") + " " + port.port + " PoE",
            onchange: async function() {
                this.disabled = true;
                try {
                    await postCmd("poe port " + port.port + (this.checked ? " on" : " off"));
                } catch (error) {
                    this.checked = state.admin;
                } finally {
                    this.disabled = false;
                }
                await loadPoePorts();
            }
        });
        input.checked = state.admin;
        cell.replaceChildren(h("label", {class: "switch"}, [input, h("i")]));
        if (state.on) cell.append(" " + (state.v * state.ma / 1000).toFixed(1) + " W");
    });
}

function portsStatus() {
    buildPorts();
    S.ports.forEach(function(p) {
        var i = p.port - 1,
            el = $("plink" + i);
        var mc = $("pmac" + i);
        if (mc) mc.textContent = p.macs == null ? "–" : parseInt(p.macs, 16) & 0x1fff;
        if (el) el.innerHTML = linkBadge(p);
        var enabled = $("pen" + i);
        if (enabled && !enabled.dataset.dirty) {
            enabled.checked = p.enabled;
        }
        var sel = $("pspd" + i),
            v = p.isSFP ? SFP_SPEEDS[p.sfp_speed] : (p.adv && p.adv.length === 1 ? SPEED_MAP[p.adv[0]] : "auto");
        if (sel && v && !sel.dataset.dirty && document.activeElement !== sel &&
            Array.from(sel.options).some(function(o) { return o.value === v; })) sel.value = v;
    });
    updateSfpPage();
}

function applyPort(i) {
    var p = S.ports.find(function(port) { return port.port === i + 1; }),
        cmds = [];
    if (!p) return;
    var name = $("pname" + i).value.trim();
    var enabled = $("pen" + i);
    var en = enabled.checked;
    var speed = $("pspd" + i);
    var spd = speed.value;
    var changeSpeed = speed.dataset.dirty && (p.isSFP || en);
    var changeEnabled = !p.isSFP && enabled.dataset.dirty && en !== !!p.enabled;
    if (en === !!p.enabled) delete enabled.dataset.dirty;
    var mtuInput = $("pmtu" + i);
    var mtu = mtuInput.valueAsNumber;
    var oldName = p.name || "";
    if (name !== oldName) {
        if (name && !/^\S{1,15}$/.test(name)) {
            toast(t("pt_name_err"), "err");
            return;
        }
        cmds.push("port " + p.port + " name" + (name ? " " + name : ""));
    }
    if (p.isSFP) {
        if (changeSpeed) cmds.push("sfp " + p.port + " " + spd);
    } else if (changeEnabled || changeSpeed) {
        cmds.push("port " + p.port + " " + (en ? spd : "off"));
    }
    if (!mtuInput.checkValidity()) {
        toast(t("pt_mtu_err"), "err");
        return;
    }
    if (Number.isFinite(mtu) && mtu !== parseInt(p.mtu, 16)) cmds.push("mtu " + p.port + " " + mtu);
    if (!cmds.length) return;
    postCmds(cmds).then(function() {
        if (changeSpeed && speed.value === spd) delete speed.dataset.dirty;
        if (changeEnabled && enabled.checked === en) delete enabled.dataset.dirty;
        return pollStatus();
    }).catch(function() {});
}
tabHooks.ports = {
    enter: function() {
        needPorts(function() {
            portsStatus();
            var info = S.info.sw_ver ? Promise.resolve() : pollInfo();
            info.then(loadPoePorts).catch(function() {});
        });
        eeePoller.start();
    },
    leave: function() {
        eeePoller.stop();
    },
    status: portsStatus,
};

var STP_PF = {
    EN: 1,
    ADMEDGE: 2,
    AUTOEDGE: 4,
    BPDUG: 8,
    ROOTG: 16,
    FILTER: 32,
    OPEREDGE: 64,
    TRIP: 128
};
var stpSig = "",
    stpCur = null,
    stpBridgeWriting = false;

function stpSel(id, opts) {
    var s = h("select", {
        class: "in",
        id: id,
        onchange: stpTouch
    });
    opts.forEach(function(o) {
        s.appendChild(h("option", {
            value: o[0],
            text: o[1]
        }))
    });
    return s;
}

function stpTouch() {
    this.closest("tr,.card").dataset.dirty = "1"
}

function fmtBridge(hex) {
    if (!hex || hex.length < 16) return "-";
    return parseInt(hex.slice(0, 4), 16) + " / " + hex.slice(4).replace(/(..)(?=.)/g, "$1:");
}

function stpEnt(pt) {
    pt.lag = pt.p > 100 ? pt.p - 100 : 0
}

function stpKey(pt) {
    return pt.lag ? "L" + pt.lag : String(pt.p)
}

function stpName(pt) {
    return pt.lag ? t("lag_group", {n: pt.lag}) + " (" + rangeStr(pt.mbr) + ")" : String(pt.p)
}

function stpDhms(x) {
    return Math.floor(x / 86400) + "d " + Math.floor(x / 3600) % 24 + "h " + Math.floor(x / 60) % 60 + "m " + x % 60 + "s"
}

function stpPre(k) {
    return k.charAt(0) === "L" ? "stp lag " + k.slice(1) + " " : "stp port " + k + " "
}

function stpBuild(ports) {
    var tb = $("stpcfg").tBodies[0],
        st = $("stpstat").tBodies[0],
        ct = $("stpcnt").tBodies[0];
    tb.innerHTML = "";
    st.innerHTML = "";
    ct.innerHTML = "";
    ports.forEach(function(pt) {
        var p = stpKey(pt);
        var tr = tb.insertRow();
        tr.insertCell().textContent = stpName(pt);
        var sw = h("label", {
            class: "switch"
        }, [h("input", {
            type: "checkbox",
            id: "sten" + p,
            onchange: stpTouch
        }), h("i")]);
        tr.insertCell().appendChild(sw);
        tr.insertCell().appendChild(stpSel("sted" + p, [
            ["auto", t("c_auto")],
            ["on", t("c_on")],
            ["off", t("c_offc")]
        ]));
        tr.insertCell().appendChild(h("input", {
            class: "in",
            id: "stco" + p,
            type: "number",
            min: "0",
            max: "200000000",
            onchange: stpTouch
        }));
        var pr = [];
        for (var v = 0; v <= 240; v += 16) pr.push([String(v), String(v)]);
        tr.insertCell().appendChild(stpSel("stpr" + p, pr));
        tr.insertCell().appendChild(stpSel("stgu" + p, [
            ["none", t("stp_g_none")],
            ["bpdu", t("stp_g_bpdu")],
            ["root", t("stp_g_root")]
        ]));
        tr.insertCell().appendChild(stpSel("stfi" + p, [
            ["off", t("c_offc")],
            ["on", t("c_on")]
        ]));
        tr.insertCell().appendChild(stpSel("stpp" + p, [
            ["auto", t("c_auto")],
            ["on", t("c_on")],
            ["off", t("c_offc")]
        ]));
        tr.insertCell().appendChild(h("button", {
            class: "ctl",
            text: t("c_apply"),
            onclick: function() {
                stpApplyPort(p)
            }
        }));
        var sr = st.insertRow();
        sr.insertCell().textContent = stpName(pt);
        ["ro", "st", "db", "dp", "dc", "oe", "op", "pv"].forEach(function(k) {
            sr.insertCell().id = "st" + k + p
        });
        sr.insertCell().appendChild(h("button", {
            class: "ctl",
            id: "stmc" + p,
            text: t("stp_mcheck"),
            title: t("stp_mcheck_t"),
            onclick: function() {
                postCmd(stpPre(p) + "mcheck").then(stpLoad).catch(function() {})
            }
        }));
        var cr = ct.insertRow();
        cr.insertCell().textContent = stpName(pt);
        ["rx", "tx", "trx", "ttx", "age"].forEach(function(k) {
            var cell = cr.insertCell();
            cell.id = "sc" + k + p;
            cell.className = "num";
        });
    });
}

function stpPortVals(pt) {
    var f = pt.f;
    return {
        en: !!(f & STP_PF.EN),
        edge: (f & STP_PF.ADMEDGE) ? "on" : ((f & STP_PF.AUTOEDGE) ? "auto" : "off"),
        cost: parseInt(pt.pc),
        prio: String(pt.prio),
        guard: (f & STP_PF.BPDUG) ? "bpdu" : ((f & STP_PF.ROOTG) ? "root" : "none"),
        filter: (f & STP_PF.FILTER) ? "on" : "off",
        p2p: ["auto", "on", "off"][pt.p2] || "auto",
    };
}

function stpCnt(c) {
    c.ports.forEach(function(pt) {
        stpEnt(pt);
        var p = stpKey(pt);
        if (!$("scrx" + p)) return;
        var v = [0, 1, 2, 3].map(function(k) {
                return parseInt(pt.c.slice(8 * k, 8 * k + 8), 16)
            }),
            age = parseInt(pt.c.slice(32, 36), 16);
        ["rx", "tx", "trx", "ttx"].forEach(function(k, i) {
            setPacketCount($("sc" + k + p), v[i]);
        });
        $("scage" + p).textContent = !v[0] ? "-" : (age === 0xffff ? ">" : "") + Math.floor(age / c.hz);
    });
}

var stpRequest;
function stpLoad() {
    if (stpRequest) return stpRequest;
    stpRequest = getJSON("/stp.json").then(function(s) {
        s.ports.forEach(stpEnt);
        s.ports.sort(function(a, b) {
            return (a.lag - b.lag) || (a.p - b.p)
        });
        var sig = s.ports.map(function(pt) {
            return stpKey(pt) + (pt.hasOwnProperty("mbr") && pt.mbr.join(",") || "");
        }).join();
        if (sig !== stpSig) {
            stpSig = sig;
            stpBuild(s.ports);
        }
        stpCur = s;
        if (!stpBridgeWriting) {
            $("stpen").checked = s.on;
            stpBridgeLock(false);
        }
        var msg;
        if (!s.on) msg = t("stp_off_msg");
        else {
            var me = (s.prio * 4096).toString(16).padStart(4, "0") + s.myMac,
                tc = parseInt(s.tc),
                rp = "-";
            s.ports.forEach(function(pt) {
                if (pt.role === 1) rp = stpName(pt)
            });
            msg = t("stp_bridge") + " " + fmtBridge(me) + (s.weRoot ?
                    " (" + t("stp_root_self") + ")" :
                    "; " + t("stp_root") + " " + fmtBridge(s.rootPrio + s.rootMac) + " " + t("stp_via") + " " + rp + ", " + t("stp_cost") + " " + parseInt(s.cost)) +
                "; " + t("stp_tc") + ": " + tc + (tc ? " (" + t("stp_lasttc") + " " + stpDhms(parseInt(s.tcs)) + ")" : "") +
                "; " + t("stp_times") + " " + s.rMaxage + " / " + s.rFwd + " s";
        }
        $("stpids").textContent = msg;
        var bc = $("stpbridge");
        if (!stpBridgeWriting && !bc.dataset.dirty) {
            $("stpver").value = s.type;
            $("stppcs").value = s.pcs;
            $("stpbh").value = s.bh;
            $("stpprio").value = String(s.prio);
            $("stphello").value = s.hello;
            $("stpmaxage").value = s.maxage;
            $("stpfwd").value = s.fwd;
            $("stptxhold").value = s.txhold;
        }
        s.ports.forEach(function(pt) {
            var p = stpKey(pt);
            var trip = (pt.f & STP_PF.TRIP) ? " " + badge(t("stp_trip"), "bad", t("stp_trip_t")) : "";
            $("stro" + p).textContent = s.on && pt.role ? t("stp_r" + pt.role) : "-";
            $("stst" + p).innerHTML = s.on ? (pt.lk ? badge(t("stp_s" + pt.st), pt.st === 3 ? "ok" : "") : badge(t("stp_nolink"))) + trip : "-";
            $("stdb" + p).textContent = s.on ? fmtBridge(pt.db) : "-";
            $("stdp" + p).textContent = s.on ? parseInt(pt.dp.slice(0, 2), 16) + "." + parseInt(pt.dp.slice(2), 16) : "-";
            $("stdc" + p).textContent = s.on ? parseInt(pt.dc) : "-";
            $("stoe" + p).textContent = s.on ? t((pt.f & STP_PF.OPEREDGE) ? "c_yes" : "c_no") : "-";
            $("stop" + p).textContent = s.on ? t(pt.p2 === 2 ? "c_no" : "c_yes") : "-";
            $("stpv" + p).textContent = s.on && pt.role ? (s.type == "rstp" && !pt.lg ? "RSTP" : "STP") : "-";
            $("stmc" + p).disabled = !(s.on && pt.role && s.type == "rstp");
            var row = $("sten" + p).closest("tr");
            if (row.dataset.dirty) return;
            var v = stpPortVals(pt);
            $("sten" + p).checked = v.en;
            $("sted" + p).value = v.edge;
            $("stco" + p).value = v.cost;
            $("stpr" + p).value = v.prio;
            $("stgu" + p).value = v.guard;
            $("stfi" + p).value = v.filter;
            $("stpp" + p).value = v.p2p;
        });
        if ($("stpcntd").open) return getJSON("/stpcnt.json").then(stpCnt);
    }).catch(function() {}).finally(function() { stpRequest = null; });
    return stpRequest;
}

function stpApplyPort(p) {
    var cur = null;
    (stpCur ? stpCur.ports : []).forEach(function(pt) {
        if (stpKey(pt) === p) cur = stpPortVals(pt)
    });
    var cost = parseInt($("stco" + p).value, 10);
    if (isNaN(cost) || cost < 0 || cost > 200000000) {
        toast(t("stp_cost_err"), "err");
        return;
    }
    var w = {
        en: $("sten" + p).checked,
        edge: $("sted" + p).value,
        cost: cost,
        prio: $("stpr" + p).value,
        guard: $("stgu" + p).value,
        filter: $("stfi" + p).value,
        p2p: $("stpp" + p).value
    };
    var cmds = [],
        pre = stpPre(p);
    if (!cur || w.edge !== cur.edge) cmds.push(pre + "edge " + w.edge);
    if (!cur || w.cost !== cur.cost) cmds.push(pre + "cost " + w.cost);
    if (!cur || w.prio !== cur.prio) cmds.push(pre + "prio " + w.prio);
    if (!cur || w.guard !== cur.guard) cmds.push(pre + "guard " + w.guard);
    if (!cur || w.filter !== cur.filter) cmds.push(pre + "filter " + w.filter);
    if (!cur || w.p2p !== cur.p2p) cmds.push(pre + "p2p " + w.p2p);
    if (!cur || w.en !== cur.en) cmds.push(pre + (w.en ? "on" : "off"));
    delete $("sten" + p).closest("tr").dataset.dirty;
    if (!cmds.length) return;
    postCmds(cmds).catch(function() {}).then(stpLoad);
}
$("stpbridge").addEventListener("change", function() {
    this.dataset.dirty = "1"
});
function stpBridgeLock(locked) {
    $("stpen").disabled = $("stpbridge").disabled = $("stpbapply").disabled = locked;
}
async function stpWriteBridge(commands, reloadFields) {
    if ($("stpbapply").disabled) return;
    stpBridgeWriting = true;
    stpBridgeLock(true);
    await postCmds(commands).catch(function() {});
    await stpRequest;
    if (reloadFields) delete $("stpbridge").dataset.dirty;
    stpBridgeWriting = false;
    await stpLoad();
}
$("stpbapply").addEventListener("click", function() {
    var s = stpCur,
        cmds = [];
    if (!s || this.disabled) return;
    var invalid = Array.from($("stpbridge").querySelectorAll("input")).some(function(input) {
        return !input.reportValidity();
    });
    if (invalid) return;
    var hello = $("stphello").valueAsNumber,
        maxage = $("stpmaxage").valueAsNumber,
        fwd = $("stpfwd").valueAsNumber,
        txhold = $("stptxhold").valueAsNumber;
    var changingTimers = hello !== s.hello || maxage !== s.maxage || fwd !== s.fwd;
    if (changingTimers && (maxage < 2 * (hello + 1) || maxage > 2 * (fwd - 1))) {
        toast(t("stp_times_err"), "err");
        return;
    }
    var ver = $("stpver").value,
        prio = $("stpprio").value;
    if (ver !== s.type) cmds.push("stp version " + ver);
    if (prio !== String(s.prio)) cmds.push("stp prio " + prio);
    if ($("stppcs").value !== s.pcs) cmds.push("stp pathcost " + $("stppcs").value);
    if ($("stpbh").value !== s.bh) cmds.push("stp bpdu " + $("stpbh").value);
    // Firmware validates each timer write against the values already applied.
    if (hello < s.hello) cmds.push("stp hello " + hello);
    if (fwd > s.fwd) cmds.push("stp fwd " + fwd);
    if (maxage !== s.maxage) cmds.push("stp maxage " + maxage);
    if (hello > s.hello) cmds.push("stp hello " + hello);
    if (fwd < s.fwd) cmds.push("stp fwd " + fwd);
    if (txhold !== s.txhold) cmds.push("stp txhold " + txhold);
    if (cmds.length) stpWriteBridge(cmds, true);
    else delete $("stpbridge").dataset.dirty;
});
$("stpen").addEventListener("change", function() {
    var el = this,
        want = el.checked;
    el.checked = !want;
    confirmModal(t(want ? "stp_en_q" : "stp_dis_q"), t(want ? "stp_en_d" : "stp_dis_d"),
        function() {
            stpWriteBridge(["stp " + (want ? "on" : "off")], false);
        });
});
(function() {
    var sel = $("stpprio");
    for (var i = 0; i < 16; i++) sel.appendChild(h("option", {
        value: String(i),
        text: i + " (" + (i * 4096) + ")"
    }));
})();
$("stpcntd").addEventListener("toggle", function() {
    if (this.open) stpLoad()
});
var stpPoller = new Poller(stpLoad);
tabHooks.stp = {
    enter: function() {
        stpPoller.start()
    },
    leave: function() {
        stpPoller.stop()
    }
};

var MIB = [
    "Interface in Octets", 8, "", 0, "Interface out Octets", 8, "", 0,
    "Interface in Unicast Pkts", 8, "", 0, "Interface in Multicast Pkts", 8, "", 0,
    "Interface in Broadcast Pkts", 8, "", 0, "Interface out Unicast Pkts", 8, "", 0,
    "Interface out Multicast Pkts", 8, "", 0, "Interface out Broadcast Pkts", 8, "", 0,
    "Interface out discards", 4, "802.1d Tp Port in discards", 4,
    "802.3 Single collision frames", 4, "802.3 Multi collision frames", 4,
    "802.3 Deferred transmissions", 4, "802.3 Late collisions", 4,
    "802.3 Excessive collisions", 4, "802.3 Symbol errors", 4,
    "802.3 Control in unknown opcodes", 4, "802.3 In Pause frames", 4,
    "802.3 Out Pause frames", 4, "Ether drop events", 4,
    "TX Ether Broadcast Pkts", 4, "TX Ether Multicast Pkts", 4,
    "TX Ether CRC Align errors", 4, "RX Ether CRC Align errors", 4,
    "TX Ether Undersized Pkts", 4, "RX Ether Undersized Pkts", 4,
    "TX Ether Oversized Pkts", 4, "RX Ether Oversized Pkts", 4,
    "TX Ether Fragments", 4, "RX Ether fragments", 4,
    "TX Ether Jabbers", 4, "RX Ether Jabbers", 4,
    "TX Ether Collisions", 4, "TX Ether Pkts 64 Octets", 4, "RX Ether Pkts 64 Octets", 4,
    "TX Ether 65-127 Octets", 4, "RX Ether 65-127 Octets", 4,
    "TX Ether Pkts 128-255 Octets", 4, "RX Ether Pkts 128-255 Octets", 4,
    "TX Ether Pkts 256-511 Octets", 4, "RX Ether Pkts 256-511 Octets", 4,
    "TX Ether Pkts 512-1023 Octets", 4, "RX Ether Pkts 512-1023 Octets", 4,
    "TX Ether Pkts 1024-1518 Octets", 4, "RX Ether Pkts 1024-1518 Octets", 4,
    "", 4, "RX Ether Undersized Drop Pkts", 4,
    "TX Ether Pkts >1518 Octets", 4, "RX Ether Pkts >1518 Octets", 4,
    "TX Ether Pkts too large", 4, "RX Ether Pkts too large", 4,
    "TX Ether Flexible Octets Set 1", 4, "RX Ether Flexible Octets Set 1", 4,
    "TX Ether Flexible Octets CRC Set 1", 4, "RX Ether Flexible Octets CRC Set 1", 4,
    "TX Ether Flexible Octets Set 0", 4, "RX Ether Flexible Octets Set 0", 4,
    "TX Ether Flexible Octets CRC Set 0", 4, "RX Ether Flexible Octets CRC Set 0", 4,
    "Length Field Errors", 4, "False Carriers", 4, "Undersized Octets", 4, "Framing Errors", 4,
    "", 4, "RX MAC Discards", 4, "RX MAC IPG Short Drop", 4, "", 4,
    "802.1d TP Learned Entry Discards", 4,
    "Egress Queue 7 Dropped Pkts", 4, "Egress Queue 6 Dropped Pkts", 4,
    "Egress Queue 5 Dropped Pkts", 4, "Egress Queue 4 Dropped Pkts", 4,
    "Egress Queue 3 Dropped Pkts", 4, "Egress Queue 2 Dropped Pkts", 4,
    "Egress Queue 1 Dropped Pkts", 4, "Egress Queue 0 Dropped Pkts", 4,
    "Egress Queue 7 Out Pkts", 4, "Egress Queue 6 Out Pkts", 4,
    "Egress Queue 5 Out Pkts", 4, "Egress Queue 4 Out Pkts", 4,
    "Egress Queue 3 Out Pkts", 4, "Egress Queue 2 Out Pkts", 4,
    "Egress Queue 1 Out Pkts", 4, "Egress Queue 0 Out Pkts", 4,
    "TX Good Counter", 8, "", 0, "RX Good Counter", 8, "", 0,
    "RX Error Counter", 4, "TX Error Counter", 4,
    "TX Good Counter PHY", 8, "", 0, "RX Good Counter PHY", 8, "", 0,
    "RX Error Counter PHY", 4, "TX Error Counter PHY", 4,
];
var MIB_OCTETS = new Set(["Interface in Octets", "Interface out Octets", "Undersized Octets"]);
/* counters.json returns 64-bit hex words; two 32-bit counters share one word */
function decodeCounters(s) {
    var out = [];
    for (var i = 0; i < MIB.length; i += 4) {
        if (MIB[i] === "" && MIB[i + 1] === 8) continue;
        var w = BigInt(s[i / 4] || "0x0");
        if (MIB[i + 1] === 8) out.push([MIB[i], w]);
        else {
            if (MIB[i] !== "") out.push([MIB[i], w >> 32n]);
            if (MIB[i + 2] !== "") out.push([MIB[i + 2], w & 4294967295n]);
        }
    }
    return out;
}
var ctrPoll = null;

function showCounters(port) {
    var body = h("div", {class: "stack"});
    var bar = h("div", {class: "actions"});
    var nz = h("input", {
        type: "checkbox",
        checked: ""
    });
    var auto = h("input", {
        type: "checkbox"
    });
    bar.appendChild(h("label", null, [nz, document.createTextNode(" " + t("st_nonzero"))]));
    bar.appendChild(h("label", null, [auto, document.createTextNode(" " + t("st_autoref"))]));
    var wrap = h("div", {
        class: "scrollx"
    });
    body.appendChild(bar);
    body.appendChild(wrap);

    var request;
    function load() {
        if (request) return request;
        request = getJSON("/counters.json?port=" + port).then(function(s) {
            var rows = decodeCounters(s);
            var tb = h("table", {
                class: "t"
            });
            tb.createTHead().appendChild(h("tr", null, [h("th", {
                scope: "col",
                text: t("st_counter")
            }), h("th", {
                scope: "col",
                text: t("st_value")
            })]));
            var rowsBody = tb.createTBody();
            rows.forEach(function(r) {
                if (nz.checked && r[1] === 0n) return;
                var octets = MIB_OCTETS.has(r[0]);
                rowsBody.appendChild(h("tr", null, [h("td", {
                    text: r[0]
                }), h("td", {
                    class: "mono",
                    text: octets ? r[1].toString() : formatPacketCount(r[1]),
                    title: r[1].toString()
                })]));
            });
            wrap.innerHTML = "";
            wrap.appendChild(tb);
        }).catch(function() {
            wrap.textContent = t("st_fail");
        }).finally(function() { request = null; });
        return request;
    }
    nz.addEventListener("change", load);
    var poller = new Poller(load);
    auto.addEventListener("change", function() {
        if (auto.checked) poller.start();
        else poller.stop();
    });
    load();
    modal(t("c_port") + " " + port + ": " + t("st_counters"), body,
        [h("button", {
                class: "ctl",
                text: t("c_refresh"),
                onclick: function() {
                    load()
                }
            }),
            h("button", {
                class: "ctl pri",
                text: t("c_close"),
                onclick: closeModal
            })
        ]);
    ctrPoll = poller;
}

function rangeStr(list) {
    if (!list.length) return "-";
    var parts = [],
        s = list[0],
        e = list[0];
    for (var i = 1; i <= list.length; i++) {
        if (list[i] === e + 1) {
            e = list[i];
            continue
        }
        parts.push(s === e ? String(s) : s + "-" + e);
        s = e = list[i];
    }
    return parts.join(", ");
}

var vlanRun = null, vlanNext = null;

function vlanRefresh() {
    if (!vlanRun)
        return vlanRun = vlanFill().finally(function() {
            vlanRun = null;
        });
    if (!vlanNext)
        vlanNext = vlanRun.catch(function() {}).then(function() {
            vlanNext = null;
            return vlanRefresh();
        });
    return vlanNext;
}

function vlanFill() {
    var tb = $("vtable").tBodies[0];
    tb.style = "cursor:pointer;"
    return getJSON("/vlanlist.json").then(function(d) {
        var vl = d.vlan || [];
        $("vmgmtcur").dataset.id = d.mgmt;
        $("vempty").hidden = !!vl.length;
        tb.innerHTML = "";
        var p = Promise.resolve();
        vl.forEach(function(v) {
            p = p.then(function() {
                return getJSON("/vlan.json?vid=" + v.id).catch(function() {
                    return null
                })
            }).then(function(d) {
                var tr = tb.insertRow();
                tr.onclick = function(e) {
                    e.preventDefault();
                    vlanLoad(v.id);
                };
                var l = h("a", {
                    href: "#vlan",
                    text: String(v.id) + ($("vmgmtcur").dataset.id == v.id ? " (" + t("v_mgmt") + ")" : ""),
                    "data-id": v.id,
                    "data-name": v.name
                });
                tr.insertCell().appendChild(l);
                tr.insertCell().textContent = v.name || "";
                if (!d) {
                    for (var c = 0; c < 4; c++) tr.insertCell().textContent = "?";
                } else {
                    tr.insertCell().textContent = rangeStr(d.tagged_members.concat(d.untagged_members).sort());
                    tr.insertCell().textContent = rangeStr(d.tagged_members);
                    tr.insertCell().textContent = rangeStr(d.untagged_members);
                    tr.insertCell().textContent = rangeStr(d.pvid);
                    l.dataset.t = d.tagged_members;
                    l.dataset.u = d.untagged_members;
                }
                var act = tr.insertCell();
                act.onclick = function(e) {
                    e.stopPropagation()
                };
                var actions = h("span", { class: "actions" });
                act.appendChild(actions);
                actions.appendChild(h("button", {
                    class: "ctl",
                    text: t("v_rename"),
                    title: t("v_rename_t"),
                    onclick: function() {
                        var body = h("div");
                        body.appendChild(h("p", null, [
                            h("label", {
                                class: "row"
                            }, [
                                h("span", {
                                    class: "lb",
                                    "data-i18n": "c_name"
                                }, [document.createTextNode(t("c_name"))]),
                                h("input", {
                                    id: "nvlrename",
                                    class: "in",
                                    size: "12",
                                    maxlength: "15",
                                    "data-i18n-p": "v_optional",
                                    value: (v.name || "")
                                })
                            ])
                        ]));
                        modal(t("v_rename_title", { n: v.id }), body, [h("button", {
                            class: "ctl pri",
                            text: t("v_rename_t"),
                            onclick: function() {
                                var button = this;
                                var name = $("nvlrename").value;
                                if (!validVlanName(name)) return;
                                button.disabled = true;
                                getJSON("/vlan.json?vid=" + v.id).catch(function() {
                                    throw new Error(t("v_members_unavailable"));
                                }).then(function(members) {
                                    return postCmd(vlan2str(v.id, name || "-", members.tagged_members, members.untagged_members), true);
                                }).then(function() {
                                    closeModal();
                                    return vlanRefresh();
                                }).catch(function(error) {
                                    toast(error.message, "err");
                                }).finally(function() {
                                    button.disabled = false;
                                });
                            }
                        })]);
                    },
                }));
                if (v.id == $("vmgmtcur").dataset.id) {
                    actions.appendChild(h("span", {
                        title: t("v_mgmt_tt"),
                        class: "row-info"
                    }, [document.createTextNode("\u{1F6C8}")]));
                } else {
                    actions.appendChild(h("button", {
                        class: "ctl icon",
                        text: "\u2715",
                        title: t("v_del_t"),
                        "aria-label": t("v_del_t"),
                        onclick: function() {
                            confirmModal(t("v_del_q", {
                                n: v.id
                            }), t("v_del_d"), function() {
                                postCmd("vlan " + v.id + " d").then(vlanRefresh).catch(function() {});
                            });
                        }
                    }));
                }
            }).catch(function() {});
        });
        return p;
    });
}

function buildVlanEdit() {
    var table = $("vedit"), tb = table.tBodies[0];
    if (tb.rows.length || !S.n) return;
    table.style.setProperty("--vlan-columns", S.n + 1);
    var hd = table.createTHead().insertRow();
    hd.appendChild(h("th", {scope: "col", text: t("c_field")}));
    var rN = tb.insertRow();
    rN.insertCell().textContent = t("c_name");
    var rM = tb.insertRow();
    rM.insertCell().textContent = t("v_member");
    var rP = tb.insertRow();
    rP.insertCell().textContent = t("v_pvid");
    for (var p = 1; p <= S.n; p++)(function(p) {
        hd.appendChild(h("th", {scope: "col", text: p}));
        var seg = h("span", {
            class: "seg",
            id: "vm" + p
        });
        ["-", "U", "T"].forEach(function(s, ix) {
            seg.appendChild(h("button", {
                text: s,
                "data-v": ix,
                onclick: function() {
                    seg.querySelectorAll("button").forEach(function(b) {
                        b.classList.remove("on")
                    });
                    this.classList.add("on");
                }
            }));
        });
        seg.children[0].classList.add("on");
        rN.insertCell().appendChild(document.createTextNode((S.ports.filter(x => x.port == p)[0]).name));
        rM.insertCell().appendChild(seg);
        rP.insertCell().appendChild(h("span", {
            id: "vp" + p
        }));
    })(p);
}

function segVal(p) {
    return Number($("vm" + p).querySelector("button.on").getAttribute("data-v"));
}

function segSet(p, v) {
    $("vm" + p).querySelectorAll("button").forEach(function(b, i) {
        b.classList.toggle("on", i === v)
    });
}

function vlanLoad(vid) {
    if (!vid || vid < 1 || vid > 4094) {
        toast(t("v_vid_err"), "err");
        return;
    }
    getJSON("/vlan.json?vid=" + vid).then(function(d) {
        $("vtitle").innerText = "VLAN " + vid + (d.name ? " (" + (d.name) + ")" : "");
        $("vtitle").dataset.id = vid;
        $("vtitle").dataset.name = d.name;
        for (var p = 1; p <= S.n; p++) {
            var setVal = 0;
            if(d.untagged_members.includes(p)){setVal = 1;}
            if(d.tagged_members.includes(p)){setVal = 2;}
            segSet(p, setVal);
            $("vp" + p).innerText = t(d.pvid.includes(p) ? "v_pvid_yes" : "v_pvid_no");
        }
        $("vmgmtpromote").checked = ($("vmgmtcur").dataset.id == vid);
        toast(t("v_loaded", {
            n: vid
        }), "ok");
        for (const vlanRow of $("vtable").tBodies[0].rows) {
            vlanRow.className = vlanRow.firstChild.firstChild.dataset.id == vid ? "sel" : "";
        }
    }).catch(function() {
        toast(t("v_notfound", {
            n: vid
        }), "err")
    });
}

function vlan2str(i, n, t, u) {
    return ("vlan " + i + (n ? " " + n : "") + " " + t.map((x) => x + "t").concat(u).join(" ")).trim();
}

function pvidcmd(i, p) {
    return "pvid " + p + " " + i;
}

function mySplit(a) {
    if (a.trim() == "") return [];
    return a.trim().split(",");
}

function vlanApply() {
    var vid = $("vtitle").dataset.id;
    var vname = $("vtitle").dataset.name;
    if (!vid || vid < 1 || vid > 4094) {
        toast(t("v_vid_err"), "err");
        return;
    }
    var cmds = [],
        tagged = [],
        untagged = [];
    for (var p = 1; p <= S.n; p++) {
        var mode = segVal(p);
        if (mode === 1) untagged.push(p);
        if (mode === 2) tagged.push(p);
    }
    if (!tagged.length && !untagged.length) {
        toast(t("v_nomember"), "err");
        return;
    }
    var taggedPorts = new Set(tagged);
    var untaggedPorts = new Set(untagged);
    for (const vlanRow of $("vtable").tBodies[0].rows) {
        var rowData = vlanRow.firstChild.firstChild.dataset;
        if (rowData.id == vid) continue;
        if (rowData.u === undefined || rowData.t === undefined) {
            toast(t("v_members_unavailable"), "err");
            return;
        }
        var previous = mySplit(rowData.u).map(Number);
        var remaining = previous.filter(function(port) { return !untagged.includes(port); });
        var rowTagged = mySplit(rowData.t).map(Number);
        remaining.forEach(function(port) { untaggedPorts.add(port); });
        rowTagged.forEach(function(port) { taggedPorts.add(port); });
        if (remaining.length !== previous.length)
            cmds.push(vlan2str(rowData.id, rowData.name, rowTagged, remaining));
    }
    cmds.push(vlan2str(vid, vname, tagged, untagged));
    for (const port of taggedPorts)
        if (!untaggedPorts.has(port)) cmds.push(pvidcmd(0, port));
    for (const port of untagged) cmds.push(pvidcmd(vid, port));
    if ($("vmgmtpromote").checked) {
        /*must be the last command*/
        cmds.push("vlan " + vid + " mgmt");
    }
    postCmd(cmds.join("\n"), true).then(function() {
        toast(t("t_cmds", {
            n: cmds.length
        }), "ok")
    }).then(vlanRefresh).catch(reportCmdError).then(function() {
        vlanLoad(vid)
    });
}
$("vapply").addEventListener("click", vlanApply);
$("vlan_add").addEventListener("click", function() {
    var body = h("div", {class: "stack"});
    body.appendChild(h("label", {class: "row"}, [
        h("span", {class: "lb", text: t("v_vid")}),
        h("input", {id: "nvlid", class: "in sm", type: "number", min: "1", max: "4094"})
    ]));
    body.appendChild(h("label", {class: "row"}, [
        h("span", {class: "lb", text: t("c_name")}),
        h("input", {id: "nvlname", class: "in", size: "12", maxlength: "15", placeholder: t("v_optional")})
    ]));
    modal(t("v_add_title"), body, [h("button", {
        class: "ctl pri",
        text: t("v_add"),
        onclick: addVlan
    })]);
});

function validVlanName(n) {
    if (n && (!/^[a-zA-Z]\w*$/.test(n) || n == "d" || n == "mgmt")) {
        toast(t("v_name_err"), "err");
        return false;
    }
    return true;
}

function addVlan() {
    var vid = parseInt($("nvlid").value, 10);
    if (!(vid >= 1 && vid <= 4094)) {
        toast(t("v_vid_err"), "err");
        return;
    }
    for (const r of $("vtable").tBodies[0].rows) {
        if (r.firstChild.firstChild.dataset.id == vid) {
            toast(t("v_vid_dup"), "err");
            return;
        }
    }
    var name = $("nvlname").value;
    if (!validVlanName(name)) return false;
    var cmd = "vlan " + vid + (name ? " " + name : "");
    postCmd(cmd).then(function() {
        closeModal();
        vlanRefresh().then(function() {
            vlanLoad(vid)
        });
    }).catch(function() {});
}
tabHooks.vlan = {
    enter: function() {
        needPorts(function() {
            buildVlanEdit();
            vlanRefresh().catch(function() {}).then(function() {
                VlanInit();
            })
        })
    },
};

function VlanInit() {
    vlanLoad($("vtable").tBodies[0].firstChild.firstChild.firstChild.dataset.id)
};
var l2Rows = [],
    l2SortCol = "pport",
    l2SortDir = -1,
    l2Gen = 0;

function l2Load() {
    var seen = {},
        all = [],
        idx = 0,
        guard = 0,
        gen = ++l2Gen;

    function step() {
        return getJSON("/l2.json?idx=" + idx).then(function(s) {
            if (gen !== l2Gen) throw new Error("stale");
            if (!s.length) return all;
            var wrapped = false;
            s.forEach(function(e) {
                e.idx = parseInt(e.idx, 16);
                if (seen[e.idx]) {
                    wrapped = true;
                    return;
                }
                seen[e.idx] = 1;
                e.vlan = parseInt(e.vlan, 16);
                e.stat = e.type === "s";
                e.pport = e.port === 0 ? "CPU" : e.port;
                e.where = e.lag ? t("lag_group", {n: e.lag}) : String(e.pport);
                all.push(e);
            });
            if (wrapped || ++guard > 140) return all;
            idx = s[s.length - 1].idx + 1;
            return step();
        });
    }
    return step();
}

function l2Key(e) {
    if (l2SortCol === "ip") {
        // Keep rows without an IPv4 address last in either direction.
        if (!e.ip) return Infinity * l2SortDir;
        return e.ip.split(".").reduce(function(value, octet) {
            return value * 256 + Number(octet);
        }, 0);
    }
    if (l2SortCol === "pport") {
        if (e.pport === "CPU") return 1e6;
        return e.lag ? 1000 + e.lag : Number(e.pport);
    }
    if (l2SortCol === "vlan") return e.vlan;
    if (l2SortCol === "stat") return e.stat ? 1 : 0;
    return e.mac;
}

function l2Fetch() {
    $("l2count").textContent = t("l2_loading");
    var loading = l2Load(),
        gen = l2Gen;
    return loading.then(function(all) {
        return getJSON("/dhcp_bindings.json").catch(function() {
            return [];
        }).then(function(bindings) {
            if (gen !== l2Gen) return;
            var byClient = {};
            bindings.forEach(function(binding) {
                byClient[binding.vlan + "/" + binding.mac.toLowerCase()] = binding;
            });
            all.forEach(function(e) {
                if (e.pport === "CPU") return;
                var binding = byClient[e.vlan + "/" + e.mac.toLowerCase()];
                if (binding) {
                    e.ip = binding.ip;
                    e.hostname = binding.hostname;
                }
            });
            l2Rows = all;
            l2Render();
        });
    }).catch(function(e) {
        if (gen === l2Gen && e.message !== "stale") $("l2count").textContent = t("l2_failed")
    });
}

var l2StaticRows = $("l2-static-table").tBodies[0];
var l2StaticEntries = {};
var l2StaticLimit = 16;
var l2StaticLoaded = false;
var l2StaticBusy = false;

function l2StaticFreeSlot() {
    var used = new Set(Array.from(l2StaticRows.rows, function(row) { return +row.dataset.slot; }));
    for (var slot = 1; slot <= l2StaticLimit; slot++)
        if (!used.has(slot)) return slot;
    return 0;
}

function l2StaticSyncButtons() {
    $("l2-static-add").disabled = !l2StaticLoaded || l2StaticBusy || !l2StaticFreeSlot();
}

function l2StaticCommand(command, update) {
    if (l2StaticBusy) return;
    l2StaticBusy = true;
    l2StaticSyncButtons();
    return postCmd(command).then(function() {
        update();
        if (curTab === "l2") l2Fetch();
    }).catch(function() {}).finally(function() {
        l2StaticBusy = false;
        l2StaticSyncButtons();
    });
}

function l2StaticSave(slot, entry, update) {
    var command = "l2 static " + slot + " " + entry.vlan + " " + entry.mac + " " + entry.port;
    var bytes = new TextEncoder().encode(entry.hostname);
    if (bytes.length) {
        var hex = Array.from(bytes, function(byte) { return byte.toString(16).padStart(2, "0"); }).join("");
        command += " name=" + hex;
    }
    return l2StaticCommand(command, function() {
        l2StaticEntries[slot] = entry;
        update();
    });
}

function l2StaticAddRow(slot, entry) {
    var row = l2StaticRows.insertRow();
    row.dataset.slot = slot;
    var mac = h("input", {class: "in mono", maxlength: "17", spellcheck: "false", "aria-label": "MAC"});
    var hostname = h("input", {class: "in", maxlength: "40", spellcheck: "false", "aria-label": t("l2_static_name")});
    var vlan = h("input", {class: "in sm", type: "number", min: "1", max: "4094", "aria-label": "VLAN"});
    var port = h("select", {class: "in", "aria-label": t("c_port")});
    S.ports.forEach(function(p) {
        port.appendChild(h("option", {value: String(p.port), text: portLabel(p)}));
    });
    [mac, hostname, vlan, port].forEach(function(input) { row.insertCell().appendChild(input); });
    if (entry) {
        mac.value = entry.mac;
        hostname.value = entry.hostname;
        vlan.value = entry.vlan;
        port.value = entry.port;
    } else {
        vlan.value = 1;
    }
    mac.readOnly = vlan.readOnly = Boolean(entry);
    var apply = h("button", {class: "ctl", text: t("c_apply"), onclick: function() {
        var address = mac.value.trim().toLowerCase().replace(/-/g, ":");
        var note = hostname.value.trim();
        if (!/^(?:[0-9a-f]{2}:){5}[0-9a-f]{2}$/.test(address) ||
            (parseInt(address.slice(0, 2), 16) & 1) || address === "00:00:00:00:00:00" ||
            !vlan.value || !vlan.reportValidity() || !port.value) {
            toast(t("l2_static_invalid"), "err");
            return;
        }
        if (new TextEncoder().encode(note).length > 40) {
            toast(t("l2_static_name_limit"), "err");
            return;
        }
        l2StaticSave(slot, {mac: address, vlan: +vlan.value, port: +port.value, hostname: note}, function() {
            mac.value = address;
            mac.readOnly = vlan.readOnly = true;
        });
    }});
    var remove = h("button", {class: "ctl", text: t("c_delete"), onclick: function() {
        if (l2StaticBusy) return;
        if (!l2StaticEntries[slot]) {
            row.remove();
            l2StaticSyncButtons();
            return;
        }
        l2StaticCommand("l2 static " + slot + " delete", function() {
            delete l2StaticEntries[slot];
            row.remove();
        });
    }});
    row.insertCell().appendChild(h("span", {class: "actions"}, [apply, remove]));
    l2StaticSyncButtons();
    if (!entry) mac.focus();
}

function l2StaticLoad() {
    if (l2StaticBusy || l2StaticLoaded) return;
    l2StaticBusy = true;
    return postCmd("l2 static", true).then(function(response) {
        if (!/^Static MAC entries$/m.test(response.body)) throw new Error(t("l2_failed"));
        response.body.split("\n").forEach(function(line) {
            var m = line.match(/^l2 static (\d+) (\d+) ([\da-f:]+) (\d+)(?: name=([\da-f]+))?$/i);
            if (!m) return;
            var bytes = m[5] ? Uint8Array.from(m[5].match(/../g), function(byte) { return parseInt(byte, 16); }) : new Uint8Array(0);
            var entry = {vlan: +m[2], mac: m[3].toLowerCase(), port: +m[4], hostname: new TextDecoder().decode(bytes)};
            l2StaticEntries[+m[1]] = entry;
            l2StaticAddRow(+m[1], entry);
        });
        l2StaticLoaded = true;
        $("l2-static-status").hidden = true;
        l2Render();
    }).catch(function(error) {
        var status = $("l2-static-status");
        status.textContent = error.message;
        status.hidden = false;
    }).finally(function() {
        l2StaticBusy = false;
        l2StaticSyncButtons();
    });
}

$("l2-static-add").addEventListener("click", function() {
    var slot = l2StaticFreeSlot();
    if (slot && !l2StaticBusy) l2StaticAddRow(slot);
});

function l2Promote(entry) {
    var slot = l2StaticFreeSlot();
    if (!slot) {
        toast(t("l2_static_full"), "err");
        return;
    }
    var saved = {mac: entry.mac.toLowerCase(), vlan: entry.vlan, port: entry.pport, hostname: (entry.hostname || "").slice(0, 40)};
    l2StaticSave(slot, saved, function() { l2StaticAddRow(slot, saved); });
}

function l2Render() {
    var f = $("l2filter").value.toLowerCase();
    var tb = $("l2table").tBodies[0];
    tb.innerHTML = "";
    var configured = new Set(Object.values(l2StaticEntries).map(function(entry) {
        return entry.vlan + "/" + entry.mac;
    }));
    var rows = l2Rows.filter(function(entry) {
        return !entry.stat || !configured.has(entry.vlan + "/" + entry.mac.toLowerCase());
    }).sort(function(a, b) {
        var x = l2Key(a),
            y = l2Key(b);
        return ((x > y) - (x < y)) * l2SortDir || ((a.mac > b.mac) - (a.mac < b.mac));
    });
    $("l2table").querySelectorAll("th[data-sort]").forEach(function(th) {
        var active = th.dataset.sort === l2SortCol;
        var ascending = l2SortDir > 0;
        th.querySelector(".arrow").textContent = active ? (ascending ? " \u25b2" : " \u25bc") : "";
        if (active) th.setAttribute("aria-sort", ascending ? "ascending" : "descending");
        else th.removeAttribute("aria-sort");
    });
    var shown = 0;
    rows.forEach(function(e) {
        var ty = t(e.stat ? "l2_static" : "l2_learned");
        var hay = (e.mac + " " + (e.ip || "") + " " + (e.hostname || "") + " " + e.vlan + " " + e.where + " " + ty).toLowerCase();
        if (f && hay.indexOf(f) < 0) return;
        shown++;
        var tr = tb.insertRow();
        tr.insertCell().textContent = e.where;
        tr.insertCell().className = "mono";
        tr.cells[1].textContent = e.mac;
        var ip = tr.insertCell();
        ip.className = "mono";
        ip.textContent = e.ip || "-";
        tr.insertCell().textContent = e.hostname || "-";
        tr.insertCell().textContent = e.vlan;
        tr.insertCell().textContent = ty;
        var dc = tr.insertCell();
        if (e.stat || typeof e.pport !== "number" || e.pport <= 0) return;
        var actions = h("span", {class: "actions"});
        dc.appendChild(actions);
        actions.appendChild(h("button", {
            class: "ctl icon",
            text: "\u2715",
            title: t("l2_del_t"),
            "aria-label": t("l2_del_t"),
            onclick: function() {
                getJSON("/l2_del.json?idx=" + e.idx).then(function() {
                    l2Rows = l2Rows.filter(function(x) {
                        return x !== e
                    });
                    l2Render();
                }).catch(function() {});
            }
        }));
        if (l2StaticLoaded)
            actions.appendChild(h("button", {
                class: "ctl",
                text: t("l2_static_pin"),
                onclick: function() { l2Promote(e); }
            }));
    });
    $("l2count").textContent = shown + "/" + rows.length;
}
$("l2table").querySelectorAll("th[data-sort]").forEach(function(th) {
    th.addEventListener("click", function() {
        var c = th.dataset.sort;
        l2SortDir = (c === l2SortCol) ? -l2SortDir : 1;
        l2SortCol = c;
        l2Render();
    });
});
function l2Aging(cmd) {
    var input = $("l2aging");
    if (input.disabled) return;
    input.disabled = true;
    return postCmd(cmd, true).then(function(r) {
        var value = r.body.match(/^MAC aging time: (\d+) s/m);
        if (!value) throw new Error(t("t_failed", {c: t("l2_aging")}));
        input.value = input.defaultValue = value[1];
        if (cmd !== "l2 aging") toast(t("t_applied", {c: t("l2_aging")}), "ok");
    }).catch(function(error) {
        input.value = input.defaultValue;
        toast(error.message, "err");
    }).finally(function() {
        input.disabled = false;
    });
}

function l2AgingApply() {
    var input = $("l2aging");
    if (!input.disabled && input.valueAsNumber !== Number(input.defaultValue) && input.reportValidity())
        l2Aging("l2 aging " + input.valueAsNumber);
}
$("l2aging").addEventListener("change", l2AgingApply);
$("l2aging").addEventListener("keydown", function(event) {
    if (event.key !== "Enter") return;
    event.preventDefault();
    l2AgingApply();
});
$("l2filter").addEventListener("input", l2Render);
$("l2refresh").addEventListener("click", function() {
    l2StaticLoad();
    l2Fetch();
});
$("l2flush").addEventListener("click", function() {
    confirmModal(t("l2_flush_q"), "", function() {
        postCmd("l2 forget").then(l2Fetch).catch(function() {});
    });
});
tabHooks.l2 = {
    enter: function() {
        l2Aging("l2 aging");
        needPorts(function() {
            l2StaticLoad();
            l2Fetch();
        })
    },
    leave: function() {
        l2Gen++
    }
};

function buildMirror() {
    var sel = $("mport");
    if (sel.options.length) return;
    for (var p = 1; p <= S.n; p++) sel.appendChild(h("option", {
        value: p,
        text: t("c_port") + " " + p
    }));
    var ports = $("mirror-ports");
    for (var q = 1; q <= S.n; q++)(function(q) {
        var label = t("c_port") + " " + q;
        var seg = h("span", {
            class: "seg",
            id: "mm" + q
        });
        ["-", "RX", "TX", t("m_both")].forEach(function(s, ix) {
            seg.appendChild(h("button", {
                text: s,
                "data-v": ix,
                onclick: function() {
                    seg.querySelectorAll("button").forEach(function(b) {
                        b.classList.remove("on")
                    });
                    this.classList.add("on");
                }
            }));
        });
        seg.children[0].classList.add("on");
        ports.appendChild(h("div", { class: "mirror-port", role: "group", "aria-label": label }, [
            h("span", { class: "small mut", text: label }), seg
        ]));
    })(q);
}

function mirrorLoad() {
    return getJSON("/mirror.json").then(function(m) {
        buildMirror();
        $("mstate").textContent = t(m.enabled ? "m_active" : "c_off");
        $("mstate").className = "badge " + (m.enabled ? "ok" : "");
        if (m.enabled) $("mport").value = m.mirrorPort;
        for (var p = 1; p <= S.n; p++) {
            var v = (m.mirror_rx.includes(p) ? 1 : 0) + (m.mirror_tx.includes(p) ? 2: 0);
            $("mm" + p).querySelectorAll("button").forEach(function(b, i) {
                b.classList.toggle("on", i === v)
            });
        }
        $("mapply").disabled = false;
        $("moff").disabled = false;
    });
}
$("mapply").addEventListener("click", function() {
    var mp = $("mport").value,
        cmd = "mirror " + mp,
        any = false;
    for (var p = 1; p <= S.n; p++) {
        if (String(p) === mp) continue;
        var v = Number($("mm" + p).querySelector("button.on").getAttribute("data-v"));
        if (v === 1) {
            cmd += " " + p + "r";
            any = true;
        } else if (v === 2) {
            cmd += " " + p + "t";
            any = true;
        } else if (v === 3) {
            cmd += " " + p;
            any = true;
        }
    }
    if (!any) {
        toast(t("m_none"), "err");
        return;
    }
    postCmd(cmd).then(mirrorLoad).catch(function() {});
});
$("moff").addEventListener("click", function() {
    postCmd("mirror off").then(mirrorLoad).catch(function() {});
});
var isoAllow = new Map();

function isoBox(r, c) {
    return $("iso" + r + "_" + c)
}

function isoMark() {
    for (var r = 1; r <= S.n; r++) {
        var full = true;
        for (var c = 1; c <= S.n + 1; c++) {
            var b = isoBox(r, c);
            if (b && !b.checked) full = false;
        }
        $("isoh" + r).style.color = full ? "" : "var(--bad)";
    }
}

function isoTouch() {
    $("isotbl").dataset.dirty = "1";
    isoMark()
}

function isoTh(row, txt, attrs) {
    var e = h("th", attrs);
    e.textContent = txt;
    row.appendChild(e);
    return e
}

function buildIso() {
    var tb = $("isotbl");
    if (tb.tBodies[0].rows.length) return;
    var destinations = S.n + 1;
    tb.style.setProperty("--isolation-destinations", destinations);
    tb.insertBefore(h("colgroup"), tb.tHead);
    tb.insertBefore(h("colgroup", { span: destinations }), tb.tHead);
    var h1 = tb.tHead.insertRow(),
        h2 = tb.tHead.insertRow();
    isoTh(h1, t("iso_from"), {
        id: "iso-from",
        scope: "col",
        rowspan: "2"
    });
    isoTh(h1, t("iso_to"), {
        id: "iso-to",
        scope: "colgroup",
        colspan: destinations
    });
    for (var c = 1; c <= destinations; c++)
        isoTh(h2, c === destinations ? "CPU" : String(c), {id: "iso-to-" + c, scope: "col"});
    for (var r = 1; r <= S.n; r++) {
        var tr = tb.tBodies[0].insertRow();
        isoTh(tr, String(r), {
            id: "isoh" + r,
            scope: "row"
        });
        for (c = 1; c <= destinations; c++) {
            var td = tr.insertCell();
            if (r === c) {
                td.className = "mut";
                td.textContent = "\u2022";
                continue;
            }
            td.appendChild(h("input", {
                type: "checkbox",
                id: "iso" + r + "_" + c,
                "aria-labelledby": "iso-from isoh" + r + " iso-to iso-to-" + c,
                onchange: isoTouch
            }));
        }
    }
    $("isoapply").disabled = false;
    $("isoall").disabled = false;
}

function isoLoad() {
    return getJSON("/isolation.json").then(function(s) {
        var allow = new Map(s.map(function(row) { return [row.port, new Set(row.allow)]; }));
        if (S.ports.some(function(port) { return !allow.has(port.port); }))
            throw new Error(t("feature_load_error"));
        isoAllow = allow;
        buildIso();
        if ($("isotbl").dataset.dirty) return;
        s.forEach(function(e) {
            for (var c = 1; c <= S.n; c++) {
                var b = isoBox(e.port, c);
                if (b) b.checked = e.allow.includes(c);
            }
            var cpu = isoBox(e.port, S.n + 1);
            if (cpu) cpu.checked = e.allow.includes(0);
        });
        isoMark();
    });
}

function isoArray(r) {
    var m = [];
    for (var c = 1; c <= S.n; c++) {
        var b = isoBox(r, c);
        if (r === c || (b && b.checked)) { m.push(c); }
    }
    var cpu = isoBox(r, S.n + 1);
    if (cpu && cpu.checked) { m.push(0); }
    return m;
}
$("isoapply").addEventListener("click", function() {
    var apply = this;
    var cmds = [];
    for (var r = 1; r <= S.n; r++) {
        var current = isoAllow.get(r), members = isoArray(r);
        if (current.size !== members.length || members.some(function(port) { return !current.has(port); }))
            cmds.push("isolate " + r + " " + members.join(" "));
    }
    if (!cmds.length) {
        delete $("isotbl").dataset.dirty;
        return;
    }
    delete $("isotbl").dataset.dirty;
    apply.disabled = true;
    postCmds(cmds).catch(function() {}).then(isoLoad).catch(function() {}).finally(function() {
        apply.disabled = false;
    });
});
$("isoall").addEventListener("click", function() {
    for (var r = 1; r <= S.n; r++)
        for (var c = 1; c <= S.n + 1; c++) {
            var b = isoBox(r, c);
            if (b) b.checked = true;
        }
    isoTouch();
});
tabHooks["port-control"] = {
    enter: function() {
        needPorts(function() {
            if (curTab !== "port-control") return;
            Promise.all([mirrorLoad(), isoLoad()]).catch(function() {
                if (curTab === "port-control") toast(t("feature_load_error"), "err");
            });
        });
    }
};

function lagRefreshPortLocks(lagPortOwner) {
    for (var g = 1; g <= 4; g++) {
        for (var p = 1; p <= S.n; p++) {
            var cb = $("lg" + g + "p" + p);
            if (lagPortOwner[p] !== 0 && lagPortOwner[p] !== g) {
              cb.checked = false;
              cb.disabled = true;
            } else {
              cb.disabled = false;
            }
        }
    }
}

var HASHF = ["spa", "smac", "dmac", "sip", "dip", "sport", "dport"];
function buildLag() {
    var w = $("lagwrap");
    if (w.children.length) return;
    for (var g = 1; g <= 4; g++)(function(g) {
        var card = h("fieldset", {class: "card match-control-width"});
        card.appendChild(h("h2", { text: t("lag_group", {n: g}) }));
        var ms = h("select", { class: "in", id: "lgm" + g });
        ms.appendChild(h("option", { value: "static", text: t("lag_static") }));
        ms.appendChild(h("option", { value: "lacp", text: "LACP" }));
        ms.addEventListener("change", function() {
            $("lgs" + g).textContent = ms.value === "lacp" ? t("lacp_hint") : ""
        });
        card.appendChild(h("label", {class: "row"}, [
            h("span", {class: "lb", text: t("lag_mode")}), ms
        ]));
        card.appendChild(h("p", {class: "mono", id: "lgs" + g}));
        var pr = h("span", {class: "picks small"});
        for (var p = 1; p <= S.n; p++) {
            pr.appendChild(h("label", null, [
                h("input", {type: "checkbox",id: "lg" + g + "p" + p}), 
                document.createTextNode(String(p)),
            ]))
        };
        card.appendChild(h("div", {class: "row", role: "group", "aria-labelledby": "lg-ports-" + g}, [
            h("span", {class: "lb", id: "lg-ports-" + g, text: t("c_port")}), pr
        ]));

        var hr = h("span", {class: "picks small"});
        HASHF.forEach(function(f) {
            hr.appendChild(h("label", null, [h("input", {
                type: "checkbox",
                id: "lg" + g + "h" + f
            }), document.createTextNode(f)]));
        });
        card.appendChild(h("div", {class: "row", role: "group", "aria-labelledby": "lg-hash-" + g}, [
            h("span", {class: "lb", id: "lg-hash-" + g, text: t("lag_hash")}), hr
        ]));
        card.appendChild(h("button", { class: "ctl pri", text: t("c_apply"),
            onclick: function() {
                lagApply(g)
            }
        }));
        card.addEventListener("change", function() { card.dataset.dirty = "1" });
        w.appendChild(card);
        observeControlWidths(card);
    })(g);
}

function lagLoad() {
    return getJSON("/lag.json").then(function(s) {
        buildLag();
        var lagPortOwner = Array(S.n + 1).fill(0);
        s.lags.forEach(function(l) {
            var g = l.lagNum + 1;
            l.members.forEach(function(p) {
                lagPortOwner[p] = g;
            })
        });
        s.lags.forEach(function(l) {
            var g = l.lagNum + 1;
            if ($("lgm" + g).closest(".card").dataset.dirty) return;
            for (var p = 1; p <= S.n; p++) {
                $("lg" + g + "p" + p).checked = lagPortOwner[p]===g;
            };
            
            $("lgm" + g).value = l.type;
            $("lgs" + g).textContent = l.type == "lacp" ? t("lacp_agg") + " " + (l.valid ? l.aggregator : "(" + t("lacp_neg") + ")") + ", " + t("lacp_members") + " " + l.active_members.join(" ") : "";
            var hash = parseInt(l.hash, 16);
            HASHF.forEach(function(f, i) {
                $("lg" + g + "h" + f).checked = !!((hash >> i) & 1)
            });
        });
        lagRefreshPortLocks(lagPortOwner);
        
        var tb = $("lacptbl").tBodies[0];
        tb.innerHTML = "";
        s.ports.forEach(function(p) {
            if (p.lag === 255) return;
            var tr = tb.insertRow();
            [p.p, p.lag + 1, p.a, p.pt, p.rs, p.rx, p.psys].forEach(function(v, i) {
                var cell = tr.insertCell();
                if (i === 5) {
                    cell.className = "num";
                    setPacketCount(cell, parseInt(v, 16));
                }
                else cell.textContent = v;
            });
        });
    });
}

function lagApply(g) {
    var mode = $("lgm" + g),
        card = mode.closest(".card"),
        lacp = mode.value === "lacp",
        cmd = "lag " + g + (lacp ? " lacp" : ""),
        n = 0;
    function write(commands) {
        card.disabled = true;
        postCmds(commands, null).then(function() {
            delete card.dataset.dirty;
            return lagLoad();
        }).catch(function(error) {
            toast(error.message, "err");
        }).finally(function() {
            card.disabled = false;
        });
    }
    for (var p = 1; p <= S.n; p++)
        if ($("lg" + g + "p" + p).checked) {
            cmd += " " + p;
            n++;
        }
    if (!n) {
        confirmModal(t("lag_clear_q", {
            n: g
        }), t("lag_clear_d"), function() {
            write(["lag " + g + " d"]);
        });
        return;
    }
    var hcmd = "laghash " + g,
        nh = 0;
    HASHF.forEach(function(f) {
        if ($("lg" + g + "h" + f).checked) {
            hcmd += " " + f;
            nh++;
        }
    });
    var cmds = [cmd];
    if (nh) cmds.push(hcmd);
    write(cmds);
}
var lagPoller = new Poller(lagLoad);
tabHooks["link-control"] = {
    enter: function() {
        lldpLoad().catch(function() {});
        needPorts(function() {
            if (curTab !== "link-control") return;
            lagPoller.start()
        })
    },
    leave: function() {
        lagPoller.stop()
    }
};

function lldpLoad() {
    return getJSON("/lldp.json").then(function(s) {
        $("lldp_en").checked = s.on;
        $("lldp_en").disabled = false;
        var tb = $("lldp_table").tBodies[0];
        tb.innerHTML = "";
        byPort(s.portStatus).forEach(function(p) {
            var tr = tb.insertRow();
            tr.insertCell().textContent = p.port;
            var sw = h("label", {
                class: "switch"
            }, [
                h("input", {
                    type: "checkbox",
                    onchange: function() {
                        lldpWrite(this, "port " + p.port + " lldp " + (this.checked ? "permit" : "block"));
                    }
                }), h("i")
            ]);
            sw.firstChild.checked = p.permitted;
            tr.insertCell().appendChild(sw);
            tr.insertCell().textContent = p.name;
        });
    });
}

function lldpWrite(control, command) {
    control.disabled = true;
    postCmd(command).catch(function() {}).then(lldpLoad).catch(function() {
        toast(t("feature_load_error"), "err");
    });
}

$("lldp_en").addEventListener("change", function() {
    lldpWrite(this, "lldp " + (this.checked ? "on" : "off"));
});
function eeeLoad() {
    if (curTab !== "ports") return;
    return getJSON("/eee.json").then(function(s) {
        if (curTab !== "ports") return;
        var tb = $("etable").tBodies[0];
        byPort(s);
        var layout = JSON.stringify(s.map(function(p) { return [p.port, p.isSFP]; }));
        if (tb.dataset.ports !== layout) {
            tb.dataset.ports = layout;
            tb.replaceChildren();
            s.forEach(function(p) {
                var tr = tb.insertRow();
                tr.insertCell().textContent = p.port + (p.isSFP ? " (SFP)" : "");
                for (var c = 0; c < 4; c++) tr.insertCell().textContent = "-";
                if (p.isSFP) return;
                tr.cells[1].replaceChildren(h("label", {class: "switch"}, [
                    h("input", {type: "checkbox", onchange: function() {
                        var el = this;
                        el.disabled = true;
                        postCmd("eee " + (el.checked ? "on" : "off") + " " + p.port)
                            .catch(function() { el.checked = !el.checked; })
                            .finally(function() { el.disabled = false; })
                            .then(eeeLoad).catch(function() {});
                    }}), h("i")
                ]));
            });
        }
        s.forEach(function(p, i) {
            if (p.isSFP) return;
            var cells = tb.rows[i].cells,
                toggle = cells[1].querySelector("input");
            cells[2].textContent = p.advertised.join(", ");
            cells[3].textContent = p.linkPartner.join(", ");
            cells[4].innerHTML = p.active ? badge(t("e_active"), "ok") : badge(t("e_idle"));
            if (!toggle.disabled) toggle.checked = p.advertised.length > 0;
        });
    });
}
var eeePoller = new Poller(eeeLoad);

function bwLoad(port) {
    return getJSON("/bandwidth.json").then(function(s) {
        var tb = $("btable").tBodies[0];
        if (!port) tb.replaceChildren();
        byPort(s).forEach(function(p) {
            var n = p.port;
            if (port && port !== n) return;
            var iOn = p.iLimited, eOn = p.eLimited;
            var iM = (parseInt(p.iBW) * 16 / 1000),
                eM = (parseInt(p.eBW) * 16 / 1000);
            var tr = port ? $("bwi" + n).closest("tr") : tb.insertRow();
            tr.replaceChildren();
            tr.insertCell().textContent = n;
            var icb = h("input", { type: "checkbox", id: "bwi" + n });
            icb.defaultChecked = icb.checked = iOn;
            tr.insertCell().appendChild(icb);
            var iin = h("input", {
                class: "in sm",
                id: "bwiv" + n,
                type: "number",
                min: "0.016",
                max: "10000",
                step: "any"
            });
            if (iOn) iin.defaultValue = iin.value = +iM.toFixed(3);
            tr.insertCell().appendChild(iin);
            var msel = h("select", { class: "in", id: "bwm" + n }, [
                h("option", { value: "fc", text: t("bw_fc") }),
                h("option", { value: "drop", text: t("bw_drop") }),
            ]);
            msel.value = p.iAction === "fc" ? "fc" : "drop";
            msel.selectedOptions[0].defaultSelected = true;
            tr.insertCell().appendChild(msel);
            var ecb = h("input", { type: "checkbox", id: "bwe" + n });
            ecb.defaultChecked = ecb.checked = eOn;
            tr.insertCell().appendChild(ecb);
            var ein = h("input", {
                class: "in sm",
                id: "bwev" + n,
                type: "number",
                min: "0.016",
                max: "10000",
                step: "any"
            });
            if (eOn) ein.defaultValue = ein.value = +eM.toFixed(3);
            tr.insertCell().appendChild(ein);
            tr.insertCell().appendChild(h("button", { class: "ctl", text: t("c_apply"),
                onclick: function() {
                    bwApply(n)
                }
            }));
        });
    });
}
/* The bw command takes kbit/s and converts to 16-kbit register steps itself. */
function bwHex(mbit) {
    var kbit = Math.round(mbit * 1000);
    if (!(kbit >= 16 && kbit <= 10000000)) return null;
    var x = kbit.toString(16).padStart(4, "0");
    return x.length % 2 ? "0" + x : x;
}

async function bwApply(n) {
    var cmds = [];
    var ingress = $("bwi" + n), egress = $("bwe" + n);
    var inRate = $("bwiv" + n), outRate = $("bwev" + n), action = $("bwm" + n);
    if (ingress.checked) {
        var ih = bwHex(inRate.valueAsNumber);
        if (!ih) {
            toast(t("bw_in_err"), "err");
            return;
        }
        var changeRate = !ingress.defaultChecked || ih !== bwHex(Number(inRate.defaultValue));
        if (changeRate) cmds.push("bw in " + n + " " + ih);
        if (changeRate || !action.selectedOptions[0].defaultSelected)
            cmds.push("bw in " + n + " " + action.value);
    } else if (ingress.defaultChecked) cmds.push("bw in " + n + " off");
    if (egress.checked) {
        var eh = bwHex(outRate.valueAsNumber);
        if (!eh) {
            toast(t("bw_out_err"), "err");
            return;
        }
        if (!egress.defaultChecked || eh !== bwHex(Number(outRate.defaultValue)))
            cmds.push("bw out " + n + " " + eh);
    } else if (egress.defaultChecked) cmds.push("bw out " + n + " off");
    if (!cmds.length) return;
    var controls = ingress.closest("tr").querySelectorAll("input,select,button");
    controls.forEach(function(control) { control.disabled = true; });
    await postCmds(cmds).catch(function() {});
    await bwLoad(n).catch(reportCmdError);
    controls.forEach(function(control) { control.disabled = false; });
}
var SC_TYPES = ["bcast", "mcast", "ucast", "umcast"],
    scSig = "";

function scLoad() {
    return getJSON("/storm.json").then(function(s) {
        var tb = $("sctable").tBodies[0];
        byPort(s);
        var sig = s.map(function(p) {
            return p.port
        }).join();
        if (sig !== scSig) {
            scSig = sig;
            tb.innerHTML = "";
            s.forEach(function(p) {
                var n = p.port,
                    tr = tb.insertRow();
                tr.id = "scr" + n;
                tr.addEventListener("input", function() { tr.dataset.dirty = "1" });
                tr.addEventListener("change", function() { tr.dataset.dirty = "1" });
                tr.insertCell().textContent = n;
                SC_TYPES.forEach(function(ty) {
                    tr.insertCell().appendChild(h("span", { class: "rate-field" }, [
                        h("input", { class: "in sm", id: "scv" + ty + n, type: "number", min: "1", step: "1" }),
                        h("select", { class: "in", id: "scu" + ty + n }, [
                            h("option", { value: "pps", text: "pps" }),
                            h("option", { value: "kbps", text: "Kbit/s" }),
                        ]),
                    ]));
                });
                tr.insertCell().appendChild(h("button", {
                    class: "ctl",
                    text: t("c_apply"),
                    onclick: function() {
                        scApply(n)
                    }
                }));
            });
        }
        s.forEach(function(p) {
            var n = p.port;
            if ($("scr" + n).dataset.dirty) return;
            SC_TYPES.forEach(function(v, k) {
                var on = p[v]["enabled"],
                    pps = p[v]["unit"] == "pps",
                    raw = parseInt(p[v]["rate"]);
                var inp = $("scv" + v + n),
                    sel = $("scu" + v + n);
                inp.value = on ? raw : "";
                sel.value = on && !pps ? "kbps" : "pps";
                inp.dataset.cur = on ? inp.value + " " + sel.value : "off";
            });
        });
    });
}

function scApply(n) {
    var cmds = [];
    for (var k = 0; k < SC_TYPES.length; k++) {
        var ty = SC_TYPES[k],
            inp = $("scv" + ty + n),
            u = $("scu" + ty + n).value,
            v = inp.value.trim(),
            want = "off";
        if (inp.validity.badInput) {
            toast(t("sc_err"), "err");
            return;
        }
        if (v !== "" && v !== "0") {
            var x = Number(v);
            if (!Number.isInteger(x) || x < 1 || (u === "pps" && x > 1048575) || (u === "kbps" && x > 10000000)) {
                toast(t("sc_err"), "err");
                return;
            }
            want = x + " " + u;
        }
        if (want !== inp.dataset.cur) cmds.push("storm " + n + " " + ty + " " + want);
    }
    delete $("scr" + n).dataset.dirty;
    if (!cmds.length) return;
    postCmds(cmds).catch(function() {}).then(scLoad).catch(reportCmdError);
}
tabHooks.bw = {
    enter: function() {
        needPorts(function() {
            bwLoad().then(scLoad).catch(function() {})
        })
    }
};

var IPRE = /^(\d{1,3}\.){3}\d{1,3}$/;

function okIp(s) {
    if (!IPRE.test(s)) return false;
    return s.split(".").every(function(o) {
        return +o <= 255
    });
}

function unicastIp(value) {
    var first = Number(value.split(".")[0]);
    return okIp(value) && first > 0 && first !== 127 && first < 224;
}

function validNetmask(value) {
    if (!okIp(value)) return false;
    var bits = value.split(".").map(function(octet) {
        return Number(octet).toString(2).padStart(8, "0");
    }).join("");
    return /^1+0*$/.test(bits);
}

function sysLoad() {
    cfgReload();
    return Promise.all([dnsLoad(), pollInfo().then(function() {
        fwCheck();
        $("sy-ip").value = S.info.ip_address || "";
        $("sy-mask").value = S.info.ip_netmask || "";
        $("sy-gw").value = S.info.ip_gateway || "";
        $("sy-host").value = S.info.hostname || "";
        $("sy-ip2").value = S.info.ip2_address === "0.0.0.0" ? "" : S.info.ip2_address || "";
        $("sy-mask2").value = S.info.ip2_netmask === "0.0.0.0" ? "" : S.info.ip2_netmask || "";
        $("sy-mac").placeholder = S.info.mac_address || "";
        renderSnmp();
        $("sy-mode").value = S.info.ip_source === "dhcp" ? "dhcp" : "static";
        syModeUi();
        if (S.info.session_timeout) $("sy-sesstmo").value = S.info.session_timeout;
        $("sy-telnet-row").hidden = typeof S.info.telnet !== "boolean";
        $("sy-telnet").checked = S.info.telnet === true;
    }).catch(function() {})]);
}

var dhcpServerVlans = [], dhcpManagementVlan;

function dhcpBytes(text) {
    return (text.match(/../g) || []).map(function(pair) { return parseInt(pair, 16); });
}

function dhcpHex(bytes) {
    return bytes.map(function(value) { return value.toString(16).padStart(2, "0"); }).join("");
}

function dhcpServerFields() {
    var running = S.info.dhcp_server;
    var vlan = +$("dhcpd-vlan").value;
    $("dhcpd-address-row").hidden = !vlan || vlan === +dhcpManagementVlan;
    ["vlan", "address", "first", "last"].forEach(function(name) {
        $("dhcpd-" + name).disabled = running;
    });
    var mode = +$("dhcpd-option-mode").value;
    $("dhcpd-option-value").disabled = !mode;
    $("dhcpd-option-value").maxLength = mode === 2 ? 32 : 64;
}

function dhcpServerRender() {
    if (typeof S.info.dhcp_settings !== "string") return;
    var bytes = dhcpBytes(S.info.dhcp_settings);
    var vlan = bytes[0] * 256 + bytes[1];
    var select = $("dhcpd-vlan");
    var vlans = dhcpServerVlans.slice();
    if (vlan && !vlans.includes(vlan)) vlans.push(vlan);
    select.replaceChildren(h("option", {value: 0, text: t("dhcpd_management")}));
    vlans.forEach(function(vid) {
        select.appendChild(h("option", {value: vid, text: "VLAN " + vid}));
    });
    select.value = vlan;
    var addresses = ["address", "gateway", "dns1", "dns2"].map(function(name, index) {
        var ip = bytes.slice(4 + index * 4, 8 + index * 4);
        $("dhcpd-" + name).value = ip.some(Boolean) ? ip.join(".") : "";
        return $("dhcpd-" + name).value;
    });
    var prefix = (addresses[0] || S.info.ip_address).split(".").slice(0, 3).join(".") + ".";
    $("dhcpd-first").value = prefix + bytes[20];
    $("dhcpd-last").value = prefix + (bytes[20] + bytes[21] - 1);
    $("dhcpd-lease").value = bytes[2] * 256 + bytes[3];
    $("dhcpd-option-mode").value = bytes[22];
    $("dhcpd-option-value").value = bytes[22] === 2
        ? String.fromCharCode.apply(null, bytes.slice(23)) : dhcpHex(bytes.slice(23));
    var dhcpClient = S.info.ip_source === "dhcp";
    $("dhcpd-on").checked = S.info.dhcp_server;
    $("dhcpd-on").disabled = dhcpClient;
    $("dhcpd-client-note").hidden = !dhcpClient;
    $("dhcpd-controls").disabled = false;
    dhcpServerFields();
}

tabHooks.dhcp = {
    enter: function() {
        Promise.all([pollInfo(), getJSON("/vlanlist.json")]).then(function(results) {
            var vlans = results[1];
            dhcpServerVlans = (vlans.vlan || []).map(function(entry) { return Number(entry.id); });
            dhcpManagementVlan = vlans.mgmt;
            dhcpServerRender();
            return S.n ? undefined : pollStatus();
        }).then(dhcpSnoopRender).catch(function(error) { toast(error.message, "err"); });
    }
};

$("dhcpd-vlan").addEventListener("change", dhcpServerFields);
$("dhcpd-option-mode").addEventListener("change", function() {
    $("dhcpd-option-value").value = "";
    dhcpServerFields();
});

$("dhcpd-apply").addEventListener("click", function() {
    var enabled = $("dhcpd-on").checked;
    var vlan = +$("dhcpd-vlan").value;
    var management = dhcpManagementVlan;
    var first = $("dhcpd-first").value.trim(), last = $("dhcpd-last").value.trim();
    var lease = $("dhcpd-lease").valueAsNumber;
    var fields = ["address", "gateway", "dns1", "dns2"].map(function(name) {
        return $("dhcpd-" + name).value.trim();
    });
    if (!vlan || vlan === +management) fields[0] = "";
    var server = fields[0] || S.info.ip_address;
    var prefix = server.split(".").slice(0, 3).join(".");
    var start = +first.split(".")[3], end = +last.split(".")[3];
    if (fields.some(function(ip) { return ip && !okIp(ip); }) || !okIp(first) || !okIp(last) ||
            first.split(".").slice(0, 3).join(".") !== prefix ||
            last.split(".").slice(0, 3).join(".") !== prefix ||
            start < 1 || end > 254 || end < start ||
            !Number.isInteger(lease) || lease < 1 || lease > 65535) {
        toast(t("dhcpd_pool_error"), "err");
        return;
    }
    var mode = +$("dhcpd-option-mode").value;
    var value = $("dhcpd-option-value").value;
    if (mode === 1) value = value.replace(/\s+/g, "");
    if ((mode === 1 && !/^(?:[0-9a-f]{2}){1,32}$/i.test(value)) ||
            (mode === 2 && !/^[ -~]{1,32}$/.test(value))) {
        toast(t("dhcpd_option_error"), "err");
        return;
    }
    var bytes = [vlan >> 8, vlan & 255, lease >> 8, lease & 255];
    fields.forEach(function(ip) {
        bytes = bytes.concat((ip || "0.0.0.0").split(".").map(Number));
    });
    bytes.push(start, end - start + 1, mode);
    if (mode === 1) bytes = bytes.concat(dhcpBytes(value));
    if (mode === 2) bytes = bytes.concat(Array.from(value, function(ch) { return ch.charCodeAt(0); }));
    var config = dhcpHex(bytes);
    var commands = [];
    if (S.info.dhcp_server && !enabled) commands.push("dhcpd off");
    if (config !== S.info.dhcp_settings.toLowerCase()) commands.push("dhcpd settings " + config);
    if (!S.info.dhcp_server && enabled) commands.push("dhcpd on");
    if (!commands.length) return;
    $("dhcpd-controls").disabled = true;
    postCmds(commands).catch(function() {}).then(pollInfo).then(dhcpServerRender).catch(function(error) {
        toast(error.message, "err");
        $("dhcpd-controls").disabled = false;
    });
});

function dhcpSnoopRender() {
    if (typeof S.info.dhcp_snoop !== "boolean") return;
    var container = $("dhcp-snoop-trust-ports");
    container.textContent = "";
    S.ports.forEach(function(port) {
        var checkbox = h("input", { type: "checkbox", value: port.port });
        checkbox.checked = S.info.dhcp_trusted_ports.includes(port.port);
        container.appendChild(h("label", null, [checkbox, document.createTextNode(String(port.port))]));
    });
    $("dhcp-snoop-on").checked = S.info.dhcp_snoop;
    $("dhcp-snoop-apply").disabled = true;
    $("dhcp-snoop").disabled = false;
}

$("dhcp-snoop").addEventListener("change", function() {
    $("dhcp-snoop-apply").disabled = false;
});
$("dhcp-snoop-apply").addEventListener("click", function() {
    var enabled = $("dhcp-snoop-on").checked;
    var ports = Array.from($("dhcp-snoop-trust-ports").querySelectorAll("input:checked"), function(input) {
        return Number(input.value);
    }).sort(function(a, b) { return a - b; });
    if (enabled && !ports.length) {
        toast(t("sy_dhcp_trust_required"), "err");
        return;
    }
    var trusted = new Set(S.info.dhcp_trusted_ports);
    var commands = [];
    if (!enabled && S.info.dhcp_snoop) commands.push("dhcp snooping off");
    if (ports.length !== trusted.size || ports.some(function(port) { return !trusted.has(port); }))
        commands.push("dhcp snooping trust " + (ports.join(" ") || "none"));
    if (enabled && !S.info.dhcp_snoop) commands.push("dhcp snooping on");
    if (!commands.length) {
        this.disabled = true;
        return;
    }
    var apply = this;
    var controls = $("dhcp-snoop");
    controls.disabled = true;
    postCmds(commands).catch(function() {}).then(pollInfo).then(dhcpSnoopRender).catch(function(error) {
        toast(error.message, "err");
        apply.disabled = false;
        controls.disabled = false;
    });
});

function dnsLoad() {
    return api("/cmd", {
        method: "POST",
        body: "dns"
    }).then(function(r) {
        var m = r.body.match(/DNS servers ([\d.]+) ([\d.]+), from DHCP ([\d.]+)/);
        if (!m) return;

        function v(x) {
            return x === "0.0.0.0" ? "" : x
        }
        $("sy-dns1").value = $("sy-dns1").defaultValue = v(m[1]);
        $("sy-dns2").value = $("sy-dns2").defaultValue = v(m[2]);
        $("sy-dnsdhcp").textContent = m[3] === "0.0.0.0" ? "" : t("sy_dns_dhcp", {
            ip: m[3]
        });
    }).catch(function() {});
}

function cfgParseKnown(txt) {
    var mac = /^mac\s+([0-9a-f:]+)$/im.exec(txt);
    $("sy-mac").defaultValue = mac ? mac[1] : "";
    $("sy-mac").value = $("sy-mac").defaultValue;
}
function syModeUi() {
    var dhcp = $("sy-mode").value === "dhcp";
    ["sy-ip", "sy-mask", "sy-gw", "sy-dns1", "sy-dns2"].forEach(function(id) {
        $(id).disabled = dhcp;
    });
}
$("sy-mode").addEventListener("change", syModeUi);
$("sy-apply").addEventListener("click", function() {
    var dhcp = $("sy-mode").value === "dhcp",
        ip = $("sy-ip").value.trim(),
        mask = $("sy-mask").value.trim(),
        gw = $("sy-gw").value.trim();
    if (!dhcp && (!okIp(ip) || !okIp(mask) || !okIp(gw))) {
        toast(t("sy_ip_err"), "err");
        return;
    }
    var d1 = $("sy-dns1").value.trim(),
        d2 = $("sy-dns2").value.trim();
    if (!dhcp && ((d1 && !okIp(d1)) || (d2 && !okIp(d2)))) {
        toast(t("sy_dns_err"), "err");
        return;
    }
    var cmds = [];
    var hn = $("sy-host").value.trim();
    if (hn && hn !== S.info.hostname) {
        if (!/^[\x21-\x7e]{1,23}$/.test(hn) || /["\\]/.test(hn)) {
            toast(t("sy_host_err"), "err");
            return;
        }
        cmds.push("hostname " + hn);
    }
    var wasDhcp = S.info.ip_source === "dhcp";
    var toDhcp = dhcp && !wasDhcp;
    if (toDhcp) cmds.push("dns server 0.0.0.0\nip dhcp");
    else if (!dhcp) {
        var network = [];
        if (wasDhcp || ip !== S.info.ip_address) network.push("ip " + ip);
        if (wasDhcp || mask !== S.info.ip_netmask) network.push("netmask " + mask);
        if (wasDhcp || gw !== S.info.ip_gateway) network.push("gw " + gw);
        if (wasDhcp || d1 !== $("sy-dns1").defaultValue || d2 !== $("sy-dns2").defaultValue)
            network.push("dns server " + (d1 || "0.0.0.0") + (d2 ? " " + d2 : ""));
        if (network.length) cmds.push(network.join("\n"));
    }
    var ip2 = $("sy-ip2").value.trim(), mask2 = $("sy-mask2").value.trim();
    if ((ip2 || mask2) && (!unicastIp(ip2) || !validNetmask(mask2))) {
        toast(t("sy_ip2_error"), "err");
        return;
    }
    if ((ip2 || "0.0.0.0") !== S.info.ip2_address ||
        (mask2 || "0.0.0.0") !== S.info.ip2_netmask) {
        cmds.push(ip2 ? "ip2 " + ip2 + " " + mask2 : "ip2 off");
    }
    var mac = $("sy-mac").value.trim().toLowerCase();
    if (mac && (!/^(?:[0-9a-f]{2}:){5}[0-9a-f]{2}$/.test(mac) ||
        (parseInt(mac, 16) & 1) || mac.startsWith("00:00:00:"))) {
        toast(t("sy_mac_error"), "err");
        return;
    }
    var macChanged = mac !== $("sy-mac").defaultValue.toLowerCase();
    if (cmds.length || macChanged)
        saveRunningConfig(cmds, macChanged ? mac : undefined);
});
var multicastReload = ["igmp", "mld"].map(function(protocol) {
    var input = $(protocol + "-enabled");
    var vlan = protocol === "igmp" ? $("igmp-router-vlan") : null;
    var fields = $(protocol + "-router-fields");
    var picks = $(protocol + "-router-ports");
    var apply = $(protocol + "-router-apply");
    var refresh = $(protocol + "-refresh");
    var status = protocol + " status";
    var name = protocol.toUpperCase();
    var query = protocol + " router";
    var rules = new Map();
    var busy = false, statusReady = false, rulesReady = false, enabled = false;

    function currentPorts() {
        return rules.get(vlan ? +vlan.value : 0) || "";
    }
    function selectedPorts() {
        return Array.from(picks.querySelectorAll(":checked"), function(input) {
            return input.value;
        }).sort().join(" ");
    }
    function syncControls() {
        input.disabled = busy || !statusReady;
        fields.disabled = busy || !rulesReady;
        apply.disabled = fields.disabled || !!(vlan && !vlan.value) || selectedPorts() === currentPorts();
        refresh.disabled = busy;
    }
    function renderPorts() {
        var current = currentPorts().split(" ");
        var ports = vlan && !vlan.value ? [] : S.ports;
        picks.replaceChildren(...ports.map(function(port) {
            var input = h("input", {type: "checkbox", value: port.port});
            input.checked = current.includes(String(port.port));
            return h("label", null, [input, document.createTextNode(portLabel(port))]);
        }));
    }
    async function loadStatus() {
        statusReady = false;
        try {
            var value = (await postCmd(status, true)).body.trim();
            if (value !== name + " on" && value !== name + " off")
                throw new Error(t("t_failed", {c: status}));
            enabled = value === name + " on";
            statusReady = true;
        } finally {
            input.checked = enabled;
        }
    }
    async function loadRules() {
        rulesReady = false;
        if (!S.n) await pollStatus();
        var body = (await postCmd(query, true)).body.trim();
        var next = new Map();
        if (vlan) {
            if (body && body !== "OK") body.split(/\r?\n/).forEach(function(line) {
                var match = /^(\d{1,4}) ((?:[1-9] )*[1-9])$/.exec(line.trim());
                if (!match) throw new Error(t("feature_load_error"));
                next.set(+match[1], match[2].split(" ").sort().join(" "));
            });
            var list = await getJSON("/vlanlist.json");
            var previous = vlan.value;
            vlan.replaceChildren(...list.vlan.map(function(entry) {
                return h("option", {value: entry.id,
                    text: entry.name ? entry.id + " · " + entry.name : String(entry.id)});
            }));
            if (list.vlan.some(function(entry) { return String(entry.id) === previous; }))
                vlan.value = previous;
        } else {
            var match = /^ports((?: [1-9])*)$/.exec(body);
            if (!match) throw new Error(t("feature_load_error"));
            next.set(0, match[1].trim().split(" ").sort().join(" "));
        }
        rules = next;
        renderPorts();
        rulesReady = true;
    }
    function report(error) {
        toast(error.message, "err");
    }
    async function update(read, command) {
        if (busy) return;
        busy = true;
        syncControls();
        try {
            if (command) await postCmd(command, true).catch(report);
            await read().catch(report);
        } finally {
            busy = false;
            syncControls();
        }
    }
    function reload() {
        return update(async function() {
            await loadStatus().catch(report);
            await loadRules().catch(report);
        });
    }

    input.addEventListener("change", function() {
        update(loadStatus, protocol + (input.checked ? " on" : " off")).then(function() {
            if (vlan) multicastPoller.tick();
        });
    });
    if (vlan) vlan.addEventListener("change", function() {
        renderPorts();
        syncControls();
    });
    picks.addEventListener("change", syncControls);
    apply.addEventListener("click", function() {
        var ports = selectedPorts();
        var args = vlan ? vlan.value + " " + (ports || "delete") : ports || "off";
        update(loadRules, query + " " + args);
    });
    refresh.addEventListener("click", reload);
    return reload;
});

var multicastSample;
function multicastRow(values) {
    return h("tr", null, values.map(function(value) {
        return h("td", {text: String(value)});
    }));
}

function multicastStatus(key) {
    var status = $("mc-group-status");
    var value = key ? t(key) : "";
    if (key) status.dataset.i18n = key;
    else delete status.dataset.i18n;
    if (status.textContent !== value) status.textContent = value;
    status.hidden = !key;
}

var multicastPoller = new Poller(async function() {
    try {
        var data = await getJSON("/multicast.json");
        if (curTab !== "multicast") return;
        var now = performance.now();
        var groups = data.groups.sort(function(a, b) {
            return a.vid - b.vid || a.mac.localeCompare(b.mac);
        });
        var time = multicastSample ? (now - multicastSample.time) / 1000 : 0;
        var counters = new Map();
        var activity = data.activity.sort(function(a, b) { return a[0] - b[0]; });
        var rows = activity.map(function([port, ...counts]) {
            var previous = multicastSample && multicastSample.counters.get(port);
            var values = counts.map(BigInt);
            counters.set(port, values);
            return multicastRow([port, ...values.map(function(value, i) {
                if (!previous || time <= 0 || value < previous[i]) return "–";
                return Math.round(Number(value - previous[i]) / time).toLocaleString(rtlLang);
            })]);
        });
        multicastSample = {time: now, counters: counters};
        $("mc-groups").tBodies[0].replaceChildren(...groups.map(function(group) {
            return multicastRow([group.vid, group.mac,
                rangeStr(group.members.sort()), rangeStr(group.forward.sort())]);
        }));
        $("mc-activity").tBodies[0].replaceChildren(...rows);
        multicastStatus(data.igmp ? (groups.length ? "" : "mc_empty") : "mc_off");
    } catch (error) {
        if (curTab !== "multicast") return;
        multicastSample = null;
        $("mc-groups").tBodies[0].replaceChildren();
        $("mc-activity").tBodies[0].replaceChildren();
        multicastStatus("mc_read_failed");
    }
});

tabHooks.multicast = {
    enter: function() {
        multicastReload.forEach(function(reload) { reload(); });
        multicastPoller.start();
    },
    leave: function() {
        multicastPoller.stop();
        multicastSample = null;
    }
};

var syslogState;

async function syslogLoad(commands) {
    var fields = $("sy-syslog-fields"), apply = $("sy-syslog-apply"), refresh = $("sy-syslog-refresh");
    if (refresh.disabled) return;
    fields.disabled = apply.disabled = refresh.disabled = true;
    syslogState = null;
    try {
        if (commands) await postCmds(commands).catch(function() {});
        var status = (await postCmd("syslog", true)).body.trim();
        var running = /^Current syslog status: (disabled|enabled, sending to [\d.]+:\d+)$/.exec(status);
        await pollInfo();
        var server = /^([\d.]+):(\d+)$/.exec(S.info.syslog_server || "");
        if (!running || !server) throw new Error(t("feature_load_error"));
        var enabled = running[1] !== "disabled";
        syslogState = {enabled: enabled, ip: server[1], port: Number(server[2])};
        $("sy-syslog").checked = enabled;
        $("sy-sysip").value = server[1] === "0.0.0.0" ? "" : server[1];
        $("sy-sysport").value = server[2];
        if (commands && commands.includes("syslog on") && !enabled)
            toast(t("t_failed", {c: "syslog on"}), "err");
    } catch (error) {
        toast(error.message, "err");
    } finally {
        fields.disabled = apply.disabled = !syslogState;
        refresh.disabled = false;
    }
}

$("sy-syslog-refresh").addEventListener("click", function() { syslogLoad(); });
$("sy-syslog-apply").addEventListener("click", function() {
    var current = syslogState;
    if (!current) return;
    var enabled = $("sy-syslog").checked,
        ip = $("sy-sysip").value.trim() || "0.0.0.0",
        port = $("sy-sysport").valueAsNumber;
    if (!okIp(ip) || (enabled && ip === "0.0.0.0")) {
        toast(t("sy_sysip_err"), "err");
        return;
    }
    if (!Number.isInteger(port) || port < 1 || port > 65535) {
        toast(t("sy_sysport_err"), "err");
        return;
    }
    var configure = ip !== current.ip || port !== current.port;
    var commands = [];
    if (current.enabled && (!enabled || configure)) commands.push("syslog off");
    if (ip !== current.ip) commands.push("syslog ip " + ip);
    if (port !== current.port) commands.push("syslog port " + port);
    if (enabled && (!current.enabled || configure)) commands.push("syslog on");
    if (commands.length) syslogLoad(commands);
});
$("sy-telnet").addEventListener("change", async function() {
    this.disabled = true;
    try {
        await postCmd("telnet " + (this.checked ? "on" : "off"));
    } catch (error) {
        this.checked = !this.checked;
    } finally {
        this.disabled = false;
    }
});
$("sy-sesstmo").addEventListener("change", function() {
    var v = +this.value;
    if (!Number.isInteger(v) || v < 1 || v > 65535) {
        toast(t("sy_sesstmo_err"), "err");
        sysLoad();
        return;
    }
    postCmd("session " + v).catch(function() {
        sysLoad()
    });
});
$("sy-pwapply").addEventListener("click", function() {
    var a = $("sy-pw1").value,
        b = $("sy-pw2").value,
        n = new Blob([a]).size;
    if (n < 1 || n > 20) {
        toast(t("sy_pw_len"), "err");
        return;
    }
    if (/\s/.test(a)) {
        toast(t("sy_pw_space"), "err");
        return;
    }
    if (a !== b) {
        toast(t("sy_pw_match"), "err");
        return;
    }
    confirmModal(t("sy_pw_q"), t("sy_pw_d"), function() {
        postCmd("passwd " + a, true).then(function() {
            location.href = "/login.html";
        }).catch(function(error) {
            toast(error.message, "err");
        });
    });
});
$("sy-send").addEventListener("click", sysConsole);
$("sy-cmd").addEventListener("keydown", function(e) {
    if (e.key === "Enter") sysConsole()
});

function sysConsole() {
    var c = $("sy-cmd").value.trim();
    if (!c) return;
    var out = $("sy-cout");
    api("/cmd", {
        method: "POST",
        body: c
    }).then(function(r) {
        var body = r.body.replace(/\s+$/, "");
        out.textContent += "> " + redactSecrets(c) + "\n";
        if (body) out.textContent += redactSecrets(body) + "\n";
        else out.textContent += (r.ok ? "OK" : "ERROR " + r.status) + "\n";
        if (out.textContent.length > 20000) out.textContent = out.textContent.slice(-16000);
        out.scrollTop = out.scrollHeight;
        if (r.ok && configLog(c)) setDirty(true);
    }).catch(function(e) {
        out.textContent += "> " + redactSecrets(c) + "\n" + e + "\n"
    });
    $("sy-cmd").value = "";
}
function rebootSwitch() {
    return api("/reset").then(function(response) {
        if (!response.ok) throw new Error(t("sy_reboot_failed", { n: response.status }));
        toast(t("sy_rebooting"), "ok");
    });
}

$("sy-reboot").addEventListener("click", function() {
    var detail = t("sy_reboot_interrupt");
    if (S.dirty) detail += " " + t("sy_reboot_d");
    confirmModal(t("sy_reboot_q"), detail, function() {
        rebootSwitch().catch(function(error) { toast(error.message, "err"); });
    });
});

var rebootFields = $("sy-reboot-fields"), rebootTime = $("sy-reboot-time");
var rebootDays = Array.from(rebootFields.querySelectorAll("input[type=checkbox]"));
var rebootSchedule, rebootBusy = false;

async function loadRebootSchedule(command) {
    if (rebootBusy) return;
    rebootBusy = rebootFields.disabled = true;
    if (command && command !== rebootSchedule) await postCmd(command).catch(function() {});
    try {
        var response = await postCmd("reboot schedule", true);
        var match = /^(\d+) (\d+)$/.exec(response.body.trim());
        if (!match) throw new Error(t("feature_load_error"));
        var days = Number(match[1]), minute = Number(match[2]);
        rebootDays.forEach(function(day, i) { day.checked = !!(days & (1 << i)); });
        rebootTime.value = [Math.floor(minute / 60), minute % 60].map(function(value) {
            return String(value).padStart(2, "0");
        }).join(":");
        rebootSchedule = "reboot schedule " + days + " " + minute;
    } catch (error) {
        toast(error.message, "err");
    } finally {
        rebootBusy = false;
        rebootFields.disabled = !rebootSchedule;
    }
}

$("sy-reboot-form").addEventListener("submit", function(event) {
    event.preventDefault();
    var days = rebootDays.reduce(function(mask, day, i) {
        return day.checked ? mask | (1 << i) : mask;
    }, 0);
    var time = rebootTime.value.split(":").map(Number);
    loadRebootSchedule("reboot schedule " + days + " " + (time[0] * 60 + time[1]));
});

$("sy-factory-reset").addEventListener("click", function() {
    var button = this;
    confirmModal(t("sy_factory_q"), t("sy_factory_d"), function() {
        button.disabled = true;
        api("/factory-reset", {method: "POST"}).then(function(r) {
            if (!r.ok) throw new Error(t("sy_factory_failed"));
            toast(t("sy_factory_resetting"), "ok");
        }).catch(function() {
            button.disabled = false;
            toast(t("sy_factory_failed"), "err");
        });
    });
});

var SECRET_LINE = /^([ \t]*(?:passwd|snmp[ \t]+community|dot1x[ \t]+secret)[ \t]+)(\S+)[ \t]*$/gim;

function redactSecrets(text) {
    return text.replace(SECRET_LINE, "$1••••");
}

function maskConfig(text) {
    var secrets = [];
    return {
        text: text.replace(SECRET_LINE, function(line, prefix) {
            secrets.push(line);
            return prefix + "[••••" + secrets.length + "]";
        }),
        secrets: secrets
    };
}

function unmaskConfig(text, secrets) {
    return text.replace(/^[ \t]*(?:passwd|snmp[ \t]+community|dot1x[ \t]+secret)[ \t]+\[••••(\d+)\][ \t]*$/gim,
        function(line, number) { return secrets[Number(number) - 1] || line; });
}

var configSecrets = [];
function setConfigText(text) {
    var masked = maskConfig(text);
    configSecrets = masked.secrets;
    $("cfgedit").value = masked.text;
}

function cfgReload() {
    return getText("/config").then(function(x) {
        x = x.replace(/\0[\s\S]*$/, "");
        setConfigText(x);
        cfgBytes();
        cfgParseKnown(x);
    }).catch(function() {});
}

function cfgLongLine(v) {
    var ls = v.split("\n");
    for (var i = 0; i < ls.length; i++) {
        var n = new Blob([ls[i]]).size;
        if (n > 126) return {
            n: i + 1,
            m: n
        };
    }
    return null;
}

function cfgBytes() {
    var v = unmaskConfig($("cfgedit").value, configSecrets),
        n = new Blob([v]).size;
    var el = $("cfgbytes");
    el.textContent = n + " / 4095 " + t("sy_bytes");
    el.style.color = (n > 4095 || cfgLongLine(v)) ? "var(--bad)" : "";
    return n;
}
$("cfgedit").addEventListener("input", cfgBytes);
$("cfgreload").addEventListener("click", cfgReload);
$("cfgwrite").addEventListener("click", function() {
    writeConfig(unmaskConfig($("cfgedit").value, configSecrets), t("cw_title"));
});

$("cfgbackup").addEventListener("click", async function() {
    this.disabled = true;
    try {
        var response = await api("/config", undefined, true);
        if (!response.ok) throw new Error(t("feature_load_error"));
        var now = new Date();
        var parts = [now.getMonth() + 1, now.getDate(), now.getHours(), now.getMinutes(), now.getSeconds()]
            .map(function(value) { return String(value).padStart(2, "0"); });
        var host = (S.info.hostname || location.hostname).replace(/[<>:"/\\|?*\x00-\x1f]/g, "_");
        var stamp = now.getFullYear() + parts[0] + parts[1] + "-" + parts.slice(2).join("");
        var url = URL.createObjectURL(response.body);
        var link = h("a", { href: url, download: "rtlplayground-" + host + "-" + stamp + ".txt" });
        document.body.appendChild(link);
        link.click();
        link.remove();
        setTimeout(function() { URL.revokeObjectURL(url); }, 1000);
    } catch (error) {
        toast(error.message, "err");
    } finally {
        this.disabled = false;
    }
});

$("cfgimport").addEventListener("click", function() { $("cfgfile").click(); });
$("cfgfile").addEventListener("change", async function() {
    var file = this.files[0];
    this.value = "";
    if (!file) return;
    if (file.size > 4095) {
        toast(t("cw_toolarge"), "err");
        return;
    }
    try {
        var config = new TextDecoder("utf-8", { fatal: true }).decode(await file.arrayBuffer());
        if (!config.trim() || config.includes("\0")) throw new Error();
        writeConfig(config, t("cw_title"));
    } catch (_) {
        toast(t("sy_cfg_bad_file"), "err");
    }
});

function tzText(m) {
    var a = Math.abs(m);
    return (m < 0 ? "-" : "+") + String(Math.floor(a / 60)).padStart(2, "0") + ":" + String(a % 60).padStart(2, "0")
}

var ntpApplied = [];

function ntpLoad(reload) {
    return api("/cmd", {
        method: "POST",
        body: "ntp"
    }).then(function(r) {
        var m = r.body.match(/NTP (on|off), server (\S*), address ([\d.]+), interval (\d+) min, timezone ([+-]\d\d:\d\d), dst (\w+)/);
        if (!m) return;
        ntpApplied = ["ntp server " + m[2], "ntp interval " + m[4],
            "ntp timezone " + m[5], "ntp dst " + m[6], "ntp " + m[1]];
        if (reload) delete $("sy-ntpcard").dataset.dirty;
        if ($("sy-ntpcard").dataset.dirty) return;
        $("sy-ntp").checked = m[1] === "on";
        $("sy-ntpsrv").value = m[2];
        $("sy-ntpint").value = m[4];
        var zone = $("sy-tz");
        if (!Array.from(zone.options).some(function(option) { return option.value === m[5]; }))
            zone.appendChild(h("option", { value: m[5], text: "UTC" + m[5] }));
        zone.value = m[5];
        $("sy-dst").value = m[6];
    }).then(pollInfo).catch(function() {});
}
[-720, -660, -600, -570, -540, -480, -420, -360, -300, -240, -210, -180, -120, -60, 0, 60, 120, 180, 210, 240, 270, 300, 330, 345,
    360, 390, 420, 480, 525, 540, 570, 600, 630, 660, 720, 765, 780, 840
].forEach(function(z) {
    $("sy-tz").appendChild(h("option", {
        value: tzText(z),
        text: "UTC" + tzText(z)
    }));
});
["change", "input"].forEach(function(ev) {
    $("sy-ntpcard").addEventListener(ev, function() {
        this.dataset.dirty = "1"
    })
});
$("sy-ntpapply").addEventListener("click", function() {
    var apply = this;
    var srv = $("sy-ntpsrv").value.trim(),
        iv = $("sy-ntpint").valueAsNumber;
    if (!/^[A-Za-z0-9.-]{1,47}$/.test(srv)) {
        toast(t("sy_ntp_err"), "err");
        return;
    }
    if (!Number.isInteger(iv) || iv < 1 || iv > 1440) {
        toast(t("sy_ntpint_err"), "err");
        return;
    }
    var enabled = $("sy-ntp").checked;
    var commands = ["ntp server " + srv, "ntp interval " + iv, "ntp timezone " + $("sy-tz").value, "ntp dst " + $("sy-dst").value]
        .filter(function(command) { return !ntpApplied.includes(command); });
    if (!enabled && ntpApplied.includes("ntp on")) commands.unshift("ntp off");
    if (enabled && !ntpApplied.includes("ntp on")) commands.push("ntp on");
    delete $("sy-ntpcard").dataset.dirty;
    if (!commands.length) return;
    apply.disabled = true;
    postCmds(commands).catch(function() {}).then(ntpLoad).finally(function() {
        apply.disabled = false;
    });
});
$("sy-ntprefresh").addEventListener("click", function() { ntpLoad(true); });
$("sy-browser-sync").addEventListener("click", function() {
    var button = this;
    button.disabled = true;
    postCmd("time set " + Math.floor(Date.now() / 1000), true).then(function() {
        toast(t("sy_browser_synced"), "ok");
        return ntpLoad();
    }).catch(function(error) {
        toast(error.message, "err");
    }).finally(function() {
        button.disabled = false;
    });
});
function snmpManager(status) {
    var prefix = status.slice(6).reduce(function(bits, octet) {
        return bits + octet.toString(2).replace(/0/g, "").length;
    }, 0);
    return prefix ? status.slice(2, 6).join(".") + "/" + prefix : "";
}

function renderSnmp() {
    var status = S.info.snmp;
    $("sy-snmp").hidden = !Array.isArray(status);
    if (!Array.isArray(status)) return;
    $("sy-snmp-toggle").checked = !!status[0];
    $("sy-snmp-enabled").textContent = t(status[0] ? "snmp_enabled" : "snmp_disabled");
    $("sy-snmp-manager").value = snmpManager(status);
    $("sy-snmp-community").textContent = t(status[1] ? "snmp_community_set" : "snmp_community_unset");
}

async function refreshSnmp() {
    await pollInfo();
    renderSnmp();
}

$("sy-snmp-refresh").addEventListener("click", function() {
    refreshSnmp().catch(function(error) { toast(error.message, "err"); });
});
$("sy-snmp-apply").addEventListener("click", async function() {
    var status = S.info.snmp, manager = $("sy-snmp-manager").value.trim(),
        community = $("sy-snmp-secret").value, enabled = $("sy-snmp-toggle").checked;
    var fields = manager.split("/");
    if ((manager || enabled) && (fields.length !== 2 || !unicastIp(fields[0]) ||
        !/^([1-9]|[12][0-9]|3[0-2])$/.test(fields[1]))) {
        toast(t("snmp_invalid_manager"), "err");
        return;
    }
    if ((community && !/^[!-~]{1,32}$/.test(community)) || (enabled && !community && !status[1])) {
        toast(t("snmp_invalid_community"), "err");
        return;
    }
    var current = snmpManager(status);
    var configure = community || (manager && manager !== current);
    var commands = [];
    if (status[0] && (configure || !enabled)) commands.push("snmp off");
    if (manager && manager !== current) commands.push("snmp manager " + manager);
    if (community) commands.push("snmp community " + community);
    if (enabled && (configure || !status[0])) commands.push("snmp on");
    if (!commands.length) return;

    var apply = this;
    apply.disabled = $("saveBtn").disabled = true;
    try {
        await postCmds(commands, null);
        $("sy-snmp-secret").value = "";
    } catch (error) {
        toast(redactSecrets(error.message), "err");
    } finally {
        await refreshSnmp().catch(function(error) { toast(error.message, "err"); });
        apply.disabled = $("saveBtn").disabled = false;
    }
});

async function updateLeds(command) {
    var panel = $("led-panel"), ports = $("led-ports");
    panel.disabled = ports.disabled = true;
    try {
        if (command) await postCmd(command, true);
        var response = await postCmd("led", true);
        var status = /panel (on|off)\s+ports (on|off)/.exec(response.body);
        if (!status && !command) return;
        if (!status) throw new Error(t("feature_load_error"));
        panel.checked = status[1] === "on";
        ports.checked = panel.checked && status[2] === "on";
        panel.disabled = false;
        ports.disabled = !panel.checked;
    } catch (error) {
        toast(error.message, "err");
        if (command) await updateLeds();
    }
}

["panel", "ports"].forEach(function(name) {
    $("led-" + name).addEventListener("change", function() {
        updateLeds("led " + name + (this.checked ? " on" : " off"));
    });
});

tabHooks.system = {
    enter: function() {
        sysLoad();
        syslogLoad();
        ntpLoad();
        loadRebootSchedule();
        updateLeds();
        startClock();
    },
    leave: function() {
        stopClock();
    },
};

var CONF_OVERWRITE = [
    /^dhcpd\s+pool\b/, /^dhcpd\s+settings\b/,
    /^ip2\b/, /^mac\b/, /^led\s+(panel|ports)\b/,
    /^snmp\s+(manager|community)\b/, /^dot1x\s+(guest|server|secret)\b/,
    /^port\s+\d{1,2}\s+dot1x\s+(action|mab)\b/,
    /^ip\b/, /^gw\b/, /^netmask\b/, /^hostname\b/,
    /^syslog\s+ip\b/, /^syslog\s+port\b/, /^dns\s+server\b/, /^passwd\b/, /^session\b/,
    /^ntp\s+server\b/, /^ntp\s+interval\b/, /^ntp\s+timezone\b/, /^ntp\s+dst\b/,
    /^reboot\s+schedule\b/,
    /^vlan\s+\d{1,4}\s+mgmt$/, /^vlan\s+\d{1,4}(?!\s+mgmt\b)/,
    /^pvid\s+\d{1,2}\b/,
    /^port\s+\d{1,2}(?!\s+(name|lldp|dot1x)\b)/, /^port\s+\d{1,2}\s+name\b/,
    /^sfp\s+\d{1,2}\b/,
    /^mirror\b/,
    /^lag\s+\d\b/, /^laghash\s+\d\b/, /^isolate\s+\d{1,2}\b/,
    /^stp\s+(prio|hello|maxage|fwd|txhold|version|pathcost|bpdu)\b/,
    /^stp\s+(port\s+\d{1,2}|lag\s+[1-4])\s+(edge|cost|prio|guard|filter|p2p)\b/,
    /^l2\s+static\s+\d{1,2}\b/, /^wol\s+schedule\s+[1-8]\b/, /^l2\s+aging\b/,
    /^mld router\b/,
    /^mtu\s+\d{1,2}\b/, /^storm\s+\d{1,2}\s+(bcast|mcast|ucast|umcast)\b/,
    /^acl\s+\d{1,2}\b/, /^acl\s+(meter|field)\s+\d{1,2}\b/, /^acl\s+counter\s+\d{1,2}\s+(mode|width)\b/, /^acl\s+gpio\s+([0-3]|polarity)\b/, /^acl\s+default\b/, /^dhcp\s+snooping\s+trust\b/,
];
var CONF_TOGGLE = [/^(igmp|mld|snmp|dot1x)\s+(on|off)$/, /^(dhcpd|dhcp snooping)\s+(on|off)$/, /^(syslog)\s+(on|off)$/, /^(ntp)\s+(on|off)$/, /^(stp)\s+(on|off)$/, /^(lldp)\s+(on|off)$/, /^(poe port [1-8])\s+(on|off)$/, /^(stp\s+(port\s+\d{1,2}|lag\s+[1-4]))\s+(on|off)$/];

function mergeConf(base, texts) {
    var conf = base.slice();

    function drop(rx) {
        conf = conf.filter(function(c) {
            return !rx.test(c)
        })
    }
    texts.forEach(function(txt) {
        txt.split(/\r?\n/).forEach(function(line) {
            line = line.trim().replace(/\s+/g, " ");
            if (!line) return;
            var m;
            if ((m = line.match(/^l2 static (\d{1,2}) delete$/))) {
                drop(new RegExp("^l2 static " + m[1] + " "));
                return;
            }
            if ((m = line.match(/^wol schedule ([1-8]) delete$/))) {
                drop(new RegExp("^wol schedule " + m[1] + " "));
                return;
            }
            if ((m = line.match(/^vlan (\d{1,4}) d$/))) {
                var deletedVid = Number(m[1]);
                if (deletedVid !== 1) drop(new RegExp("^vlan 0*" + deletedVid + "( |$)"));
                drop(new RegExp("^igmp router 0*" + deletedVid + " "));
                return;
            }
            if ((m = line.match(/^igmp router (\d{1,4}) (delete|(?:[1-9] )*[1-9])$/))) {
                var vid = Number(m[1]);
                drop(new RegExp("^igmp router 0*" + vid + " "));
                if (m[2] !== "delete") conf.push("igmp router " + vid + " " + m[2]);
                return;
            }
            if (line === "mld router off") {
                drop(/^mld router /);
                return;
            }
            if ((m = line.match(/^lag (\d) d$/))) {
                drop(new RegExp("^lag(hash)? " + m[1] + "( |$)"));
                return;
            }
            if ((m = line.match(/^eee (on|off)(?: (\d{1,2}))?(?: (?:100m|1g|2g5))?$/))) {
                if (m[2]) drop(new RegExp("^eee (on|off) " + m[2] + "\\b"));
                else drop(/^eee /);
                conf.push(line);
                return;
            }
            if ((m = line.match(/^lag (\d) lacp off$/))) {
                drop(new RegExp("^lag " + m[1] + " lacp( |$)"));
                return;
            }
            if (line === "mirror off") {
                drop(/^mirror /);
                return;
            }
            if ((m = line.match(/^(port \d{1,2} lldp) (permit|block)$/))) {
                drop(new RegExp("^" + m[1] + " (permit|block)$"));
                conf.push(line);
                return;
            }
            if ((m = line.match(/^(port \d{1,2} dot1x) (off|auto|force-auth|force-unauth)$/))) {
                drop(new RegExp("^" + m[1] + " (off|auto|force-auth|force-unauth)$"));
                conf.push(line);
                return;
            }
            if (line === "ip dhcp") drop(/^(netmask|gw|dns server) /);
            if ((m = line.match(/^acl (\d{1,2}) off$/))) {
                var n = +m[1];
                do {
                    drop(new RegExp("^acl " + n + " "));
                    n++
                } while (conf.some(function(c) {
                    return c.indexOf("acl " + n + " and ") === 0
                }));
                return;
            }
            if (!isConfCmd(line)) return;
            if ((m = line.match(/^port (\d{1,2}) name$/))) {
                drop(new RegExp("^port " + m[1] + " name( |$)"));
                return;
            }
            if ((m = line.match(/^acl counter (\d{1,2}) /))) line = "acl counter " + ((+m[1]) & ~1) + line.slice(m[0].length - 1);
            if ((m = line.match(/^ingress (.+)$/))) {
                if (/^[tua]$/.test(m[1])) {
                    drop(/^ingress /);
                    conf.push(line);
                    return;
                }
                var ports = {},
                    order = [],
                    last = -1;
                conf.forEach(function(c, i) {
                    if (/^ingress [tua]$/.test(c)) last = i;
                });
                conf.forEach(function(c, i) {
                    var cm = c.match(/^ingress (.+)$/);
                    if (!cm || /^[tua]$/.test(cm[1]) || i < last) return;
                    cm[1].split(" ").forEach(function(tk) {
                        var n = tk.slice(0, -1);
                        if (!(n in ports)) order.push(n);
                        ports[n] = tk;
                    });
                });
                m[1].split(" ").forEach(function(tk) {
                    var n = tk.slice(0, -1);
                    if (!(n in ports)) order.push(n);
                    ports[n] = tk;
                });
                conf = conf.filter(function(c) {
                    var cm = c.match(/^ingress (.+)$/);
                    return !cm || /^[tua]$/.test(cm[1])
                });
                order.sort(function(a, b) {
                    return a - b
                });
                conf.push("ingress " + order.map(function(n) {
                    return ports[n]
                }).join(" "));
                return;
            }
            if ((m = line.match(/^bw (in|out) (\d{1,2}) (\S+)$/))) {
                var pre = "^bw " + m[1] + " " + m[2] + " ";
                if (m[1] === "out" || m[3] === "off") drop(new RegExp(pre));
                else if (m[3] === "drop" || m[3] === "fc") drop(new RegExp(pre + "(drop|fc)$"));
                else drop(new RegExp(pre + "(off|[0-9a-f]+)$"));
                conf.push(line);
                return;
            }
            for (var i = 0; i < CONF_TOGGLE.length; i++) {
                if ((m = line.match(CONF_TOGGLE[i]))) {
                    drop(new RegExp("^" + m[1] + " (on|off)$"));
                    break;
                }
            }
            var at = conf.length,
                mg = /^vlan \d{1,4} mgmt$/.test(line);
            for (var j = 0; j < CONF_OVERWRITE.length; j++) {
                var rx = CONF_OVERWRITE[j];
                if (rx.test(line)) {
                    var key = line.match(rx)[0];
                    conf = conf.filter(function(item, i) {
                        var hit = item === key || (mg && /^vlan \d{1,4} mgmt$/.test(item)) || (item.indexOf(key + " ") === 0 &&
                            !/\smgmt$/.test(item) && item.indexOf(key + " name ") !== 0 && item.indexOf(key + " lldp ") !== 0);
                        if (hit && i < at) at = i;
                        return !hit;
                    });
                    break;
                }
            }
            conf.splice(at, 0, line);
        });
    });
    var rules = conf.filter(function(c) {
            return /^acl \d{1,2} /.test(c)
        }).sort(function(a, b) {
            return a.split(" ")[1] - b.split(" ")[1]
        }),
        k = 0;
    var dhcpd = conf.filter(function(c) { return /^dhcpd (pool|settings|on|off)\b/.test(c); });
    dhcpd = dhcpd.filter(function(c) { return !/^dhcpd (on|off)$/.test(c); })
        .concat(dhcpd.filter(function(c) { return /^dhcpd (on|off)$/.test(c); }));
    var igmpRouters = conf.filter(function(c) { return /^igmp router /.test(c); });
    return conf.filter(function(c) {
        return !/^(dhcpd (pool|settings|on|off)\b|igmp router )/.test(c);
    }).map(function(c) {
        return /^acl \d{1,2} /.test(c) ? rules[k++] : c
    }).concat(igmpRouters, dhcpd);
}

function writeConfig(txt, title, savedLog, reboot) {
    var info = h("p", {
            class: "small mut"
        }),
        warn = h("p", {
            class: "small"
        });
    var ed = h("textarea", {
        class: "cfg",
        spellcheck: "false",
        placeholder: t("cw_empty"),
        style: "min-height:45vh"
    });
    var masked = maskConfig(txt.replace(/\r\n/g, "\n"));
    ed.value = masked.text;
    var ok = h("button", {
        class: "ctl pri",
        text: t("sy_write"),
        onclick: function() {
            closeModal();
            doWriteConfig(cfgText(unmaskConfig(ed.value, masked.secrets)), savedLog, reboot)
        }
    });

    function refresh() {
        var v = cfgText(unmaskConfig(ed.value, masked.secrets)),
            bytes = new Blob([v]).size,
            long = cfgLongLine(v);
        var unknown = v.split("\n").filter(function(l) {
            return l.trim() && !isConfCmd(l.trim().replace(/\s+/g, " "))
        });
        info.textContent = t("cw_info", {
            n: bytes
        });
        ok.disabled = bytes > 4095 || !!long;
        warn.style.color = ok.disabled ? "var(--bad)" : "var(--warn)";
        warn.textContent = bytes > 4095 ? t("cw_toolarge") : long ? t("cw_longline", long) : (unknown.length ? t("cw_unknown") + redactSecrets(unknown.join("\n")).replaceAll("\n", " | ") : "");
    }
    ed.addEventListener("input", refresh);
    refresh();
    var fields = [info, warn, ed];
    if (reboot) fields.unshift(h("p", {class: "small", text: t("sy_network_reboot")}));
    modal(title, h("div", null, fields), [h("button", {
        class: "ctl",
        text: t("c_cancel"),
        onclick: closeModal
    }), ok]);
}

function cfgText(txt) {
    txt = txt.replace(/\r\n/g, "\n");
    return txt && txt.slice(-1) !== "\n" ? txt + "\n" : txt;
}

function readPendingChanges() {
    return getText("/cmd_log").then(configLog);
}

function showPendingChanges(log) {
    var body = h("div", null, [h("p", {
        class: "small mut",
        text: t(log ? "changes_note" : "changes_empty")
    })]);
    if (log) body.appendChild(h("pre", {
        class: "cfg",
        style: "margin-top:10px",
        text: redactSecrets(log)
    }));
    var discard = h("button", {
        class: "ctl danger",
        text: t("changes_reboot"),
        onclick: function() {
            discard.disabled = true;
            readPendingChanges().then(function(latest) {
                if (!discard.isConnected || !$("mback").classList.contains("show")) return;
                if (latest !== log) {
                    showPendingChanges(latest);
                    toast(t("changes_updated"), "warn");
                    return;
                }
                return rebootSwitch().then(closeModal);
            }).catch(function(error) {
                toast(error.message, "err");
            }).finally(function() {
                discard.disabled = !log;
            });
        }
    });
    discard.disabled = !log;
    modal(t("hdr_dirty"), body, [h("button", {
        class: "ctl",
        text: t("c_close"),
        onclick: closeModal
    }), discard]);
}

$("dirty").addEventListener("click", function() {
    var button = this;
    button.disabled = true;
    readPendingChanges().then(showPendingChanges).catch(function(error) {
        toast(error.message, "err");
    }).finally(function() {
        button.disabled = false;
    });
});

function doWriteConfig(txt, savedLog, reboot) {
    var form = new FormData();
    form.append("configuration", new Blob([txt], {
        type: "application/octet-stream"
    }), "config.txt");
    toast(t("cw_writing"));
    api("/config", {
        method: "POST",
        body: form
    }).then(function(r) {
        if (!r.ok) throw new Error(t("cw_failed", {
            n: r.status
        }));
        return getText("/config");
    }).then(function(back) {
        back = back.replace(/\0[\s\S]*$/, "").replace(/\r\n/g, "\n");
        if (back !== txt) throw new Error(t("cw_verify_fail"));
        if (savedLog === undefined) return true;
        return readPendingChanges().then(function(log) {
            if (log !== savedLog) return false;
            return api("/cmd_log_clear").then(function(response) {
                return response.ok;
            });
        }).catch(function() {
            return false;
        });
    }).then(function(cleared) {
        if (savedLog !== undefined) setDirty(!cleared);
        setConfigText(txt);
        cfgBytes();
        cfgParseKnown(txt);
        toast(t(cleared ? "cw_saved" : "cw_log_pending"), cleared ? "ok" : "warn");
        if (reboot && cleared) return rebootSwitch();
    }).catch(function(e) {
        toast(e.message || String(e), "err")
    });
}
function saveRunningConfig(network, mac) {
    toast(t("cw_collect"));
    Promise.all([getText("/config"), readPendingChanges(), api("/snmp_config")]).then(function(results) {
        var lines = results[0].replace(/\0[\s\S]*$/, "").split(/\r?\n/).map(function(line) {
            return line.trim().replace(/\s+/g, " ");
        }).filter(Boolean);
        var savedLog = results[1];
        var merged = mergeConf(lines, [savedLog].concat(network || []));
        var snmpResponse = results[2];
        if (snmpResponse.ok) {
            merged = merged.filter(function(line) { return !/^snmp\b/.test(line); });
            var snmp = snmpResponse.body.trim();
            if (snmp && snmp !== "snmp off") merged = merged.concat(snmp.split(/\r?\n/));
        } else if (snmpResponse.status !== 404 || Array.isArray(S.info.snmp)) {
            throw new Error("/snmp_config " + snmpResponse.status);
        }
        if (mac !== undefined) {
            merged = merged.filter(function(line) { return !/^mac\b/.test(line); });
            if (mac) merged.push("mac " + mac);
        }
        writeConfig(merged.join("\n"), t(network ? "sy_net_q" : "cw_save_title"), savedLog, !!network);
    }).catch(function(error) {
        toast(error.message, "err");
    });
}
$("saveBtn").addEventListener("click", function() { saveRunningConfig(); });
$("logout-form").addEventListener("submit", async function(event) {
    event.preventDefault();
    var button = this.querySelector("button");
    button.disabled = true;
    try {
        // Let the request queue finish the POST before opening a new page.
        var response = await api("/logout", {method: "POST", redirect: "manual"});
        if (response.status !== 0) throw new Error(t("feature_load_error"));
        location.replace("/login.html");
    } catch (error) {
        button.disabled = false;
        toast(error.message, "err");
    }
});

var fwBuf = null,
    fwOther = false;
// Check the PCB name embedded in the image. Older firmware only reports hw_ver.
function fwBoardName() {
    return S.info.pcb_ver || S.info.hw_ver;
}
function fwForThisSwitch(u) {
    var name = fwBoardName();
    if (!name) return true;
    var n = [];
    for (var i = 0; i < name.length; i++) n.push(name.charCodeAt(i) & 0xff);
    n.push(0);
    outer: for (var p = 0; p <= u.length - n.length; p++) {
        for (var k = 0; k < n.length; k++)
            if (u[p + k] !== n[k]) continue outer;
        return true;
    }
    return false;
}
$("fwfile").addEventListener("change", function() {
    var f = this.files[0];
    fwBuf = null;
    fwOther = false;
    $("fwup").disabled = true;
    $("fwinfo").textContent = "";
    if (!f) return;
    var info = $("fwinfo");
    info.textContent = t("fw_checking", {
        f: f.name,
        n: f.size
    });
    f.arrayBuffer().then(function(buf) {
        var u = new Uint8Array(buf),
            msg = null;
        if (u.length !== 524288) msg = t("fw_size_err", {
            n: u.length
        });
        else if (u[0] !== 0x00 || u[1] !== 0x40 || u[2] !== 0x02) msg = t("fw_magic_err");
        else {
            var crc = 0;
            for (var i = 0; i < u.length; i++) {
                crc ^= u[i];
                for (var b = 0; b < 8; b++) crc = (crc & 1) ? ((crc >>> 1) ^ 0xA001) : (crc >>> 1);
            }
            if (crc !== 0xB001) msg = t("fw_crc_err");
        }
        if (msg) {
            info.innerHTML = '<span style="color:var(--bad)">\u2715 ' + esc(msg) + "</span>";
            return;
        }
        fwBuf = f;
        fwOther = !fwForThisSwitch(u);
        info.innerHTML = '<span style="color:var(--ok)">\u2713 ' + esc(t("fw_valid")) + "</span>" +
            (fwOther ? '<br><span style="color:var(--warn)">\u26a0 ' + esc(t("fw_other", {
                m: fwBoardName()
            })) + "</span>" : "");
        $("fwup").disabled = false;
    });
});
$("fwup").addEventListener("click", function() {
    if (!fwBuf || fwUpdating) return;
    confirmModal(t("fw_q"), (fwOther ? t("fw_other", {
        m: fwBoardName()
    }) + " " : "") + t("fw_d"), function() {
        var form = new FormData();
        form.append("uploadedfile", fwBuf, fwBuf.name);
        var xhr = new XMLHttpRequest();
        var prog = $("fwprog"),
            st = $("fwstat");
        var sent = false,
            settled = false,
            t0 = Date.now(),
            pct = 0;
        prog.style.display = "";
        prog.value = 0;
        fwUpdating = true;
        $("fwfile").disabled = true;
        $("fwup").disabled = true;

        function settle(fn) {
            if (settled) return;
            settled = true;
            clearInterval(tick);
            prog.style.display = "none";
            fn();
        }
        var tick = setInterval(function() {
            var s = Math.round((Date.now() - t0) / 1000);
            st.textContent = sent ? t("fw_finishing", {
                s: s
            }) : t("fw_uploading", {
                p: pct,
                s: s
            });
        }, 500);
        st.textContent = t("fw_uploading", {
            p: 0,
            s: 0
        });
        xhr.upload.onprogress = function(e) {
            if (e.lengthComputable) {
                pct = Math.round(100 * e.loaded / e.total);
                prog.value = pct;
            }
        };
        xhr.upload.onload = function() {
            sent = true;
            prog.removeAttribute("value");
        };
        xhr.onload = function() {
            settle(function() {
                if (xhr.status === 200) {
                    st.textContent = t("fw_verified");
                    fwSettle(st, true);
                } else {
                    var why = (xhr.responseText || "").trim().split("\n")[0];
                    st.textContent = "\u2715 " + t("fw_rejected") + " (HTTP " + xhr.status + (why ? ": " + why : "") + ")";
                    fwRetry();
                }
            })
        };
        xhr.onerror = function() {
            settle(function() {
                if (!sent) {
                    st.textContent = t("fw_lost");
                    fwRetry();
                    return;
                }
                fwSettle(st, false);
            })
        };
        xhr.open("POST", "/upload");
        _q.then(function() { xhr.send(form); });
    });
});

function fwRetry() {
    fwUpdating = false;
    fwCheck();
    $("fwup").disabled = !fwBuf || $("fwfile").disabled;
}

/* knownGood: the firmware answered 200, so an early reply only means the
 * reset is still pending. Without a verdict an early reply means no reboot
 * happened, i.e. the image was rejected. Raw fetch: a 401 from the fresh
 * boot still counts as "the switch is back". */
function fwSettle(st, knownGood) {
    var waited = AUTO_REFRESH_MS,
        down = false;

    function probe() {
        var ctl = ("AbortController" in window) ? new AbortController() : null;
        var to = setTimeout(function() {
            if (ctl) ctl.abort()
        }, 2500);
        fetch("/information.json", {
            signal: ctl ? ctl.signal : undefined,
            cache: "no-store"
        }).then(function() {
            clearTimeout(to);
            if (!down && waited <= 9000) {
                if (!knownGood) {
                    st.textContent = "\u2715 " + t("fw_noreboot");
                    fwRetry();
                    return;
                }
                waited += AUTO_REFRESH_MS;
                setTimeout(probe, AUTO_REFRESH_MS);
                return;
            }
            st.replaceChildren(document.createTextNode(t("fw_applied") + " \u2713 "),
                h("a", { href: "/login.html", text: t("fw_login") }));
            modal(t("fw_done_t"), h("p", {
                    text: t("fw_done")
                }),
                [h("button", {
                    class: "ctl pri",
                    text: t("fw_login"),
                    onclick: function() {
                        location.href = "/login.html"
                    }
                })]);
        }, function() {
            clearTimeout(to);
            down = true;
            waited += AUTO_REFRESH_MS;
            st.textContent = t("fw_rebooting");
            if (waited > 150000) {
                st.textContent = t("fw_timeout");
                fwRetry();
                return;
            }
            setTimeout(probe, AUTO_REFRESH_MS);
        });
    }
    setTimeout(probe, AUTO_REFRESH_MS);
}
function fwCheck() {
    var supported = /^\d+\s*MB$/i.test((S.info.flash_size || "").trim());
    $("fwfile").disabled = fwUpdating || !supported;
    if (!supported) {
        $("fwinfo").innerHTML = '<span style="color:var(--bad)">\u2715 ' + t("fw_toosmall") + "</span>";
        $("fwup").disabled = true;
    }
}
function wolTarget(macInput, vlanInput) {
    var mac = macInput.value.trim().toLowerCase();
    var vlan = vlanInput.value;
    if (!/^([0-9a-f]{2}[:-]){5}[0-9a-f]{2}$/.test(mac)) {
        toast(t("wol_mac_err"), "err");
        return;
    }
    mac = mac.replace(/-/g, ":");
    if ((parseInt(mac.slice(0, 2), 16) & 1) || mac === "00:00:00:00:00:00") {
        toast(t("wol_unicast_err"), "err");
        return;
    }
    if (vlanInput.validity.badInput || (vlan !== "" &&
        (!/^\d{1,4}$/.test(vlan) || +vlan > 4094))) {
        toast(t("wol_vlan_err"), "err");
        return;
    }
    return {mac: mac, vlan: vlan === "" ? "auto" : String(+vlan)};
}

function wolSend(macInput, vlanInput) {
    var target = wolTarget(macInput, vlanInput);
    if (!target) return;
    var cmd = "wol " + target.mac;
    if (target.vlan !== "auto") cmd += " " + target.vlan;
    return postCmd(cmd, true).then(function() {
        toast(t("wol_sent"), "ok");
    }).catch(function(error) {
        toast(error.message, "err");
    });
}

var wolRows = $("wol-hosts").tBodies[0];
var wolHostLimit = 8;
var wolHostsLoaded = false;
var wolHostsLoading = false;

function wolAddRow(slot, host) {
    var row = wolRows.insertRow();
    row.dataset.slot = slot;
    var name = h("input", {class: "in", maxlength: "31", "aria-label": t("c_name")});
    var mac = h("input", {class: "in mono", maxlength: "17", spellcheck: "false",
        placeholder: t("wol_mac_p"), "aria-label": t("wol_mac")});
    var time = h("input", {class: "in", type: "time", "aria-label": t("wol_daily")});
    var vlan = h("input", {class: "in sm", type: "number", min: "0", max: "4094",
        placeholder: t("wol_vlan_p"), "aria-label": t("wol_vlan")});
    var saved = Boolean(host);
    if (saved) {
        name.value = host.name;
        mac.value = host.mac;
        time.value = host.time;
        vlan.value = host.vlan;
    }
    [name, mac, vlan, time].forEach(function(input) {
        row.insertCell().appendChild(input);
    });
    var apply = h("button", {class: "ctl", text: t("c_apply")});
    var remove = h("button", {class: "ctl", text: t("c_delete")});
    var wake = h("button", {class: "ctl pri", text: t("wol_wake")});
    var actions = row.insertCell();
    actions.className = "row-actions";
    actions.appendChild(h("span", {class: "actions"}, [apply, remove, wake]));
    function change(cmd, done) {
        apply.disabled = remove.disabled = true;
        postCmd(cmd).then(done).catch(function() {}).finally(function() {
            apply.disabled = remove.disabled = false;
        });
    }
    apply.addEventListener("click", function() {
        var target = wolTarget(mac, vlan);
        if (!target) return;
        var bytes = new TextEncoder().encode(name.value.trim());
        if (!bytes.length || bytes.length > 31) {
            toast(t("wol_name_err"), "err");
            return;
        }
        if (!time.reportValidity()) return;
        var parts = time.value.split(":");
        var minute = time.value ? +parts[0] * 60 + +parts[1] : "off";
        var hex = Array.from(bytes, function(byte) { return byte.toString(16).padStart(2, "0"); }).join("");
        change("wol schedule " + slot + " " + minute + " " + target.mac + " " + target.vlan + " " + hex, function() {
            saved = true;
        });
    });
    remove.addEventListener("click", function() {
        function removeRow() {
            row.remove();
            $("wol-add").disabled = false;
        }
        if (saved) change("wol schedule " + slot + " delete", removeRow);
        else removeRow();
    });
    wake.addEventListener("click", function() { wolSend(mac, vlan); });
    $("wol-add").disabled = wolRows.rows.length >= wolHostLimit;
    if (!host) name.focus();
}

$("wol-add").addEventListener("click", function() {
    var slots = Array.from(wolRows.rows, function(row) { return +row.dataset.slot; });
    for (var slot = 1; slot <= wolHostLimit; slot++) {
        if (slots.indexOf(slot) < 0) {
            wolAddRow(slot);
            return;
        }
    }
});

function wolLoad() {
    if (wolHostsLoaded || wolHostsLoading) return;
    wolHostsLoading = true;
    postCmd("wol schedule", true).then(function(r) {
        if (!/^Wake-on-LAN schedules$/m.test(r.body)) throw new Error(t("wol_load_err"));
        $("wol-status").textContent = "";
        $("wol-add").disabled = false;
        r.body.split("\n").forEach(function(line) {
            var m = line.match(/^wol schedule (\d+) (off|\d+) ([\da-f:]+) (auto|\d+) ([\da-f]+)$/i);
            if (!m) return;
            var bytes = Uint8Array.from(m[5].match(/../g), function(byte) { return parseInt(byte, 16); });
            var time = m[2] === "off" ? "" :
                String(Math.floor(+m[2] / 60)).padStart(2, "0") + ":" + String(+m[2] % 60).padStart(2, "0");
            wolAddRow(+m[1], {name: new TextDecoder().decode(bytes), time: time, mac: m[3], vlan: m[4] === "auto" ? "" : m[4]});
        });
        wolHostsLoaded = true;
    }).catch(function() {
        $("wol-status").textContent = t("wol_load_err");
    }).finally(function() {
        wolHostsLoading = false;
    });
}

var pingPoller = new Poller(pingRefresh),
    pingGeneration = 0, pingActive = false, pingRequest = false;
var pingLabels = ["ping_idle", "ping_resolving", "ping_running", "ping_done",
    "ping_stopped", "ping_dns_failed", "ping_unreachable"];

function pingButtons() {
    $("ping-start").disabled = pingActive || pingRequest;
    $("ping-stop").disabled = !pingActive || pingRequest;
}

function pingRefresh() {
    var generation = ++pingGeneration;
    return getJSON("/ping.json").then(function(result) {
        if (generation !== pingGeneration) return;
        pingActive = result.status === 1 || result.status === 2;
        $("ping-status").textContent = t(pingLabels[result.status]);
        setPacketCount($("ping-sent"), result.sent);
        setPacketCount($("ping-received"), result.received);
        var settled = result.received + result.lost;
        $("ping-loss").textContent = (settled ? Math.round(100 * result.lost / settled) : 0) + "%";
        ["min", "max", "avg"].forEach(function(key) {
            $("ping-" + key).textContent = result.received ? result[key] + " ms" : "-";
        });
        pingButtons();
        if (!pingActive) pingPoller.stop();
    }).catch(function() {
        if (generation !== pingGeneration) return;
        $("ping-status").textContent = t("ping_read_failed");
    });
}

function pingCommand(cmd) {
    if (pingRequest) return;
    pingPoller.stop();
    ++pingGeneration;
    pingRequest = true;
    pingButtons();
    postCmd(cmd, true).catch(function(error) {
        toast(error.message, "err");
    }).then(function() {
        pingRequest = false;
        pingButtons();
        if (curTab === "tools") pingPoller.start();
    });
}

$("ping-form").addEventListener("submit", function(event) {
    event.preventDefault();
    var target = $("ping-target").value.trim();
    var type = $("ping-type").value;
    var count = $("ping-count").valueAsNumber;
    var valid = type === "ip" ?
        /^\d{1,3}(?:\.\d{1,3}){3}$/.test(target) &&
            target.split(".").every(function(part) { return Number(part) <= 255; }) :
        /^[a-z0-9](?:[a-z0-9-]*[a-z0-9])?(?:\.[a-z0-9](?:[a-z0-9-]*[a-z0-9])?)*\.?$/i.test(target);
    if (!valid || target.length > 47) {
        toast(t("ping_invalid"), "err");
        return;
    }
    if (!pingActive && Number.isInteger(count) && count >= 1 && count <= 65535)
        pingCommand("ping " + type + " " + target + " " + count);
});

$("ping-stop").addEventListener("click", function() { pingCommand("ping stop"); });
var cablePoller = new Poller(cableRefresh),
    cableGeneration = 0, cableRequest = false;
var cableLabels = ["cable_unknown", "cable_ok", "cable_open", "cable_short", "cable_cross", "cable_mismatch"];

function cableRefresh() {
    var generation = ++cableGeneration;
    return getJSON("/cabletest.json").then(function(result) {
        if (generation !== cableGeneration) return;
        var select = $("cable-port"), selected = Number(select.value);
        var running = result.state === "running";
        select.replaceChildren();
        result.supported.slice().sort(function(a, b) { return a - b; }).forEach(function(port) {
            select.appendChild(h("option", {value: port, text: String(port)}));
        });
        if (result.supported.includes(selected)) select.value = selected;
        else if (result.supported.includes(result.port)) select.value = result.port;
        select.disabled = $("cable-start").disabled = running || cableRequest || !result.supported.length;
        $("cable-status").textContent = t(result.supported.length ? "cable_" + result.state : "cable_no_ports",
            {port: result.port});
        $("cable-results").hidden = result.state !== "done";
        $("cable-pairs").replaceChildren();
        result.pairs.forEach(function(pair, i) {
            $("cable-pairs").appendChild(h("tr", null, [
                h("th", {scope: "row", text: String.fromCharCode(65 + i)}),
                h("td", {text: t(cableLabels[pair.status] || "cable_unknown")}),
                h("td", {text: pair.distance_dm === null ? "-" : (pair.distance_dm / 10).toFixed(1) + " m"})
            ]));
        });
        if (!running) cablePoller.stop();
    }).catch(function() {
        if (generation !== cableGeneration) return;
        $("cable-status").textContent = t("cable_read_error");
        $("cable-port").disabled = $("cable-start").disabled = true;
        $("cable-results").hidden = true;
    });
}

$("cable-start").addEventListener("click", function() {
    var port = Number($("cable-port").value);
    if (!Number.isInteger(port) || port < 1 || cableRequest) return;
    confirmModal(t("nav_cabletest"), t("cable_confirm"), function() {
        cableRequest = true;
        cablePoller.stop();
        ++cableGeneration;
        $("cable-port").disabled = $("cable-start").disabled = true;
        $("cable-results").hidden = true;
        $("cable-status").textContent = t("cable_running", {port: port});
        postCmd("port " + port + " cabletest", true).catch(function(error) {
            toast(error.message, "err");
        }).then(function() {
            cableRequest = false;
            if (curTab === "tools") cablePoller.start();
        });
    });
});
tabHooks.tools = {
    enter: function() {
        wolLoad();
        pingPoller.start();
        cablePoller.start();
    },
    leave: function() {
        pingPoller.stop();
        cablePoller.stop();
        ++pingGeneration;
        ++cableGeneration;
    }
};

window.addEventListener("hashchange", function() {
    var id = tabFromHash();
    if (id !== curTab || location.hash !== "#" + id) showTab(id);
});
(function() {
    pollInfo().catch(function() {});
    showTab(tabFromHash());
    readPendingChanges().then(function(log) {
        if (log) setDirty(true);
    }).catch(function() {});
})();
