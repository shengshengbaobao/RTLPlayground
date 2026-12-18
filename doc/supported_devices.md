# Supported Hardware

Check the PCB marking, wiring variant and Flash capacity before choosing a
[build target](machine_targets.md). Each product links to its board notes.
The table includes experimental profiles. Hardware coverage varies by unit
and firmware version.

- **Managed** describes the factory firmware. **Flash** is reported capacity in MiB.
  A dash indicates missing capacity information. Check replacement chips separately.
- **Ports** lists copper and SFP cages. Equal port counts can hide different wiring.
- **OEM** groups generic profiles and units without a confirmed brand. A model
  prefix such as ZX can appear under more than one brand.
- **Same silkscreen** — the HYWS and Lianguo 4+2 boards marked `2G5F4_10G2_V1.01`
  use different SFP and LED settings. Read the [wiring comparison](devices/2G5F4_10G2_V1.01.md).
- **Same case label** — check the PCB revision for HYWS SGT0108S, HORACO HC-SWTGW218AS,
  Hisource Hi-K0402WS, keepLINK KP-9000, Sirivision SR-S25G2206F and UGREEN CM754.

| Brand | Model | Managed | PCB and notes | Flash | Ports | MACHINE |
| --- | --- | --- | --- | --- | --- | --- |
| AMPCOM | WAM902-SWTG018AS | No | [PCB-SWTG018AS-A-V2.0.1_19649](devices/PCB-SWTG018AS-A-V2.0.1_19649.md) | 0.5M | 8 + 1 | `AMPCOM_WAM902_SWTG018AS` |
| AMPCOM | WAMJHJ-8125MNG | Yes | [PCB-SWTG018AS-A-V2.0.1_19649](devices/PCB-SWTG018AS-A-V2.0.1_19649.md) | 2M | 8 + 1 | `AMPCOM_WAMJHJ_8125MNG` |
| Binardat | 2G06-04210GSM | Yes | [20240111](devices/20240111.md) | 16M | 4 + 2 | `BINARDAT_2G06_04210GSM` |
| Davuaz | Da-K6501W | No | [PCB-K0501W-V2.0](devices/PCB-K0501W-V2.0.md) | — | 5 + 1 | `DAVUAZ_DA_K6501W` |
| DOTX | DX-1006N | No | [DX-1006N](devices/DX-1006N.md) | 0.5M | 5 + 1 | `DOTX_DX_1006N` |
| DOTX | DX-1009N | No | [PCB-SWTG118AS-V1.0-11430](devices/PCB-SWTG118AS-V1.0-11430.md) | 0.5M | 8 + 1 | `DOTX_DX_1009N` |
| EarthViewse | DQ-SH1204 | No | [PCB-K0402W-V2.0](devices/PCB-K0402W-V2.0.md) | — | 4 + 2 | `EARTHVIEWSE_DQ_SH1204` |
| FOXNEO | FNS-1200 | No | [PCB-K0402W-V3.0](devices/PCB-K0402W-V3.0.md) | 2M | 4 + 2 | `FOXNEO_FNS_1200` |
| FOXNEO | FNS-1200P | No | [PCB-K0402W-U13-V2.0](devices/PCB-K0402W-U13-V2.0.md) | 2M | 4 + 2 | `FOXNEO_FNS_1200P` |
| Goalake | IG108 | No | [PB-2132](devices/PB-2132.md) | 4M | 8 + 1 | `GOALAKE_IG108` |
| Goalake | IG204 | No | [PB-2131](devices/PB-2131.md) | 4M | 4 + 2 | `GOALAKE_IG204` |
| GoodTop | GT-ST018M | Yes | [PCB-SWTG018AS-A-V2.0.1_19649](devices/PCB-SWTG018AS-A-V2.0.1_19649.md) | 2M | 8 + 1 | `GOODTOP_GT_ST018M` |
| GoodTop | GT-ST024M | Yes | [PCB-SWTG024AS-A-V2.0.1_19650](devices/PCB-SWTG024AS-A-V2.0.1_19650.md) | 2M | 4 + 2 | `GOODTOP_GT_ST024M` |
| Guangnianwei | 7018-2.5G | No | [F7008-2.5GPOE-V1.2](devices/F7008-2.5GPOE-V1.2.md) | 8M | 8 + 1 | `GUANGNIANWEI_7018_2_5G` |
| Hasivo | S1100P-8GT-1SX-S | No | [S1100P-8GT-1SX-73N-S-V1.01](devices/S1100P-8GT-1SX-73N-S-V1.01.md) | 2M | 8 + 1 | `HASIVO_S1100P_8GT_1SX_S` |
| Hasivo | S1100WP-8GT-1SX-SE | Yes | [S1100W-8GT-1SX_SE_V1.05](devices/S1100W-8GT-1SX_SE_V1.05.md) | 2M | 8 + 1 | `HASIVO_S1100WP_8GT_1SX_SE` |
| Hasivo | S600W-4GT-2XGT-SE | Unknown | [S600W-4GT-2XGT-SE](devices/S600W-4GT-2XGT-SE.md) | — | 6 + 0 | `HASIVO_S600W_4GT_2XGT_SE` |
| Hasivo | S600WP-4GT-2XGT-SE | Yes | [RTL-4GT-2XGT-SE_V1.01](devices/RTL-4GT-2XGT-SE_V1.01.md) | 2M | 6 + 0 | `HASIVO_S600WP_4GT_2XGT_SE` |
| Hisource | Hi-K0402WS V2.0 | No | [PCB-K0402W-V2.0](devices/PCB-K0402W-V2.0.md) | 2M | 4 + 2 | `HISOURCE_HI_K0402WS_V2_0` |
| Hisource | Hi-K0402WS V3.0 | No | [PCB-K0402W-V3.0](devices/PCB-K0402W-V3.0.md) | — | 4 + 2 | `HISOURCE_HI_K0402WS_V3_0` |
| Hisource | Hi-K0501WS V1.0 | Unknown | [PCB-K0501W-V1.0](devices/PCB-K0501W-V1.0.md) | 2M | 5 + 1 | `HISOURCE_HI_K0501WS_V1_0` |
| Hisource | Hi-K0801WS | No | [PCB-K0801W-V2.0](devices/PCB-K0801W-V2.0.md) | — | 8 + 1 | `HISOURCE_HI_K0801WS` |
| HORACO | HC-SWTG124AS | Yes | [PCB-SWTG024AS-A-V2.0.1_19650](devices/PCB-SWTG024AS-A-V2.0.1_19650.md) | 2M | 4 + 2 | `HORACO_HC_SWTG124AS` |
| HORACO | HC-SWTG218AS | Yes | [PCB-SWTG018AS-A-V2.0.1_19649](devices/PCB-SWTG018AS-A-V2.0.1_19649.md) | 2M | 8 + 1 | `HORACO_HC_SWTG218AS` |
| HORACO | HC-SWTGW218AS V2.0 | Yes | [PCB-SWTG118AS-V2.0-16029](devices/PCB-SWTG118AS-V2.0-16029.md) | 2M | 8 + 1 | `HORACO_HC_SWTGW218AS_V2_0` |
| HORACO | HC-SWTGW218AS V2.0.1 | Yes | [PCB-SWTG018AS-A-V2.0.1_19649](devices/PCB-SWTG018AS-A-V2.0.1_19649.md) | — | 8 + 1 | `HORACO_HC_SWTGW218AS_V2_0_1` |
| HORACO | ZX-AFGW-SWTG218ANS-150 | Yes | [PCB-AFG-SWTG118ANS-V1.2-17459](devices/PCB-AFG-SWTG118ANS-V1.2-17459.md) | 2M | 8 + 1 | `HORACO_ZX_AFGW_SWTG218ANS_150` |
| HORACO | ZX-SG4T2 | No | [PCB-SWTG024AS-A-V2.0.1_19650 (UNMANAGED)](devices/PCB-SWTG024AS-A-V2.0.1_19650.md) | 0.5M | 4 + 2 | `HORACO_ZX_SG4T2` |
| HORACO | ZX-SWTG015AS | No | [PCB-SWTG115AS-V1.0-11639](devices/PCB-SWTG115AS-V1.0-11639.md) | 0.25M | 5 + 1 | `HORACO_ZX_SWTG015AS` |
| HORACO | ZX-SWTGW218AS | Yes | [PCB-SWTG118AS-V2.1-17462](devices/PCB-SWTG118AS-V2.1-17462.md) | 2M | 8 + 1 | `HORACO_ZX_SWTGW218AS` |
| HORACO | ZX310S-4T2XH | Yes | [PCB-SL310S-4T1T1X-V1.0.1-24107](devices/PCB-SL310S-4T1T1X-V1.0.1-24107.md) | 2M | 5 + 1 | `HORACO_ZX310S_4T2XH` |
| HORACO | ZX310S-4T2XT | Yes | [PCB-310S-4T2XT-V1.0.0_22273](devices/PCB-310S-4T2XT-V1.0.0_22273.md) | 2M | 6 + 0 | `HORACO_ZX310S_4T2XT` |
| Huoyee | IG204 | Yes | [PB-2131](devices/PB-2131.md) | 4M | 4 + 2 | `HUOYEE_IG204` |
| HYWS | SGT0108S V1.01 | No | [2G5F_20G_V1.01](devices/2G5F_20G_V1.01.md) | 0.5M / 4M | 8 + 1 | `HYWS_SGT0108S_V1_01` |
| HYWS | SGT0108S V1.03 | No | [2G5F_10G_V1.03](devices/2G5F_10G_V1.03.md) | — | 8 + 1 | `HYWS_SGT0108S_V1_03` |
| HYWS | SGT0204S | No | [2G5F4_10G2_V1.01](devices/2G5F4_10G2_V1.01.md) | 0.5M | 4 + 2 | `HYWS_SGT0204S` |
| iKuai | IK-S3009MT | Unknown | [IK-S3009MT](devices/IK-S3009MT.md) | 1M | 8 + 1 | `IKUAI_IK_S3009MT` |
| JOJOLINK | JL-MS206F-25G | Yes | [SR-S25G2206F-N-V1.2](devices/SR-S25G2206F-N-V1.2.md) | 2M | 4 + 2 | `JOJOLINK_JL_MS206F_25G` |
| keepLINK | KP-9000-4GHML | Yes | [2M-PCB79-4GH-V1.1](devices/2M-PCB79-4GH-V1.1.md) | 2M | 4 + 0 | `KEEPLINK_KP_9000_4GHML` |
| keepLINK | KP-9000-6XH-X | Unknown | [2M-PCB38-V1.1](devices/2M-PCB38-V1.1.md) | — | 5 + 1 | `KEEPLINK_KP_9000_6XH_X` |
| keepLINK | KP-9000-6XH-X2 V1.1 | No | [2M-PCB43-V1.1](devices/2M-PCB43-V1.1.md) | — | 4 + 2 | `KEEPLINK_KP_9000_6XH_X2_V1_1` |
| keepLINK | KP-9000-6XH-X2 V1.2 | No | [2M-PCB43-V1.2](devices/2M-PCB43-V1.2.md) | — | 4 + 2 | `KEEPLINK_KP_9000_6XH_X2_V1_2` |
| keepLINK | KP-9000-6XH-X2 V2.1 | No | [2M-PCB43-V2.1](devices/2M-PCB43-V2.1.md) | — | 4 + 2 | `KEEPLINK_KP_9000_6XH_X2_V2_1` |
| keepLINK | KP-9000-6XHML-X2 V1.1 | Yes | [2M-PCB43-V1.1](devices/2M-PCB43-V1.1.md) | — | 4 + 2 | `KEEPLINK_KP_9000_6XHML_X2_V1_1` |
| keepLINK | KP-9000-6XHML-X2 V1.2 | Yes | [2M-PCB43-V1.2](devices/2M-PCB43-V1.2.md) | — | 4 + 2 | `KEEPLINK_KP_9000_6XHML_X2_V1_2` |
| keepLINK | KP-9000-6XHML-X2 V2.1 | Yes | [2M-PCB43-V2.1](devices/2M-PCB43-V2.1.md) | — | 4 + 2 | `KEEPLINK_KP_9000_6XHML_X2_V2_1` |
| keepLINK | KP-9000-9XH-X | Unknown | [2M-PCB23-V2.0](devices/2M-PCB23-V2.0.md) | — | 8 + 1 | `KEEPLINK_KP_9000_9XH_X` |
| keepLINK | KP-9000-9XHML-X V2.2 | Yes | [2M-PCB23-V2.2](devices/2M-PCB23-V2.2.md) | 2M | 8 + 1 | `KEEPLINK_KP_9000_9XHML_X_V2_2` |
| keepLINK | KP-9000-9XHML-X V3.1 | Yes | [2M-PCB23-V3.1](devices/2M-PCB23-V3.1.md) | 2M | 8 + 1 | `KEEPLINK_KP_9000_9XHML_X_V3_1` |
| keepLINK | KP-9000-9XHML-X V3.2 | Yes | [2M-PCB23-V3.2](devices/2M-PCB23-V3.2.md) | 2M | 8 + 1 | `KEEPLINK_KP_9000_9XHML_X_V3_2` |
| keepLINK | KP-9000-9XHPML-X V1.1 | Yes | [2M-PCB51-ML-V1.1](devices/2M-PCB51-ML-V1.1.md) | 2M | 8 + 1 | `KEEPLINK_KP_9000_9XHPML_X_V1_1` |
| keepLINK | KP-9000-9XHPML-X V1.2 | Yes | [2M-PCB51-ML-V1.2](devices/2M-PCB51-ML-V1.2.md) | 2M | 8 + 1 | `KEEPLINK_KP_9000_9XHPML_X_V1_2` |
| keepLINK | KP-9000-9XHPML-X V3.1 | Yes | [2M-PCB23-V3.1](devices/2M-PCB23-V3.1.md) | — | 8 + 1 | `KEEPLINK_KP_9000_9XHPML_X_V3_1` |
| Lianguo | 2G5F4_10G2 V1.01 | No | [2G5F4_10G2_V1.01 (LOS51)](devices/2G5F4_10G2_V1.01.md#lianguo-profile) | 0.5M | 4 + 2 | `LIANGUO_2G5F4_10G2_V1_01` |
| Lianguo | LG-SG4T2 | Unknown | [PCB-SWTG024AS-A-V2.0.1_19650](devices/PCB-SWTG024AS-A-V2.0.1_19650.md) | — | 4 + 2 | `LIANGUO_LG_SG4T2` |
| Lianguo | LG-SG5T1 | No | [PCB-SWTG024AS-V2.0_16895](devices/PCB-SWTG024AS-V2.0_16895.md) | 0.5M | 5 + 1 | `LIANGUO_LG_SG5T1` |
| Lianguo | LG-SG5T1 (WEB) | Yes | [PCB-SWTG024AS-A-V2.0.1_19650 (1S1C)](devices/PCB-SWTG024AS-A-V2.0.1_19650.md) | 2M | 5 + 1 | `LIANGUO_LG_SG5T1_WEB` |
| Lianguo | LG-SG8T1 (WEB) | Yes | [SWTG018AS-A-V2.0](devices/SWTG018AS-A-V2.0.md) | — | 8 + 1 | `LIANGUO_LG_SG8T1_WEB` |
| Lianguo | ZX-SWTGW215AS | Yes | [PCB-SWTG115AS-V2.0-16030](devices/PCB-SWTG115AS-V2.0-16030.md) | 2M | 5 + 1 | `LIANGUO_ZX_SWTGW215AS` |
| Mercury | SE105M | No | [N10906](devices/N10906.md) | 0.5M | 5 + 0 | `MERCURY_SE105M` |
| Mercury | SE106 | Unknown | [2088500474](devices/2088500474.md) | 4M | 5 + 1 | `MERCURY_SE106` |
| Mercury | SE106 Pro V1.0 | Yes | [2088501190](devices/2088501190.md) | 4M | 4 + 2 | `MERCURY_SE106_PRO_V1_0` |
| Mercury | SE106 V2.0 | Unknown | [2088500793](devices/2088500793.md) | 4M | 5 + 1 | `MERCURY_SE106_V2_0` |
| Mercury | SE106P | Unknown | [2088500677](devices/2088500677.md) | 4M | 5 + 1 | `MERCURY_SE106P` |
| Mercury | SE109 Pro V1.0 | Unknown | [2088500906](devices/2088500906.md) | 4M | 8 + 1 | `MERCURY_SE109_PRO_V1_0` |
| MERCUSYS | MS108GS-M2 | No | [2030501262](devices/2030501262.md) | 2M | 8 + 0 | `MERCUSYS_MS108GS_M2` |
| MiMC | D4S2TX(P) | No | [PCB-K0402W-V3.0](devices/PCB-K0402W-V3.0.md) | — | 4 + 2 | `MIMC_D4S2TX_P` |
| MiMC | D8S1TX | No | [PCB-K0801W-V2.0](devices/PCB-K0801W-V2.0.md) | — | 8 + 1 | `MIMC_D8S1TX` |
| MokerLink | 2G040210GSM | Yes | [2M-PCB43-V1.1](devices/2M-PCB43-V1.1.md) | — | 4 + 2 | `MOKERLINK_2G040210GSM` |
| MokerLink | 2G05110GS | Unknown | [PCB-SWTG115AS-V1.0-11639](devices/PCB-SWTG115AS-V1.0-11639.md) | — | 5 + 1 | `MOKERLINK_2G05110GS` |
| MokerLink | 2G08110GSN | No | [PCB-SWTG018AS-A-V2.0.1_19649](devices/PCB-SWTG018AS-A-V2.0.1_19649.md) | 0.5M | 8 + 1 | `MOKERLINK_2G08110GSN` |
| MokerLink | POE-2G080110GS | No | [2M-PCB51-ML-V1.1 (UNMANAGED)](devices/2M-PCB51-ML-V1.1.md) | 4M | 8 + 1 | `MOKERLINK_POE_2G080110GS` |
| MokerLink | ZX-SWTGW218AS | Yes | [PCB-SWTG118AS-V2.0-16029](devices/PCB-SWTG118AS-V2.0-16029.md) | 2M | 8 + 1 | `MOKERLINK_ZX_SWTGW218AS` |
| NICGIGA | S25-0402-N | No | [SR-S25G2206F-N-V1.2](devices/SR-S25G2206F-N-V1.2.md) | 2M | 4 + 2 | `NICGIGA_S25_0402_N` |
| OEM | GRJ-4GT-2SX | Unknown | [GRJ-4GT-2SX](devices/GRJ-4GT-2SX.md) | — | 4 + 2 | `OEM_GRJ_4GT_2SX` |
| OEM | SWTG018AS-A V2.0.1 | Unknown | [PCB-SWTG018AS-A-V2.0.1_19649](devices/PCB-SWTG018AS-A-V2.0.1_19649.md) | — | 8 + 1 | `OEM_SWTG018AS_A_V2_0_1` |
| OEM | SWTG024AS V2.0 Managed | Yes | [PCB-SWTG024AS-V2.0-17452](devices/PCB-SWTG024AS-V2.0-17452.md) | — | 4 + 2 | `OEM_SWTG024AS_V2_0_MANAGED` |
| OEM | SWTG024AS V2.0 Unmanaged | No | [PCB-SWTG024AS-V2.0-17452 (UNMANAGED)](devices/PCB-SWTG024AS-V2.0-17452.md) | — | 4 + 2 | `OEM_SWTG024AS_V2_0_UNMANAGED` |
| OEM | SWTG024AS V2.1.0 | Yes | [PCB-SWTG024AS-V2.1.0_19023](devices/PCB-SWTG024AS-V2.1.0_19023.md) | — | 4 + 2 | `OEM_SWTG024AS_V2_1_0` |
| OEM | SWTG024AS-A V2.0.1 4C 2SFP | Yes | [PCB-SWTG024AS-A-V2.0.1_19650](devices/PCB-SWTG024AS-A-V2.0.1_19650.md) | — | 4 + 2 | `OEM_SWTG024AS_A_V2_0_1_4C_2SFP` |
| OEM | SWTG024AS-A V2.0.1 5C 1SFP | Yes | [PCB-SWTG024AS-A-V2.0.1_19650 (1S1C)](devices/PCB-SWTG024AS-A-V2.0.1_19650.md) | — | 5 + 1 | `OEM_SWTG024AS_A_V2_0_1_5C_1SFP` |
| OEM | ZX-SWTG018AS | No | [PCB-SWTG118AS-V1.0-11430](devices/PCB-SWTG118AS-V1.0-11430.md) | 0.25M | 8 + 1 | `OEM_ZX_SWTG018AS` |
| OEM | ZX-SWTG024AS | No | [PCB-SWTG024AS-V1.0-16584](devices/PCB-SWTG024AS-V1.0-16584.md) | 0.5M | 4 + 2 | `OEM_ZX_SWTG024AS` |
| POEPlus | S604GTP-2SX-SL | Yes | [RTL-4GT-2S+_V1.04](devices/RTL-4GT-2S+_V1.04.md) | 2M | 4 + 2 | `POEPLUS_S604GTP_2SX_SL` |
| RealHD | PSW8-25MG | Yes | [PCB-AFGW-SWTG218ANS_V2.0.2_23308](devices/PCB-AFGW-SWTG218ANS_V2.0.2_23308.md) | 2M | 8 + 1 | `REALHD_PSW8_25MG` |
| Ruiying | RY-4GT-2SX | No | [FG-4GT-2SX_V2.0](devices/FG-4GT-2SX_V2.0.md) | 4M | 4 + 2 | `RUIYING_RY_4GT_2SX` |
| Ruiying | RY-5GT-1SX | No | [FG-5GT-1SX_V1.1](devices/FG-5GT-1SX_V1.1.md) | 4M | 5 + 1 | `RUIYING_RY_5GT_1SX` |
| Ruiying | RY-5GT-1SX-POE | Unknown | [FG-5GT-1SX_V1.1](devices/FG-5GT-1SX_V1.1.md) | — | 5 + 1 | `RUIYING_RY_5GT_1SX_POE` |
| Ruiying | RY-8GT-1SX | No | [FG-8GT-1SX](devices/FG-8GT-1SX.md) | 1M | 8 + 1 | `RUIYING_RY_8GT_1SX` |
| Sirivision | S25G2206FP V1.1 | Yes | [S25G2206FP_V1.1](devices/S25G2206FP_V1.1.md) | 2M | 4 + 2 | `SIRIVISION_S25G2206FP_V1_1` |
| Sirivision | SR-S25G1006-N | Unknown | [S25G2006P-N-V1.1](devices/S25G2006P-N-V1.1.md) | 2M | 6 + 0 | `SIRIVISION_SR_S25G1006_N` |
| Sirivision | SR-S25G2106F | Unknown | [S25G2106FP_V1.1](devices/S25G2106FP_V1.1.md) | 2M | 5 + 1 | `SIRIVISION_SR_S25G2106F` |
| Sirivision | SR-S25G2109F | Yes | [S25G1109FP_V1.3](devices/S25G1109FP_V1.3.md) | 2M | 8 + 1 | `SIRIVISION_SR_S25G2109F` |
| Sirivision | SR-S25G2206F | No | [SR-S25G2206F-N-V1.2](devices/SR-S25G2206F-N-V1.2.md) | 2M | 4 + 2 | `SIRIVISION_SR_S25G2206F` |
| SODOLA | SL-SGT0108S | No | [25GF_10G_V1.03](devices/25GF_10G_V1.03.md) | 0.5M | 8 + 1 | `SODOLA_SL_SGT0108S` |
| SODOLA | SL-SWTGW0108P | Yes | [S1100W-8GT-1SX_73N_V1.04](devices/S1100W-8GT-1SX_73N_V1.04.md) | 2M | 8 + 1 | `SODOLA_SL_SWTGW0108P` |
| SODOLA | SL-SWTGW215AS-D | Yes | [PCB-SWTG115AS-V2.1-17443](devices/PCB-SWTG115AS-V2.1-17443.md) | 2M | 5 + 1 | `SODOLA_SL_SWTGW215AS_D` |
| SODOLA | SL902-SWTG018AS | No | [PCB-SWTG018AS-V2.1.0_19030](devices/PCB-SWTG018AS-V2.1.0_19030.md) | 0.5M | 8 + 1 | `SODOLA_SL902_SWTG018AS` |
| SODOLA | SL902-SWTGW124AS | Yes | [PCB-SWTG024AS-V2.1.1_19023](devices/PCB-SWTG024AS-V2.1.1_19023.md) | 2M | 4 + 2 | `SODOLA_SL902_SWTGW124AS` |
| SODOLA | SL902-SWTGW215AS | Yes | [PCB-SWTG024AS-V2.1.0_19023 (1S1C)](devices/PCB-SWTG024AS-V2.1.0_19023.md) | 2M | 5 + 1 | `SODOLA_SL902_SWTGW215AS` |
| SODOLA | SL902-SWTGW218AS | Yes | [PCB-SWTG018AS-V2.1.0_19030](devices/PCB-SWTG018AS-V2.1.0_19030.md) | 2M | 8 + 1 | `SODOLA_SL902_SWTGW218AS` |
| STEAMEMO | IG204-V1 | No | [PB-2131](devices/PB-2131.md) | — | 4 + 2 | `STEAMEMO_IG204_V1` |
| Tenda | TEM2005D | Unknown | [10061921-V1.1](devices/10061921-V1.1.md) | — | 5 + 0 | `TENDA_TEM2005D` |
| TP-Link | TL-SG108S-M2 | No | [2000000873](devices/2000000873.md) | 2M | 8 + 0 | `TP_LINK_TL_SG108S_M2` |
| TRENDnet | TEG-S562 | No | [270-NB1-MS206B004A1_REV.A1](devices/270-NB1-MS206B004A1_REV.A1.md) | 2M | 4 + 2 | `TRENDNET_TEG_S562` |
| UGREEN | CM753-35048 A1 | Unknown | [CM753-35048-A1](devices/CM753-35048-A1.md) | 3 × 2M | 5 + 1 | `UGREEN_CM753_35048_A1` |
| UGREEN | CM754-15812 A2 | Yes | [CM754-15812-A2](devices/CM754-15812-A2.md) | — | 8 + 1 | `UGREEN_CM754_15812_A2` |
| UGREEN | CM754-35049 A1 | Unknown | [CM754-35049-A1](devices/CM754-35049-A1.md) | 2M (U2 dump) | 8 + 1 | `UGREEN_CM754_35049_A1` |
| VIMIN | S250402-N | No | [SR-S25G2206F-N-V1.2](devices/SR-S25G2206F-N-V1.2.md) | 2M | 4 + 2 | `VIMIN_S250402_N` |
| Xiaomi | SW-106T-A | No | [MD09HT_V30](devices/MD09HT_V30.md) | 1M | 4 + 2 | `XIAOMI_SW_106T_A` |
| XikeStor | SKS1200-4GPY2XF | Unknown | [RTL-4GT-2S+_V1.03](devices/RTL-4GT-2S+_V1.03.md) | 2M | 4 + 2 | `XIKESTOR_SKS1200_4GPY2XF` |
| XikeStor | SKS3200-4E2X | Yes | [PCB-SWTG024AS-V2.1.0_19023](devices/PCB-SWTG024AS-V2.1.0_19023.md) | 2M | 4 + 2 | `XIKESTOR_SKS3200_4E2X` |
| XikeStor | SKS3200-8E1X | Yes | [PCB-SWTG018AS-V2.1.0_19030](devices/PCB-SWTG018AS-V2.1.0_19030.md) | 2M | 8 + 1 | `XIKESTOR_SKS3200_8E1X` |
| XikeStor | SKS3200M-8GPY1XF | Yes | [PCB-SWTG118AS-V2.1-17462](devices/PCB-SWTG118AS-V2.1-17462.md) | 2M | 8 + 1 | `XIKESTOR_SKS3200M_8GPY1XF` |
| XikeStor | SKS3210-4E2X | Unknown | [PCB-SWTG024AS-V2.0-17452](devices/PCB-SWTG024AS-V2.0-17452.md) | — | 4 + 2 | `XIKESTOR_SKS3210_4E2X` |
| YuanLey | YS25-0402 | No | [PCB-K0402W-V1.0](devices/PCB-K0402W-V1.0.md) | 2M | 4 + 2 | `YUANLEY_YS25_0402` |
| YuanLey | YS25-0402M | Yes | [S25G2206FP_V1.1](devices/S25G2206FP_V1.1.md) | 2M | 4 + 2 | `YUANLEY_YS25_0402M` |
| YuLinca | 2G09110GSMN | Yes | [PCB-SWTG018AS-A-V2.0.1_19649](devices/PCB-SWTG018AS-A-V2.0.1_19649.md) | 2M | 8 + 1 | `YULINCA_2G09110GSMN` |
| ZOERAX | HG0402XG-EU | No | [HG0402XG_V1.1](devices/HG0402XG_V1.1.md) | 1M | 4 + 2 | `ZOERAX_HG0402XG_EU` |

## Other reported labels

These labels have no dedicated build entry for the listed PCB. Some share
a documented layout. Verify the exact wiring and Flash before using a shared
definition. In particular, the YuanLey V1.0 target selects a different board
from the V3.0 unit below.

| Brand | Model | Managed | PCB and notes | Flash | Ports |
| --- | --- | --- | --- | --- | --- |
| Binardat | 2G06-04210GS | No | [20240111, reported](devices/20240111.md) | — | 4 + 2 |
| HORACO | HC-SWTGW215AS | Yes | [PCB-SWTG024AS-A-V2.0.1_19650](devices/PCB-SWTG024AS-A-V2.0.1_19650.md) | 2M | 5 + 1 |
| HORACO | LG-SWTG018AS / HC-ST0910G | No | [PCB-SWTG118AS-V1.0-11430](devices/PCB-SWTG118AS-V1.0-11430.md) | 0.5M | 8 + 1 |
| HORACO | ZX-SWTG124AS | Yes | [PCB-SWTG024AS-V2.0-17452](devices/PCB-SWTG024AS-V2.0-17452.md) | — | 4 + 2 |
| keepLINK | KP-9000-9XHP-X | No | [2M-PCB51-ML-V1.1](devices/2M-PCB51-ML-V1.1.md) | 4M | 8 + 1 |
| Lianguo | SWTG024AS | No | [PCB-SWTG024AS-V2.0-17452](devices/PCB-SWTG024AS-V2.0-17452.md) | 0.5M | 4 + 2 |
| Netcore | GS9 | No | [PB-2132](devices/PB-2132.md) | 4M | 8 + 1 |
| ONTi | ONT-S207CW-62TS-SE | Yes (V5 report) | [BG-M194U, 2024-01-11](devices/20240111.md) | 16M | 4 + 2 |
| SICSOLINK | SL-G0402F | No | [PCB-K0402W-V3.0](devices/PCB-K0402W-V3.0.md) | — | 4 + 2 |
| SODOLA | SL-SWTG124AS-D | Yes | [PCB-SWTG024AS-V2.0-17452](devices/PCB-SWTG024AS-V2.0-17452.md) | 2M | 4 + 2 |
| SODOLA | SL902-SWTG024AS | Yes | [PCB-SWTG024AS-V2.1.0_19023](devices/PCB-SWTG024AS-V2.1.0_19023.md) | 2M | 4 + 2 |
| XikeStor | SKS3200M-4GPY2XF | Yes | [PCB-SWTG024AS-V2.0-17452](devices/PCB-SWTG024AS-V2.0-17452.md) | — | 4 + 2 |
| YuanLey | YS25-0402 | No | [PCB-K0402W-V3.0](devices/PCB-K0402W-V3.0.md) | 2M | 4 + 2 |
| Ztyuav | Z-QWYT0402 | No | [PCB-K0402W-V3.0](devices/PCB-K0402W-V3.0.md) | — | 4 + 2 |

The [ONTi V5 report](https://github.com/emesix/ONT-S207CW-62TS-SE)
identifies a managed device with a different switch SoC from the Binardat
profile. A shared date code alone cannot establish compatibility.

## Validation notes

The following profiles still await local hardware verification. Some have
independent owner reports on the linked pages. A build or a shared PCB
does not establish that every feature works on a given unit.

- DOTX [DX-1006N](devices/DX-1006N.md)
- EarthViewse [DQ-SH1204](devices/PCB-K0402W-V2.0.md)
- Hasivo [S600W-4GT-2XGT-SE](devices/S600W-4GT-2XGT-SE.md)
- Hisource [Hi-K0501WS V1.0](devices/PCB-K0501W-V1.0.md)
- HORACO [ZX-SWTG015AS](devices/PCB-SWTG115AS-V1.0-11639.md)
- HYWS [SGT0108S V1.03](devices/2G5F_10G_V1.03.md)
- iKuai [IK-S3009MT](devices/IK-S3009MT.md)
- JOJOLINK [JL-MS206F-25G](devices/SR-S25G2206F-N-V1.2.md)
- keepLINK [KP-9000-4GHML](devices/2M-PCB79-4GH-V1.1.md), [KP-9000-6XH-X](devices/2M-PCB38-V1.1.md), [KP-9000-9XHPML-X V3.1](devices/2M-PCB23-V3.1.md), [KP-9000-9XH-X](devices/2M-PCB23-V2.0.md)
- Lianguo [LG-SG8T1 (WEB)](devices/SWTG018AS-A-V2.0.md)
- Mercury [SE106](devices/2088500474.md), [SE106P](devices/2088500677.md), [SE106 V2.0](devices/2088500793.md), [SE109 Pro V1.0](devices/2088500906.md)
- MiMC [D8S1TX](devices/PCB-K0801W-V2.0.md)
- MokerLink [2G05110GS](devices/PCB-SWTG115AS-V1.0-11639.md)
- OEM [GRJ-4GT-2SX](devices/GRJ-4GT-2SX.md), [SWTG024AS V2.0 managed and unmanaged](devices/PCB-SWTG024AS-V2.0-17452.md), [ZX-SWTG018AS](devices/PCB-SWTG118AS-V1.0-11430.md)
- Ruiying [RY-5GT-1SX](devices/FG-5GT-1SX_V1.1.md), [RY-5GT-1SX-POE](devices/FG-5GT-1SX_V1.1.md)
- Sirivision [SR-S25G1006-N](devices/S25G2006P-N-V1.1.md), [SR-S25G2106F](devices/S25G2106FP_V1.1.md)
- Tenda [TEM2005D](devices/10061921-V1.1.md)
- UGREEN [CM753-35048 A1](devices/CM753-35048-A1.md), [CM754-35049 A1](devices/CM754-35049-A1.md)
- XikeStor [SKS3210-4E2X](devices/PCB-SWTG024AS-V2.0-17452.md)

### Selected hardware reports

- The [Lianguo, XikeStor and GRJ reports](adapted_targets.md) distinguish boot
  checks from full hardware tests. The original XikeStor report used the name SEEKER.
- [UGREEN CM754-15812 A2](devices/CM754-15812-A2.md) has partial copper forwarding
  checks. The [35049 A1](devices/CM754-35049-A1.md) has different wiring and awaits testing.
- Owners reported normal operation of the [MiMC D4S2TX(P)](devices/PCB-K0402W-V3.0.md)
  and [Sirivision SR-S25G2206F with the FP board](devices/S25G2206FP_V1.1.md).
  Their firmware versions and individual checks were not provided.
- The [keepLINK KP-9000-9XHPML-X V3.1 PoE profile](poe-rtl8238b.md)
  requires a matching PSE image for PoE management. Other boards may supply
  power independently of the firmware.
- See the [V2.0 and V2.1 notes](devices/PCB-SWTG115AS-V2.0-16030.md)
  for switches sold as Lianguo ZX-SWTGW215AS. Select by PCB and wiring.

## Further reading

Other RTL8372/3 devices are described in the [Up-N-Atoms 2.5 GBit RTL Switch hacking guide](https://github.com/up-n-atom/SWTG118AS)

See also the [ServeTheHome discussion](https://forums.servethehome.com/index.php?threads/horaco-2-5gbe-managed-switch-8-x-2-5gbe-1-10gb-sfp.41571/)

There are also 16-port unmanaged devices with RTL8372 SoCs, however these devices do not have
serial consoles and use 4 independent RTL8372 SoCs. No central control is provided by RTLPlayground,
even if it has been successfully demonstrated to install RTLPlayground to individual SoCs.
- [GigaPlus GP-S25-1602](https://www.servethehome.com/gigaplus-gp-s25-1602-review-a-cheap-16-port-2-5gbe-and-2-port-10g-switch/)
- [VIMIN VM S251602P 16 Port 2.5G PoE Switch With 2x 10G SFP+](https://www.servethehome.com/vimin-vm-s251602p-16-port-2-5g-poe-switch-review-cyperf/vimin-vm-s251602p-16-port-2-5g-poe-switch-with-2x-10g-sfp-battery-2/)
