/** @defgroup flash_defines FLASH Defines
 *
 * @ingroup STM32H5xx_defines
 *
 * @brief <b>Defined Constants and Types for the STM32H5xx Flash Control</b>
 *
 * Non-secure registers only.
 *
 * LGPL License Terms @ref lgpl_license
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

/**@{*/

#ifndef LIBOPENCM3_FLASH_H
#define LIBOPENCM3_FLASH_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <libopencm3/stm32/memorymap.h>
#include <libopencm3/cm3/common.h>

/* --- FLASH registers (non-secure) ---------------------------------------- */

#define FLASH_ACR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x00U)
#define FLASH_NSKEYR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x04U)
#define FLASH_OPTKEYR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x0CU)
#define FLASH_NSOBKKEYR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x10U)
#define FLASH_OPSR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x18U)
#define FLASH_OPTCR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x1CU)
#define FLASH_NSSR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x20U)
#define FLASH_NSCR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x28U)
#define FLASH_NSCCR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x30U)
#define FLASH_PRIVCFGR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x3CU)
#define FLASH_HDPEXTR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x48U)
#define FLASH_OPTSR_CUR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x50U)
#define FLASH_OPTSR_PRG			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x54U)
#define FLASH_OPTSR2_CUR		MMIO32(FLASH_MEM_INTERFACE_BASE + 0x70U)
#define FLASH_OPTSR2_PRG		MMIO32(FLASH_MEM_INTERFACE_BASE + 0x74U)
#define FLASH_NSBOOTR_CUR		MMIO32(FLASH_MEM_INTERFACE_BASE + 0x80U)
#define FLASH_NSBOOTR_PRG		MMIO32(FLASH_MEM_INTERFACE_BASE + 0x84U)
#define FLASH_WRP1R_CUR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0xE8U)
#define FLASH_WRP1R_PRG			MMIO32(FLASH_MEM_INTERFACE_BASE + 0xECU)
#define FLASH_ECCCORR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x100U)
#define FLASH_ECCDETR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x104U)
#define FLASH_ECCDR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x108U)
#define FLASH_WRP2R_CUR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x1E8U)
#define FLASH_WRP2R_PRG			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x1ECU)

/* --- FLASH_ACR values ---------------------------------------------------- */

#define FLASH_ACR_PRFTEN		(1U << 8)
#define FLASH_ACR_WRHIGHFREQ_SHIFT	4
#define FLASH_ACR_WRHIGHFREQ_MASK	0x3U
#define FLASH_ACR_LATENCY_SHIFT		0
#define FLASH_ACR_LATENCY_MASK		0xFU

/* --- Keys ---------------------------------------------------------------- */

#define FLASH_NSKEYR_KEY1		0x45670123U
#define FLASH_NSKEYR_KEY2		0xCDEF89ABU
#define FLASH_OPTKEYR_KEY1		0x08192A3BU
#define FLASH_OPTKEYR_KEY2		0x4C5D6E7FU

/* --- FLASH_OPTCR values -------------------------------------------------- */

#define FLASH_OPTCR_SWAP_BANK		(1U << 31)
#define FLASH_OPTCR_OPTSTART		(1U << 1)
#define FLASH_OPTCR_OPTLOCK		(1U << 0)

/* --- FLASH_NSSR values --------------------------------------------------- */

#define FLASH_NSSR_OPTCHANGEERR		(1U << 23)
#define FLASH_NSSR_OBKWERR		(1U << 22)
#define FLASH_NSSR_OBKERR		(1U << 21)
#define FLASH_NSSR_INCERR		(1U << 20)
#define FLASH_NSSR_STRBERR		(1U << 19)
#define FLASH_NSSR_PGSERR		(1U << 18)
#define FLASH_NSSR_WRPERR		(1U << 17)
#define FLASH_NSSR_EOP			(1U << 16)
#define FLASH_NSSR_DBNE			(1U << 3)
#define FLASH_NSSR_WBNE			(1U << 1)
#define FLASH_NSSR_BSY			(1U << 0)
#define FLASH_NSSR_ERROR_MASK		(FLASH_NSSR_OPTCHANGEERR | \
					 FLASH_NSSR_OBKWERR | FLASH_NSSR_OBKERR | \
					 FLASH_NSSR_INCERR | FLASH_NSSR_STRBERR | \
					 FLASH_NSSR_PGSERR | FLASH_NSSR_WRPERR)

/* --- FLASH_NSCR values --------------------------------------------------- */

#define FLASH_NSCR_BKSEL		(1U << 31)
#define FLASH_NSCR_INV			(1U << 29)
#define FLASH_NSCR_MER			(1U << 15)
#define FLASH_NSCR_SNB_SHIFT		6
#define FLASH_NSCR_SNB_MASK		0x7FU
#define FLASH_NSCR_STRT			(1U << 5)
#define FLASH_NSCR_FW			(1U << 4)
#define FLASH_NSCR_BER			(1U << 3)
#define FLASH_NSCR_SER			(1U << 2)
#define FLASH_NSCR_PG			(1U << 1)
#define FLASH_NSCR_LOCK			(1U << 0)

/* --- FLASH_NSCCR values: write 1 to clear the matching NSSR flag --------- */

#define FLASH_NSCCR_CLR_ALL		(FLASH_NSSR_ERROR_MASK | FLASH_NSSR_EOP)

/* --- FLASH_OPTSR values -------------------------------------------------- */

#define FLASH_OPTSR_SWAP_BANK		(1U << 31)
#define FLASH_OPTSR_PRODUCT_STATE_SHIFT	8
#define FLASH_OPTSR_PRODUCT_STATE_MASK	0xFFU
#define FLASH_OPTSR_PRODUCT_STATE_OPEN	0xEDU

/* --- Geometry ------------------------------------------------------------ */

/** All H5 parts: two banks of equal size, 8 KB sectors. */
#define FLASH_SECTOR_SIZE		0x2000U
/** Programming unit: one 128-bit quad-word. */
#define FLASH_PROGRAM_SIZE		16U

enum flash_bank {
	FLASH_BANK_1 = 0,
	FLASH_BANK_2 = 1,
};

#include <libopencm3/stm32/common/flash_common_all.h>

BEGIN_DECLS

void flash_lock_option_bytes(void);
bool flash_is_busy(void);
void flash_clear_status_flags(void);
/**
 * Wait until the flash is idle.
 * @returns true if the last operation finished without error.
 */
bool flash_wait_for_last_operation(void);
/** Set the AHB clock dependent write delay (FLASH_ACR WRHIGHFREQ). */
void flash_set_wrhighfreq(uint32_t delay);
/** Erase one 8 KB sector. @returns true on success. */
bool flash_erase_sector(enum flash_bank bank, uint8_t sector);
/** Erase a whole bank. @returns true on success. */
bool flash_erase_bank(enum flash_bank bank);
/**
 * Program len bytes at address (any alignment). Flash is written in
 * 128-bit quad-words: bytes in a partly written quad-word that are not
 * covered are written as 0xFF, and a quad-word can only be written once
 * after erase. The flash must be unlocked and erased.
 * @returns true on success.
 */
bool flash_program(uintptr_t address, const uint8_t *data, size_t len);

END_DECLS

/**@}*/

#endif
