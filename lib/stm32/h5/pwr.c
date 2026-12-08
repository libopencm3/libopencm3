/** @addtogroup pwr_file PWR peripheral API
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 STM32H5xx Power Control</b>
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

#include <libopencm3/stm32/pwr.h>

void pwr_set_vos_scale(enum pwr_vos_scale scale)
{
	PWR_VOSCR = (PWR_VOSCR & ~(PWR_VOSCR_VOS_MASK << PWR_VOSCR_VOS_SHIFT)) |
		    ((uint32_t)scale << PWR_VOSCR_VOS_SHIFT);
	while (!(PWR_VOSSR & PWR_VOSSR_VOSRDY)) {
		continue;
	}
	while (!(PWR_VOSSR & PWR_VOSSR_ACTVOSRDY)) {
		continue;
	}
}

void pwr_disable_backup_domain_write_protect(void)
{
	PWR_DBPCR |= PWR_DBPCR_DBP;
}

void pwr_enable_backup_domain_write_protect(void)
{
	PWR_DBPCR &= ~PWR_DBPCR_DBP;
}

void pwr_enable_vddusb(void)
{
	PWR_USBSCR |= PWR_USBSCR_USB33DEN;
	while (!(PWR_VMSR & PWR_VMSR_USB33RDY)) {
		continue;
	}
	PWR_USBSCR |= PWR_USBSCR_USB33SV;
}

/**@}*/
