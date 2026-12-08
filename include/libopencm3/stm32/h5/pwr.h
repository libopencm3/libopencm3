/** @defgroup pwr_defines PWR Defines
 *
 * @ingroup STM32H5xx_defines
 *
 * @brief <b>Defined Constants and Types for the STM32H5xx Power Control</b>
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

#ifndef LIBOPENCM3_PWR_H
#define LIBOPENCM3_PWR_H

#include <stdbool.h>
#include <libopencm3/stm32/memorymap.h>
#include <libopencm3/cm3/common.h>

/* --- PWR registers ------------------------------------------------------- */

#define PWR_PMCR			MMIO32(PWR_BASE + 0x00U)
#define PWR_PMSR			MMIO32(PWR_BASE + 0x04U)
#define PWR_VOSCR			MMIO32(PWR_BASE + 0x10U)
#define PWR_VOSSR			MMIO32(PWR_BASE + 0x14U)
#define PWR_BDCR			MMIO32(PWR_BASE + 0x20U)
#define PWR_DBPCR			MMIO32(PWR_BASE + 0x24U)
#define PWR_BDSR			MMIO32(PWR_BASE + 0x28U)
#define PWR_UCPDR			MMIO32(PWR_BASE + 0x2CU)
#define PWR_SCCR			MMIO32(PWR_BASE + 0x30U)
#define PWR_VMCR			MMIO32(PWR_BASE + 0x34U)
#define PWR_USBSCR			MMIO32(PWR_BASE + 0x38U)
#define PWR_VMSR			MMIO32(PWR_BASE + 0x3CU)
#define PWR_WUSCR			MMIO32(PWR_BASE + 0x40U)
#define PWR_WUSR			MMIO32(PWR_BASE + 0x44U)
#define PWR_WUCR			MMIO32(PWR_BASE + 0x48U)
#define PWR_IORETR			MMIO32(PWR_BASE + 0x50U)

/* --- PWR_PMSR values ----------------------------------------------------- */

#define PWR_PMSR_SBF			(1U << 6)
#define PWR_PMSR_STOPF			(1U << 5)

/* --- PWR_VOSCR values ---------------------------------------------------- */

#define PWR_VOSCR_VOS_SHIFT		4
#define PWR_VOSCR_VOS_MASK		0x3U

/* --- PWR_VOSSR values ---------------------------------------------------- */

#define PWR_VOSSR_ACTVOS_SHIFT		14
#define PWR_VOSSR_ACTVOS_MASK		0x3U
#define PWR_VOSSR_ACTVOSRDY		(1U << 13)
#define PWR_VOSSR_VOSRDY		(1U << 3)

/* --- PWR_DBPCR values ---------------------------------------------------- */

#define PWR_DBPCR_DBP			(1U << 0)

/* --- PWR_SCCR values (SMPS only on parts that have one) ------------------ */

#define PWR_SCCR_SMPSEN			(1U << 9)
#define PWR_SCCR_LDOEN			(1U << 8)
#define PWR_SCCR_BYPASS			(1U << 0)

/* --- PWR_VMCR values ----------------------------------------------------- */

#define PWR_VMCR_ALS_SHIFT		9
#define PWR_VMCR_AVDEN			(1U << 8)
#define PWR_VMCR_PLS_SHIFT		1
#define PWR_VMCR_PVDEN			(1U << 0)

/* --- PWR_USBSCR values (not on the STM32H503) ---------------------------- */

#define PWR_USBSCR_USB33SV		(1U << 25)
#define PWR_USBSCR_USB33DEN		(1U << 24)

/* --- PWR_VMSR values ----------------------------------------------------- */

#define PWR_VMSR_USB33RDY		(1U << 24)
#define PWR_VMSR_PVDO			(1U << 22)
#define PWR_VMSR_AVDO			(1U << 19)

/* --- Function prototypes ------------------------------------------------- */

/**
 * Core voltage scales. VOS0 is the highest voltage and allows the full
 * 250 MHz; VOS3 is the reset value.
 */
enum pwr_vos_scale {
	PWR_SCALE0 = 3,	/**< up to 250 MHz */
	PWR_SCALE1 = 2,	/**< up to 200 MHz */
	PWR_SCALE2 = 1,	/**< up to 150 MHz */
	PWR_SCALE3 = 0,	/**< up to 100 MHz */
};

BEGIN_DECLS

/** Set the core voltage scale and wait until it is applied. */
void pwr_set_vos_scale(enum pwr_vos_scale scale);
void pwr_disable_backup_domain_write_protect(void);
void pwr_enable_backup_domain_write_protect(void);
/**
 * Mark VDDUSB as present (USB33SV) after enabling its monitor and waiting
 * for it to be ready. Only for parts with a separate VDDUSB supply: the
 * STM32H503 has none and needs no call.
 */
void pwr_enable_vddusb(void);

END_DECLS

/**@}*/

#endif
