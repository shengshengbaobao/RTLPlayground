#pragma once

// Port 5 uses MAC3 for data and the MAC8 management route on SMI2.
#define BOARD_SMI_SOURCE MAC_SDS0
#define BOARD_SMI_TARGET MAC_SDS1
#define BOARD_SMI_LOCAL_MASK 1
#define BOARD_PHY_INIT
