/** @addtogroup usb_defines
 */
/*
 * This file is part of the libopencm3 project.
 *
 * Copyright (C) 2026 David Cureton
 *
 * This library is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library.  If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * USB full-speed device for the "DRD" (dual-role device) USB block on
 * STM32H5, also used on STM32G0B1/G0C1, STM32U535/U545 and STM32C0.
 *
 * Unlike the older USB FS block (st_usbfs_v1/v2): all registers, including
 * the packet memory (PMA), must be accessed as 32-bit words; the buffer
 * descriptor table has no BTABLE register and sits at the start of the
 * PMA, with one 32-bit word per direction holding both the buffer offset
 * (bits 15:0) and byte count (bits 25:16).
 *
 * Device mode only. THIS FILE SHOULD NOT BE INCLUDED DIRECTLY, BUT ONLY VIA
 * st_usbfs.h. The family memorymap.h provides USB_DRD_BASE and USB_PMA_BASE.
 */

#ifndef LIBOPENCM3_ST_USBFS_H
#	error Do not include directly !
#else

#ifndef LIBOPENCM3_ST_USBFS_V3_H
#define LIBOPENCM3_ST_USBFS_V3_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/stm32/memorymap.h>

/* --- USB registers ------------------------------------------------------- */

/* Channel / endpoint n register (0..7) */
#define USB_CHEP_REG(n)			MMIO32(USB_DRD_BASE + 4U * (n))
#define USB_CNTR_REG			MMIO32(USB_DRD_BASE + 0x40U)
#define USB_ISTR_REG			MMIO32(USB_DRD_BASE + 0x44U)
#define USB_FNR_REG			MMIO32(USB_DRD_BASE + 0x48U)
#define USB_DADDR_REG			MMIO32(USB_DRD_BASE + 0x4CU)
#define USB_LPMCSR_REG			MMIO32(USB_DRD_BASE + 0x54U)
#define USB_BCDR_REG			MMIO32(USB_DRD_BASE + 0x58U)

/* Buffer descriptors, at the start of the PMA */
#define USB_TXBD(n)			MMIO32(USB_PMA_BASE + 8U * (n))
#define USB_RXBD(n)			MMIO32(USB_PMA_BASE + 8U * (n) + 4U)

/* --- USB_CNTR values ----------------------------------------------------- */

#define USB_CNTR_HOST			(1U << 31)
#define USB_CNTR_DDISCM			(1U << 17)
#define USB_CNTR_THR512M		(1U << 16)
#define USB_CNTR_CTRM			(1U << 15)
#define USB_CNTR_PMAOVRM		(1U << 14)
#define USB_CNTR_ERRM			(1U << 13)
#define USB_CNTR_WKUPM			(1U << 12)
#define USB_CNTR_SUSPM			(1U << 11)
#define USB_CNTR_RESETM			(1U << 10)
#define USB_CNTR_SOFM			(1U << 9)
#define USB_CNTR_ESOFM			(1U << 8)
#define USB_CNTR_L1REQM			(1U << 7)
#define USB_CNTR_L1XACT			(1U << 6)
#define USB_CNTR_L1RES			(1U << 5)
#define USB_CNTR_L2RES			(1U << 4)
#define USB_CNTR_SUSPEN			(1U << 3)
#define USB_CNTR_SUSPRDY		(1U << 2)
#define USB_CNTR_PDWN			(1U << 1)
#define USB_CNTR_USBRST			(1U << 0)

/* --- USB_ISTR values: flags are cleared by writing 0 --------------------- */

#define USB_ISTR_CTR			(1U << 15)
#define USB_ISTR_PMAOVR			(1U << 14)
#define USB_ISTR_ERR			(1U << 13)
#define USB_ISTR_WKUP			(1U << 12)
#define USB_ISTR_SUSP			(1U << 11)
#define USB_ISTR_RESET			(1U << 10)
#define USB_ISTR_SOF			(1U << 9)
#define USB_ISTR_ESOF			(1U << 8)
#define USB_ISTR_L1REQ			(1U << 7)
#define USB_ISTR_DIR			(1U << 4)
#define USB_ISTR_EP_ID			0xFU

/* --- USB_DADDR values ---------------------------------------------------- */

#define USB_DADDR_EF			(1U << 7)
#define USB_DADDR_ADDR			0x7FU

/* --- USB_BCDR values ----------------------------------------------------- */

#define USB_BCDR_DPPU			(1U << 15)

/* --- USB_CHEPnR values (device mode) ------------------------------------- */

#define USB_CHEP_ERRRX			(1U << 26)	/* write 0 to clear */
#define USB_CHEP_ERRTX			(1U << 25)	/* write 0 to clear */
#define USB_CHEP_LSEP			(1U << 24)	/* host mode */
#define USB_CHEP_NAK			(1U << 23)	/* write 0 to clear */
#define USB_CHEP_DEVADDR		(0x7FU << 16)	/* host mode */
#define USB_CHEP_VTRX			(1U << 15)	/* write 0 to clear */
#define USB_CHEP_DTOG_RX		(1U << 14)	/* toggle */
#define USB_CHEP_RX_STAT		(3U << 12)	/* toggle */
#define USB_CHEP_SETUP			(1U << 11)	/* read only */
#define USB_CHEP_UTYPE			(3U << 9)
#define USB_CHEP_KIND			(1U << 8)
#define USB_CHEP_VTTX			(1U << 7)	/* write 0 to clear */
#define USB_CHEP_DTOG_TX		(1U << 6)	/* toggle */
#define USB_CHEP_TX_STAT		(3U << 4)	/* toggle */
#define USB_CHEP_ADDR			0xFU

#define USB_CHEP_UTYPE_BULK		(0U << 9)
#define USB_CHEP_UTYPE_CONTROL		(1U << 9)
#define USB_CHEP_UTYPE_ISO		(2U << 9)
#define USB_CHEP_UTYPE_INTERRUPT	(3U << 9)

#define USB_CHEP_TX_STAT_DISABLED	(0U << 4)
#define USB_CHEP_TX_STAT_STALL		(1U << 4)
#define USB_CHEP_TX_STAT_NAK		(2U << 4)
#define USB_CHEP_TX_STAT_VALID		(3U << 4)

#define USB_CHEP_RX_STAT_DISABLED	(0U << 12)
#define USB_CHEP_RX_STAT_STALL		(1U << 12)
#define USB_CHEP_RX_STAT_NAK		(2U << 12)
#define USB_CHEP_RX_STAT_VALID		(3U << 12)

/* --- Buffer descriptor fields -------------------------------------------- */

#define USB_BD_ADDR_MASK		0xFFFFU
#define USB_BD_COUNT_SHIFT		16
#define USB_BD_COUNT_MASK		0x3FFU
#define USB_BD_NUM_BLOCK_SHIFT		26
#define USB_BD_BLSIZE			(1U << 31)

#endif
#endif
